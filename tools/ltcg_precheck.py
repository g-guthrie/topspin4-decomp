#!/usr/bin/env python3
"""Verify only the LTCG units a batch can affect, in seconds, before a full build.

Usage: python3 tools/ltcg_precheck.py --split-dir work/matching-bNN/split [--all] [--base HEAD] [-j 1|2]

A full tools/matching.py run checks the LTCG units last, 15 to 40 minutes in, and one stale
callee name there fails the whole build (b207: cx41_l1.c still called fn_888FBB40 after the
batch renamed it). This runs the same check (ltcg_route.build_units) on the units that are
affected:

- the unit is new, or its entry in config/54540859/ltcg_units.json differs from --base, or
- the unit's source or one of its context files differs from --base or is untracked, or
- the unit's source or context mentions a .text name that the symbols.txt of --base has
  and the working-tree symbols.txt no longer has (a rename the batch made).

--split-dir is the split directory of the last passing build; LTCG units do not change its
objects. A unit added since that build has no object there: its functions are then read by
address from the auto_*_text object that held them, and compared the same way (the build
additionally patches the unit's own split object, which only the build can do).

Every picked unit is checked and every failure is listed; the exit status is 0 only when
all of them match. --all checks every unit. -j 2 runs two links at a time (never more: the
machine is shared); the links run under nice and their scratch is removed on exit.
"""
from __future__ import annotations

import argparse
import bisect
import json
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import ltcg_route  # noqa: E402
from xcoff import load_symbols, read_coff  # noqa: E402

SYMS = "config/54540859/symbols.txt"
UNITS = "config/54540859/ltcg_units.json"
NAME = re.compile(r"^(\S+) = \.text:0x[0-9A-Fa-f]+;", re.M)
MAX_JOBS = 2


def git(*a) -> str:
    return subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True).stdout


def changed_files(base: str) -> set[str]:
    """Paths that differ from `base`, plus untracked ones (new sources of the batch)."""
    return (set(git("diff", "--name-only", base).split("\n"))
            | set(git("ls-files", "--others", "--exclude-standard").split("\n"))) - {""}


def unit_files(unit: dict) -> list[str]:
    return [unit["source"]] + [c.split(":", 1)[-1] for c in unit.get("context", [])]


def pick(units: list[dict], base_units: list[dict], changed: set[str], gone: set[str],
         read=lambda f: (ROOT / f).read_text(errors="replace") if (ROOT / f).is_file() else "",
         every: bool = False) -> list[tuple[dict, str]]:
    """(unit, reason) for each unit the batch can affect."""
    before = {u["source"]: u for u in base_units}
    gone_re = re.compile(r"(?<![\w$?@])(" + "|".join(map(re.escape, sorted(gone))) + r")(?![\w$?@])") if gone else None
    picked = []
    for unit in units:
        files = unit_files(unit)
        why = []
        if unit["source"] not in before:
            why.append("new unit")
        elif before[unit["source"]] != unit:
            why.append("unit entry changed")
        why += [f"{f} changed" for f in files if f in changed]
        if gone_re:
            for f in files:
                match = gone_re.search(read(f))
                if match:
                    why.append(f"{f} uses renamed {match.group(1)}")
        if every or why:
            picked.append((unit, "; ".join(why) or "all"))
    return picked


class AutoText:
    """Functions of a split by address, for units that have no split object yet."""

    def __init__(self, split_dir: Path):
        found = []
        for path in (split_dir / "obj").glob("auto_*_text.obj"):
            try:
                found.append((int(path.stem.split("_")[2], 16), path))
            except (IndexError, ValueError):
                continue
        found.sort()
        self.starts = [start for start, _path in found]
        self.paths = [path for _start, path in found]
        self.cache: dict[Path, object] = {}

    def function(self, address: int, size: int):
        """(code, relocations) of the function at `address`, or None."""
        index = bisect.bisect_right(self.starts, address) - 1
        if index < 0:
            return None
        path = self.paths[index]
        if path not in self.cache:
            self.cache[path] = read_coff(path)
        coff = self.cache[path]
        offset = address - self.starts[index]
        for symbol in coff.symbols:
            if (symbol.section > 0 and symbol.value == offset and symbol.storage in (2, 3)
                    and not symbol.name.startswith((".", "$"))
                    and coff.sections[symbol.section - 1].name.startswith(".text")):
                code, relocs = coff.function(symbol.name, size)
                return (code, relocs) if len(code) == size else None
        return None


def check_new_unit(unit: dict, auto: AutoText, symbols: list, wibo: Path, toolchain: Path,
                   target_image: Path) -> str | None:
    """Check a unit without a split object against the functions' bytes in the old split."""
    import fn_check_ltcg as L

    sizes = unit["symbols"]
    address = {}
    for entry in symbols:
        if entry[0] in sizes and entry[1] == ".text":
            address.setdefault(entry[0], entry[2])
    missing = [name for name in sizes if name not in address]
    if missing:
        return "not in symbols.txt: " + ", ".join(missing)

    def find_target(name):
        hit = auto.function(address[name], sizes[name])
        if hit is None:
            raise SystemExit(f"{name}: no {sizes[name]:#x}-byte function at {address[name]:#010x} in the "
                             f"split's auto_*_text objects (a split older than the unit's ranges?)")
        return address[name], hit[0], hit[1]

    checked, _ci, _ti, _workdir = L.verify(
        ROOT / unit["source"], [ltcg_route.absolute_context(c) for c in unit.get("context", [])],
        unit.get("flags", []), [(name, name) for name in sizes], find_target, symbols,
        no_include=unit.get("no_include", False), extra_includes=unit.get("include", []),
        toolchain=toolchain, wibo=wibo, target_image=target_image, verbose=False)
    bad = [f"{c.candidate}: " + ("not in linked image" if c.result is None else
           "; ".join(c.result.problems or [f"unapplied renames {c.result.renames}"]))
           for c in checked if c.result is None or not c.result.ok or c.result.renames]
    return "\n  ".join(bad) if bad else None


def check_unit(unit: dict, split_dir: Path, symbols: list, auto: AutoText, wibo: Path,
               toolchain: Path, target_image: Path) -> str | None:
    """None when the unit matches, else the reason. Never raises for a failing unit."""
    try:
        if ltcg_route.split_object(split_dir, unit["source"]).is_file():
            with tempfile.TemporaryDirectory() as tmp:
                ltcg_route.build_units(Path(tmp), split_dir, ROOT / SYMS, wibo, toolchain,
                                       target_image, [unit])
            return None
        return check_new_unit(unit, auto, symbols, wibo, toolchain, target_image)
    except SystemExit as error:
        text = str(error)
        output = getattr(error, "output", "")
        if output:
            lines = [l for l in output.splitlines() if "error" in l or "fatal" in l]
            text += "\n  " + "\n  ".join(lines[:6])
        return text or "failed"
    except Exception as error:  # a broken object or spec must not hide the other units
        return f"{type(error).__name__}: {error}"


def run(split_dir: Path, wibo: Path, toolchain: Path, target_image: Path, every: bool = False,
        base: str = "HEAD", jobs: int = 1, out=print) -> list[str]:
    """Check the affected units; returns one message per failing unit."""
    units = ltcg_route.load_units()
    try:
        base_units = json.loads(git("show", f"{base}:{UNITS}") or "[]")
    except ValueError:
        base_units = []
    gone = set(NAME.findall(git("show", f"{base}:{SYMS}"))) - set(NAME.findall((ROOT / SYMS).read_text()))
    picked = pick(units, base_units, changed_files(base), gone, every=every)
    if not picked:
        out(f"no LTCG unit affected ({len(units)} units, {len(gone)} renamed names)")
        return []
    for unit, why in picked:
        out(f"check {unit['source']}: {why}")
    symbols = load_symbols(ROOT / SYMS)
    auto = AutoText(split_dir)
    failures = []
    own_scratch = None
    if "TS4_LTCG_SCRATCH" not in os.environ:  # a failing link leaves its scratch: keep it out of work/
        own_scratch = tempfile.TemporaryDirectory(prefix="ltcgprecheck-")
        os.environ["TS4_LTCG_SCRATCH"] = own_scratch.name
    try:
        with ThreadPoolExecutor(max(1, min(jobs, MAX_JOBS))) as pool:
            results = pool.map(lambda item: check_unit(item[0], split_dir, symbols, auto, wibo,
                                                       toolchain, target_image), picked)
            for (unit, _why), problem in zip(picked, results):
                if problem:
                    failures.append(f"{unit['source']}: {problem}")
                    out(f"FAIL {unit['source']}\n  {problem}")
                else:
                    out(f"ok   {unit['source']}")
    finally:
        if own_scratch is not None:
            del os.environ["TS4_LTCG_SCRATCH"]
            own_scratch.cleanup()
    out(f"{len(picked) - len(failures)} of {len(picked)} LTCG unit(s) match")
    return failures


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--split-dir", type=Path, required=True)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--base", default="HEAD", help="commit of the last passing build (default HEAD)")
    ap.add_argument("-j", "--jobs", type=int, default=1, choices=(1, 2))
    ltcg_route.add_arguments(ap)
    args = ap.parse_args(argv)
    try:
        os.nice(10)
    except OSError:
        pass
    failures = run(args.split_dir.resolve(), args.ltcg_wibo.expanduser().resolve(),
                   args.ltcg_toolchain.expanduser().resolve(),
                   args.ltcg_target_image.expanduser().resolve(), args.all, args.base, args.jobs)
    if failures:
        print(f"FAILED: {len(failures)} LTCG unit(s) do not match")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
