#!/usr/bin/env python3
"""Print the original disassembly of a Swing function from the Jeff split.

Usage: python3 tools/fn_asm.py fn_88170328 [more names or 0xADDRESSES ...]

Requires a completed `tools/matching.py` run (work/matching/split) and the
gc-wii-binutils objdump in work/matching-tools/binutils.
"""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
import tempfile
from functools import lru_cache
from itertools import chain
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from xcoff import ROOT, load_symbols, matching_dir, read_coff  # noqa: E402

SPLIT = (matching_dir() or ROOT / "work" / "matching") / "split"
OBJDUMP = ROOT / "work" / "matching-tools" / "binutils" / "powerpc-eabi-objdump"
# Optional VMX128-aware disassembler from tools/ppcdis (binutils cannot decode
# Xenon VMX128). Build: cargo build --release --manifest-path tools/ppcdis/Cargo.toml
#   --target-dir work/ppcdis/target
PPCDIS = ROOT / "work" / "ppcdis" / "target" / "release" / "ppcdis"


def _ppcdis_lines(code: bytes, base: int) -> list[tuple[int, str, str]]:
    out = subprocess.run(
        [str(PPCDIS), f"{base:x}"], input=code, capture_output=True, check=True
    ).stdout.decode()
    rows = []
    for line in out.splitlines():
        address, word, text = line.split(" ", 2)
        rows.append((int(address, 16), word, text))
    return rows


def disassemble(code: bytes, base: int, relocs, objdump: Path = OBJDUMP) -> list[str]:
    by_offset = {}
    for reloc in relocs:
        by_offset.setdefault(reloc.offset & ~3, []).append(reloc)
    if PPCDIS.is_file():
        lines = []
        for address, word, text in _ppcdis_lines(code, base):
            note = "".join(
                f"   ; {r.kind_name} {r.symbol}" for r in by_offset.get(address - base, [])
            )
            lines.append(f"{address:08X}  {word}  {text}{note}")
        return lines
    with tempfile.NamedTemporaryFile(suffix=".bin") as handle:
        handle.write(code)
        handle.flush()
        out = subprocess.run(
            [
                str(objdump),
                "-D",
                "-b",
                "binary",
                "-m",
                "powerpc:common64",
                "-EB",
                f"--adjust-vma={base:#x}",
                handle.name,
            ],
            capture_output=True,
            text=True,
            check=True,
        ).stdout
    by_offset = {}
    for reloc in relocs:
        by_offset.setdefault(reloc.offset & ~3, []).append(reloc)
    lines = []
    for line in out.splitlines():
        if ":\t" not in line:
            continue
        address_text, rest = line.split(":\t", 1)
        address = int(address_text.strip(), 16)
        words, _, text = rest.partition("\t")
        note = ""
        for reloc in by_offset.get(address - base, []):
            note += f"   ; {reloc.kind_name} {reloc.symbol}"
        lines.append(f"{address:08X}  {words.replace(' ', '')}  {text.strip()}{note}")
    return lines


@lru_cache(maxsize=None)
def split_units():
    config = json.loads((SPLIT / "config.json").read_text())
    auto, named = [], []
    for unit in config["units"]:
        name = unit["name"]
        if unit["code_size"] == 0:
            continue
        # config.json stores absolute paths; resolve them inside SPLIT so the
        # split directory can be moved.
        obj = unit["object"]
        path = SPLIT / obj.split("/split/", 1)[1] if "/split/" in obj else Path(obj)
        stem = path.stem
        if not stem.startswith("auto_"):
            named.append(path)
        elif "_text" in stem:
            auto.append((int(stem.split("_")[2], 16), path))
    return sorted(auto, reverse=True), named


@lru_cache(maxsize=None)
def coff(path: Path):
    return read_coff(path)


def function_lookup(symbols):
    """Index one symbol snapshot per invocation, including repeated parent lookups."""
    by_name = {entry[0]: entry for entry in symbols}

    @lru_cache(maxsize=None)
    def lookup(name: str):
        return find_function(name, by_name)

    return lookup


def find_function(name: str, by_name=None):
    """Return the split object path, address, bytes and relocations for a symbol."""
    if by_name is None:
        by_name = {entry[0]: entry for entry in load_symbols()}
    entry = by_name.get(name)
    if entry is None:
        raise SystemExit(f"unknown symbol {name}")
    _, _, address, size = entry
    # Prefer the auto unit whose start address is the closest at or below.
    auto, named = split_units()
    candidates = (path for start, path in auto if start <= address)
    for path in chain(candidates, named):
        try:
            data, relocs = coff(path).function(name, size)
        except KeyError:
            continue
        return path, address, data, relocs
    raise SystemExit(f"{name} not found in split objects")


def main() -> int:
    import signal

    signal.signal(signal.SIGPIPE, signal.SIG_DFL)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("names", nargs="+")
    args = parser.parse_args()
    symbols = load_symbols()
    by_addr = {entry[2]: entry[0] for entry in symbols if entry[1] == ".text"}
    lookup = function_lookup(symbols)
    for raw in args.names:
        name = raw
        if raw.lower().startswith("0x"):
            name = by_addr.get(int(raw, 16))
            if name is None:
                raise SystemExit(f"no .text symbol at {raw}")
        path, address, data, relocs = lookup(name)
        print(f"; {name} @ {address:08X} size {len(data):#x} ({path.name})")
        for line in disassemble(data, address, relocs):
            print(line)
        print()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
