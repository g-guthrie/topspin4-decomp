#!/usr/bin/env python3
"""Cross-check shared Loader routines or all registered default.xex launcher routines."""
import argparse
import hashlib
import struct
from pathlib import Path

import ppc_exact_coff as P
from decomp_survey import Image
from loader_matching import MODULES, ROOT, load_units
from verify_exact_objects import bind_float_literals, text_piece

LAUNCHER_SHA256 = "efa8eff475d78da0a1202fd545ff16bb41301da6546e3355fba7e1bbda12e90f"
DLL_SHA256 = "e49a53cdca2c1686e46a2514ca77f0736ff90433b477f5f171b0084c10cf5cfa"


def split_piece(obj, name, size, address, image):
    """Loader splits can include a final zero word up to the next 8-byte boundary."""
    try:
        return text_piece(obj, name, size), False
    except ValueError:
        if (address + size) % 8 != 4:
            raise
        # Require the entire longer section, including the word, to pass
        # the same extent and relocation checks before separating padding.
        code, offset, relocs = text_piece(obj, name, size + 4)
        if code[size:] != bytes(4) or image.words(address + size, 4) != (0,):
            raise ValueError("unexpected alignment data")
        if any(off >= size for off, _, _ in relocs):
            raise ValueError("relocation in alignment word")
        return (code[:size], offset, relocs), True


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", choices=MODULES, default="loader")
    parser.add_argument("--only", action="append", help="check this registered source instead of the default selection (repeatable)")
    parser.add_argument("--work-dir", type=Path)
    parser.add_argument("--dll", type=Path)
    args = parser.parse_args()
    launcher = args.module == "default"
    filename = Path(MODULES[args.module]).with_suffix(".dll")
    dll = args.dll or ROOT / "orig/54540859" / filename
    expected = LAUNCHER_SHA256 if launcher else DLL_SHA256
    if hashlib.sha256(dll.read_bytes()).hexdigest() != expected:
        raise SystemExit(f"unexpected {filename} image")
    image = Image(dll, flat=launcher)
    work = args.work_dir or ROOT / "work" / args.module
    names, _ = P.symbols_index(work / "analysis/symbols.txt")
    count = padded = total = 0
    units = load_units(args.module)
    if args.only:
        selected = set(args.only)
        missing = selected.difference(u["source"] for u in units)
        if missing:
            parser.error("unregistered source: " + ", ".join(sorted(missing)))
        units = [u for u in units if u["source"] in selected]
    elif not launcher:
        units = [u for u in units if u["source"].startswith("src/loader/shared_")]
    for unit in units:
        path = Path(unit["source"]).with_suffix(".obj")
        target = P.coff(work / "split/obj" / path)
        rebuilt = P.coff(work / "rebuilt" / path.name)
        unit_names = names.copy()
        for name, size in unit["symbols"].items():
            addr = names[name]
            if addr != int(name[-8:], 16):
                raise SystemExit(f"{name}: symbol address differs from its suffix")
            (data, off, rel), pad = split_piece(target, name, size, addr, image)
            if data != struct.pack(f">{size // 4}I", *image.words(addr, size)):
                raise SystemExit(f"{name}: split differs from the original image")
            code, start, refs = text_piece(rebuilt, name, size)
            a, b, _ = P.normalize(data, off, rel, target["symbols"], names, addr, True)
            bind_float_literals(rebuilt, refs, a, unit_names, image)
            x, y, _ = P.normalize(code, start, refs, rebuilt["symbols"], unit_names, addr, False)
            if a != x or b != y:
                raise SystemExit(f"{name}: code or effective relocation differs")
            count += 1
            total += size
            padded += pad
    if not count:
        raise SystemExit("no functions checked")
    print(f"Verified {count} {args.module} functions, {total} bytes, {padded} split alignment words")


if __name__ == "__main__":
    main()
