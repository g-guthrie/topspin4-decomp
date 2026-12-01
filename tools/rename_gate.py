#!/usr/bin/env python3
"""Rename gate: reject a spec whose own check prints a RENAME its "renames" does not carry.

Usage: python3 tools/rename_gate.py [--base HEAD] [--matching-dir work/matching-bNN] [--seed-only] [spec.json ...]

tools/fn_check.py and tools/fn_check_ltcg.py accept a relocation against a placeholder
(fn_/lbl_/jumptable_) when the candidate calls it by a new name, and print

    RENAME fn_8856AAF8 -> _blkmov

The unit only matches in the build when that rename is applied, and a fresh analysis starts
from config/54540859/symbols.seed.txt, so the rename has to be in both symbol files (b247 lost
two builds to exactly this). The gate does two things:

1. For every spec it runs the spec's own check (fn_check_ltcg.py for "route": "ltcg",
   fn_check.py otherwise; "route": "equiv" has no byte check and is skipped) and fails the
   spec when
   - the check does not exit 0, or
   - a RENAME line is not covered. A rename old -> new is covered when a spec of the same
     run carries it in "renames", or maps a function to `new` at the address of `old`, or
     both symbol files already have `new` at that address.
2. Seed check (always, no compiler): every name that the working-tree symbols.txt has and the
   symbols.txt of --base (default HEAD) does not have must also be in symbols.seed.txt at the
   same address.

tools/integrate_match.py runs step 1 before it changes anything, and tools/prebuild_gate.py
runs both steps. Exit 0 when nothing fails.

The checks read the split of TS4_MATCHING_DIR like the tools they run (--matching-dir sets it;
without either they read work/matching, which is usually stale). A split older than a rename
only adds RENAME lines for names that both symbol files already have, which are covered.
The checks run one at a time, under nice.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config" / "54540859"
SYMBOLS = CONFIG / "symbols.txt"
SEED = CONFIG / "symbols.seed.txt"
RENAME = re.compile(r"^RENAME (\S+) -> (\S+)\s*$", re.M)
LINE = re.compile(r"^(\S+) = (\.?\w+):0x([0-9A-Fa-f]+);", re.M)
PLACEHOLDER = re.compile(r"^(?:fn|lbl|jumptable)_([0-9A-Fa-f]{8})$")


def parse_renames(output: str) -> dict[str, str]:
    """{placeholder: new name} from the RENAME lines of a fn_check/fn_check_ltcg run."""
    return dict(RENAME.findall(output))


def check_command(spec: dict) -> list[str] | None:
    """The command that checks a spec, as the build will compile it; None when there is none."""
    route = spec.get("route")
    if route == "equiv":
        return None
    mappings = [f"{name}={address}" for name, address in spec["functions"].items()]
    if route == "ltcg":
        cmd = [sys.executable, "tools/fn_check_ltcg.py", spec["source"], *mappings, "--quiet"]
        for entry in spec.get("context", []):
            cmd += ["--context", entry]
        for name in spec.get("include", []):
            cmd += ["--include", name]
        if spec.get("no_include"):
            cmd.append("--no-include")
    else:
        cmd = [sys.executable, "tools/fn_check.py", spec["source"], *mappings]
    if spec.get("flags"):
        cmd += ["--flags", *spec["flags"]]  # last: --flags takes every following word
    return cmd


def read_names(text: str) -> dict[str, int]:
    """{name: address} of a symbols file; the first line of a name wins."""
    out: dict[str, int] = {}
    for name, _section, address in LINE.findall(text):
        out.setdefault(name, int(address, 16))
    return out


def batch_cover(specs: list[dict]) -> tuple[dict[str, str], dict[int, set[str]]]:
    """What a run of specs renames: ({old: new} of "renames", {address: function names})."""
    renames: dict[str, str] = {}
    functions: dict[int, set[str]] = {}
    for spec in specs:
        renames.update(spec.get("renames", {}))
        for name, address in spec.get("functions", {}).items():
            functions.setdefault(int(address, 16), set()).add(name)
    return renames, functions


def uncovered(printed: dict[str, str], renames: dict[str, str], functions: dict[int, set[str]],
              symbols: dict[str, int], seed: dict[str, int]) -> list[str]:
    """One message per printed RENAME that nothing applies to both symbol files."""
    problems = []
    for old, new in sorted(printed.items()):
        if old in renames:
            if renames[old] != new:
                problems.append(f"RENAME {old} -> {new}: the specs rename it to {renames[old]}")
            continue
        match = PLACEHOLDER.match(old)
        address = int(match.group(1), 16) if match else symbols.get(old)
        if address is not None and new in functions.get(address, ()):
            continue
        if address is not None and symbols.get(new) == address:
            if seed.get(new) == address:
                continue
            problems.append(f"RENAME {old} -> {new}: in symbols.txt and not in symbols.seed.txt")
            continue
        problems.append(f'RENAME {old} -> {new}: add "{old}": "{new}" to the spec\'s "renames"')
    return problems


def run_check(cmd: list[str]) -> tuple[int, str]:
    result = subprocess.run(["nice", "-n", "10", *cmd], cwd=ROOT, capture_output=True, text=True,
                            errors="replace", env=os.environ)
    return result.returncode, result.stdout + result.stderr


def check_specs(paths: list[Path], runner=run_check, symbols_text: str | None = None,
                seed_text: str | None = None, out=print) -> list[str]:
    """Run every spec's check; returns the failures ("<spec>: <reason>")."""
    failures: list[str] = []
    specs: list[tuple[Path, dict]] = []
    for path in paths:
        try:
            specs.append((path, json.loads(Path(path).read_text())))
        except (OSError, ValueError) as error:
            failures.append(f"{path}: unreadable spec ({error})")
    renames, functions = batch_cover([spec for _path, spec in specs])
    symbols = read_names(SYMBOLS.read_text() if symbols_text is None else symbols_text)
    seed = read_names(SEED.read_text() if seed_text is None else seed_text)
    for path, spec in specs:
        cmd = check_command(spec)
        if cmd is None:
            out(f"skip {path}: route {spec.get('route')} has no byte check")
            continue
        code, output = runner(cmd)
        problems = uncovered(parse_renames(output), renames, functions, symbols, seed)
        if code != 0:
            tail = [l for l in output.strip().splitlines() if l.startswith(("FAIL", "RENAME"))]
            tail = tail or output.strip().splitlines()[-3:]
            problems.insert(0, f"check exits {code}: " + " | ".join(l.strip()[:200] for l in tail[:4]))
        if problems:
            failures += [f"{path}: {p}" for p in problems]
            out(f"FAIL {path}")
            for problem in problems:
                out(f"  {problem}")
            out("  command: " + " ".join(cmd[1:]))
        else:
            out(f"ok   {path}")
    return failures


def seed_gaps(base_text: str, symbols_text: str, seed_text: str) -> list[str]:
    """Names new in symbols.txt since the base that symbols.seed.txt lacks (or has elsewhere)."""
    base = read_names(base_text)
    seed = read_names(seed_text)
    problems = []
    for name, address in read_names(symbols_text).items():
        if name in base or PLACEHOLDER.match(name):
            continue
        if name not in seed:
            problems.append(f"{name} (0x{address:08X}) is in symbols.txt and not in symbols.seed.txt")
        elif seed[name] != address:
            problems.append(f"{name} is at 0x{address:08X} in symbols.txt and 0x{seed[name]:08X} "
                            f"in symbols.seed.txt")
    return problems


def check_seed(base: str = "HEAD", out=print) -> list[str]:
    result = subprocess.run(["git", "show", f"{base}:{SYMBOLS.relative_to(ROOT).as_posix()}"],
                            cwd=ROOT, capture_output=True, text=True)
    if result.returncode:
        return [f"cannot read symbols.txt of {base}: {result.stderr.strip()}"]
    problems = seed_gaps(result.stdout, SYMBOLS.read_text(), SEED.read_text())
    for problem in problems:
        out(f"FAIL seed: {problem}")
    if not problems:
        out(f"ok   seed: every name new since {base} is in symbols.seed.txt")
    return [f"seed: {p}" for p in problems]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("specs", nargs="*", type=Path)
    parser.add_argument("--base", default="HEAD", help="commit the seed check compares with")
    parser.add_argument("--seed-only", action="store_true", help="do not run the specs' checks")
    parser.add_argument("--matching-dir", type=Path,
                        help="work directory whose split the checks read (sets TS4_MATCHING_DIR)")
    args = parser.parse_args(argv)
    if args.matching_dir:
        os.environ["TS4_MATCHING_DIR"] = str(args.matching_dir.expanduser().absolute())
    failures = check_seed(args.base)
    if not args.seed_only:
        failures += check_specs(args.specs)
    if failures:
        print(f"rename gate: {len(failures)} failure(s)")
        return 1
    print(f"rename gate: OK ({0 if args.seed_only else len(args.specs)} spec(s))")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
