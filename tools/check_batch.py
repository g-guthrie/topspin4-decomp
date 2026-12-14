#!/usr/bin/env python3
"""Recompile selected ordinary Swing sources against an existing split.

Checks function bodies, relocation targets and pdata. Does not publish a
report or verify unrelated objects. Use ltcg_precheck.py for LTCG units.
"""
import argparse
from pathlib import Path
import tempfile
import time

import icf_alias
import matching
import verify_exact_objects as exact


def select_units(sources, units):
    indexed = {u["source"]: u for u in units}
    unknown = set(sources) - indexed.keys()
    if unknown:
        raise SystemExit("Not registered as ordinary Swing sources: " + ", ".join(sorted(unknown)))
    return [indexed[source] for source in dict.fromkeys(sources)]


def main():
    start = time.perf_counter()
    tools = matching.ROOT / "work/matching-tools"
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sources", nargs="+", help="repo-relative paths from MATCHING_UNITS")
    parser.add_argument("--work-dir", type=Path, required=True, help="matching build with a current split")
    parser.add_argument("--pe", type=Path, required=True, help="flat retail image from flatten_pe.py")
    parser.add_argument("--wrapper", type=Path, default=tools / "wibo")
    parser.add_argument("--compiler-dir", type=Path, default=tools / "compilers/X360/16.00.10224.00")
    parser.add_argument("--jobs", type=int, default=1)
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    units = select_units(args.sources, matching.MATCHING_UNITS)
    work = args.work_dir.resolve()
    symbols = work / "analysis/symbols.txt"
    seed = matching.ROOT / "config" / matching.VERSION / "symbols.seed.txt"
    if exact.sha(args.pe) not in exact.PE_SHA_ALLOWED:
        raise SystemExit("Unexpected flat retail PE hash")
    flat = args.pe.read_bytes()
    pdata, spans = exact.pdata_catalog(flat)
    names, _ = exact.P.symbols_index(symbols)
    ctx = dict(names=exact.seed_registry(seed.read_text(), names), flat=flat, pdata=pdata,
               spans=spans, splits=exact.parse_splits((work / "analysis/splits.txt").read_text()))
    compiler = matching.checked_file(args.compiler_dir / "cl.exe", "Xbox compiler")
    wrapper = matching.checked_file(args.wrapper, "wrapper")
    count = 0
    with tempfile.TemporaryDirectory(dir=work, prefix="check-batch-") as tmp:
        rebuilt = matching.build_plain_units(units, Path(tmp), compiler, wrapper, args.jobs)
        icf_alias.patch_rebuilt(rebuilt.values(), symbols)
        for unit in units:
            source = unit["source"]
            target = work / "split/obj" / Path(source).with_suffix(".obj")
            if not target.is_file():
                raise SystemExit(f"No split for {source}. Refresh the split or use fn_check.py.")
            tc, bc = exact.P.coff(target), exact.P.coff(rebuilt[source])
            for name, size in unit["symbols"].items():
                try:
                    exact.check_function(ctx, unit, tc, bc, name, size)
                except ValueError as exc:
                    raise SystemExit(f"{source}: {name}: {exc}") from exc
                count += 1
    print(f"Verified {count} functions in {len(units)} units in {time.perf_counter()-start:.2f}s")


if __name__ == "__main__":
    main()
