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
# Modules made of many independent emulator tests are split into this many processes,
# each running every Nth test of the module by id, so no single module is the critical path.
SPLIT = {"test_fn_equiv_q5f": 4, "test_fn_equiv": 3}
# Single tests that take several seconds alone get a process of their own and start first.
SLOW_TESTS = (
    "test_fn_equiv_q5f.StrideTests.test_loop_is_covered_and_requested_trials_recorded",
    "test_fn_equiv.EquivTests.test_begin_end_loop_reaches_its_exit",
)

RAN = re.compile(r"^Ran (\d+) tests? in ", re.M)


def run_module(job: tuple[str, list[str]]) -> tuple[str, int, str, float, int]:
    name, ids = job
    start = time.perf_counter()
    if ids:  # one slice of a split module: the same import path as discovery (tests/ first, then the root)
        command = [sys.executable, "-m", "unittest", "-v", *ids]
        env = dict(os.environ, PYTHONPATH=os.pathsep.join(filter(None, [str(TESTS), os.environ.get("PYTHONPATH")])))
    else:
        command = [sys.executable, "-m", "unittest", "discover", "-s", str(TESTS), "-t", str(TESTS),
                   "-p", f"{name}.py", "-v"]
        env = None
    result = subprocess.run(command, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    ran = RAN.search(result.stdout)
    return name, result.returncode, result.stdout, time.perf_counter() - start, int(ran.group(1)) if ran else 0


def test_ids(suite):
    for test in suite:
        if isinstance(test, unittest.TestSuite):
            yield from test_ids(test)
        else:
            yield test.id()


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 1)
    args = parser.parse_args()

    modules = sorted(p.stem for p in TESTS.glob("test*.py"))
    modules.sort(key=lambda m: (SLOW_FIRST.index(m) if m in SLOW_FIRST else len(SLOW_FIRST)))

    # as `python3 -m unittest discover -s tests` does: the checkout root (cwd) and tests/ are importable
    sys.path[:0] = [str(TESTS), str(ROOT)]
    ids = list(test_ids(unittest.defaultTestLoader.discover(str(TESTS), top_level_dir=str(TESTS))))
    expected = len(ids)

    jobs = [(test_id, [test_id]) for test_id in SLOW_TESTS if test_id in ids]
    for name in modules:
        parts = SPLIT.get(name, 1)
        own = [i for i in ids if i.startswith(name + ".") and i not in SLOW_TESTS]
        if parts > 1 and own:
            jobs += [(f"{name}[{k + 1}/{parts}]", own[k::parts]) for k in range(parts) if own[k::parts]]
        else:
            jobs.append((name, []))

    start = time.perf_counter()
    failed, total, timings = [], 0, []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for name, code, output, seconds, ran in pool.map(run_module, jobs):
            sys.stdout.write(f"===== {name} ({seconds:.1f} s, {ran} tests, exit {code})\n{output}\n")
            sys.stdout.flush()
            total += ran
            timings.append((seconds, name))
            if code != 0:
                failed.append(name)

    print("===== slowest modules")
    for seconds, name in sorted(timings, reverse=True)[:8]:
        print(f"{seconds:8.1f} s  {name}")
    print(f"===== {len(modules)} modules in {len(jobs)} processes, {total} tests in {time.perf_counter() - start:.1f} s")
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
