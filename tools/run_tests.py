#!/usr/bin/env python3
"""Run every test module under tests/ in parallel, one process per module.

This is `python3 -m unittest discover -s tests -v` spread over the cores: each
tests/test*.py file runs as `python3 -m unittest discover -s tests -p <file> -v`
in its own process (so modules cannot share state), the slowest modules start
first, and the output of each module is printed in one piece when it ends.

It also checks that the modules together ran as many tests as a single
discovery of tests/ finds, so a module that fails to import or a pattern that
misses a file cannot go unnoticed.

Exit status 0 only when every module passed.

Usage: python3 tools/run_tests.py [-j N]
"""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
import time
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TESTS = ROOT / "tests"

# Modules that take longest on CI start first (measured; see docs/ci.md).
SLOW_FIRST = ("test_fn_equiv_q5f", "test_symbol_map", "test_fn_equiv")

RAN = re.compile(r"^Ran (\d+) tests? in ", re.M)


def run_module(name: str) -> tuple[str, int, str, float, int]:
    start = time.perf_counter()
    result = subprocess.run(
        [sys.executable, "-m", "unittest", "discover", "-s", str(TESTS), "-t", str(TESTS),
         "-p", f"{name}.py", "-v"],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )
    ran = RAN.search(result.stdout)
    return name, result.returncode, result.stdout, time.perf_counter() - start, int(ran.group(1)) if ran else 0


def count_tests(suite) -> int:
    return sum(count_tests(t) if isinstance(t, unittest.TestSuite) else 1 for t in suite)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 1)
    args = parser.parse_args()

    modules = sorted(p.stem for p in TESTS.glob("test*.py"))
    modules.sort(key=lambda m: (SLOW_FIRST.index(m) if m in SLOW_FIRST else len(SLOW_FIRST)))

    # as `python3 -m unittest discover -s tests` does: the checkout root (cwd) and tests/ are importable
    sys.path[:0] = [str(TESTS), str(ROOT)]
    expected = count_tests(unittest.defaultTestLoader.discover(str(TESTS), top_level_dir=str(TESTS)))

    start = time.perf_counter()
    failed, total, timings = [], 0, []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for name, code, output, seconds, ran in pool.map(run_module, modules):
            sys.stdout.write(f"===== {name} ({seconds:.1f} s, {ran} tests, exit {code})\n{output}\n")
            sys.stdout.flush()
            total += ran
            timings.append((seconds, name))
            if code != 0:
                failed.append(name)

    print("===== slowest modules")
    for seconds, name in sorted(timings, reverse=True)[:8]:
        print(f"{seconds:8.1f} s  {name}")
    print(f"===== {len(modules)} modules, {total} tests in {time.perf_counter() - start:.1f} s")
    if total != expected:
        print(f"FAILED: the modules ran {total} tests, but discovery finds {expected}")
        return 1
    if failed:
        print("FAILED modules: " + ", ".join(failed))
        return 1
    print("OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
