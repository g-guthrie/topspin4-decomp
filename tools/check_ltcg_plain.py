#!/usr/bin/env python3
"""Cross-check Swing units by compiling fresh objects without linking.

Never inspect the LTCG adapter's synthetic object as compiler output. Build fresh
plain objects and validate their instructions, literal data, relocations and
unwind entries against the pinned retail image. Run after the normal LTCG build.
"""
import argparse
import json
import tempfile
from pathlib import Path

import matching
import ppc_exact_coff as coff
import verify_exact_objects as exact
from decomp_survey import Image


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--work-dir", type=Path, required=True)
    parser.add_argument("--pe", type=Path, required=True)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--wrapper", type=Path, required=True)
    parser.add_argument("sources", nargs="+")
    args = parser.parse_args()
    exact.ck(exact.sha(args.pe) in exact.PE_SHA_ALLOWED, "flat retail PE hash")
    image = Image(args.pe, flat=True)
    pdata, spans = exact.pdata_catalog(image.b)
    analysis = args.work_dir / "analysis"
    names, _ = coff.symbols_index(analysis / "symbols.txt")
    splits = exact.parse_splits((analysis / "splits.txt").read_text())
    registered = matching.ltcg_route.all_units(matching.MATCHING_UNITS)
    units = [u for u in registered if u["source"] in args.sources]
    exact.ck({u["source"] for u in units} == set(args.sources), "unknown Swing source")
    plain = [dict(u, extra_flags=u.get("extra_flags", u.get("flags", []))) for u in units]
    results = []
    with tempfile.TemporaryDirectory(dir=args.work_dir) as tmp:
        paths = matching.build_plain_units(plain, Path(tmp), args.compiler, args.wrapper, 1)
        for unit in units:
            src = unit["source"]
            target = coff.coff(args.work_dir / "split/obj" / Path(src).with_suffix(".obj"))
            rebuilt = coff.coff(paths[src])
            known = names.copy()
            for symbol, size in unit["symbols"].items():
                raw, start, rel = exact.text_piece(target, symbol, size)
                events, _, _ = coff.normalize(raw, start, rel, target["symbols"], names,
                                             names[symbol], True)
                _, _, refs = exact.text_piece(rebuilt, symbol, size)
                exact.bind_float_literals(rebuilt, refs, events, known, image)
                ctx = dict(names=known, flat=image.b, pdata=pdata, spans=spans, splits=splits)
                results.append(exact.check_function(ctx, unit, target, rebuilt, symbol, size))
    print(json.dumps(results, indent=2))


if __name__ == "__main__":
    main()
