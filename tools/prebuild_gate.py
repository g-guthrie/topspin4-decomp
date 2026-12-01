#!/usr/bin/env python3
"""Pre-build gate: every cheap check that has cost a full build, in one command.

Usage: python3 tools/prebuild_gate.py [--split-dir work/matching-b215/split] [--base HEAD]
           [--specs FILE] [-j 1|2] [--skip header|ltcg|rename|disk ...] [spec.json ...]

Run it after tools/integrate_match.py and before tools/matching.py. It runs, in this order,
and always all of them:

  disk    at least 2 GB free under work/ (a full disk fails a build like a compiler error);
  seed    every name new in symbols.txt since --base is in symbols.seed.txt too
          (tools/rename_gate.py);
  header  tools/header_guard.py: host compile of every includer of a changed
          src/xbox360/include/ts4/*.h, and type names defined in a header and in a source;
  ltcg    tools/ltcg_precheck.py: every LTCG unit the batch affects, new units included;
  rename  tools/rename_gate.py over the given specs (arguments, and one path per line of
          --specs FILE, e.g. work/b251.specs): the spec's own check must pass and print no
          RENAME line that the specs or the symbol files do not cover.

--split-dir is the split of the last passing build (default work/matching-b215/split); the
spec checks read the same build (TS4_MATCHING_DIR is set to its parent unless already set).
--base is the commit of that build. Exit 0 only when every step passes; the failures are
listed again at the end. -j 2 at most: the machine is shared with the solvers.
"""
from __future__ import annotations

import argparse
import os
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import header_guard  # noqa: E402
import rename_gate  # noqa: E402

MIN_FREE = 2 * 1024 ** 3
STEPS = ("disk", "header", "ltcg", "rename")


def check_disk(path: Path = ROOT / "work", minimum: int = MIN_FREE, usage=shutil.disk_usage) -> list[str]:
    free = usage(path if path.exists() else ROOT).free
    if free < minimum:
        return [f"disk: {free / 1024 ** 3:.1f} GB free under {path}, a build needs {minimum / 1024 ** 3:.0f} GB"]
    print(f"ok   disk: {free / 1024 ** 3:.1f} GB free")
    return []


def read_spec_list(path: Path) -> list[Path]:
    return [Path(line.strip()) for line in path.read_text().splitlines()
            if line.strip() and not line.lstrip().startswith("#")]


def check_ltcg(args) -> list[str]:
    import ltcg_precheck

    if not (args.split_dir / "obj").is_dir():
        return [f"ltcg: no split at {args.split_dir} (pass --split-dir of the last passing build)"]
    return ["ltcg: " + f for f in ltcg_precheck.run(
        args.split_dir.resolve(), args.ltcg_wibo.expanduser().resolve(),
        args.ltcg_toolchain.expanduser().resolve(), args.ltcg_target_image.expanduser().resolve(),
        base=args.base, jobs=args.jobs)]


def run_steps(steps: list[tuple[str, object]]) -> list[str]:
    """Run every step even when one fails or raises; returns all failures."""
    failures: list[str] = []
    for name, step in steps:
        print(f"== {name}", flush=True)
        try:
            failures += step()
        except SystemExit as error:
            failures.append(f"{name}: {error}")
            print(f"FAIL {name}: {error}")
        except Exception as error:  # a crashed step is a failed step, the others still run
            failures.append(f"{name}: {type(error).__name__}: {error}")
            print(f"FAIL {name}: {type(error).__name__}: {error}")
    return failures


def main(argv: list[str] | None = None) -> int:
    import ltcg_route

    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("spec", nargs="*", type=Path, help="pending specs for the rename step")
    parser.add_argument("--specs", type=Path, help="file with one spec path per line")
    parser.add_argument("--split-dir", type=Path, default=ROOT / "work" / "matching-b215" / "split")
    parser.add_argument("--base", default="HEAD")
    parser.add_argument("-j", "--jobs", type=int, default=1, choices=(1, 2))
    parser.add_argument("--skip", nargs="+", default=[], choices=STEPS, metavar="STEP",
                        help="steps to leave out: " + ", ".join(STEPS))
    ltcg_route.add_arguments(parser)
    args = parser.parse_args(argv)
    specs = list(args.spec) + (read_spec_list(args.specs) if args.specs else [])
    os.environ.setdefault("TS4_MATCHING_DIR", str(args.split_dir.resolve().parent))
    try:
        os.nice(10)
    except OSError:
        pass

    steps = [
        ("disk", check_disk),
        ("seed", lambda: rename_gate.check_seed(args.base)),
        ("header", lambda: ["header: " + f for f in header_guard.run(args.base, jobs=args.jobs)[0]]),
        ("ltcg", lambda: check_ltcg(args)),
        ("rename", lambda: ["rename: " + f for f in rename_gate.check_specs(specs)]),
    ]
    failures = run_steps([(n, s) for n, s in steps if n not in args.skip])
    if args.skip:
        print(f"skipped: {', '.join(args.skip)}")
    if failures:
        print(f"\nPREBUILD GATE FAILED: {len(failures)} failure(s)")
        for failure in failures:
            print(f"  {failure}")
        return 1
    print(f"\nPREBUILD GATE OK ({len(specs)} spec(s) checked)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
