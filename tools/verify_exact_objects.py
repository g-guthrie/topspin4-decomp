#!/usr/bin/env python3
"""Independent full-object exact checker for main's matched Swing objects.

Provenance: adapted from the StreamyUnkle fork of this project (PR #11, git ref
`pr11`, commit faf709ba838a2579e1a25881414a0378d6ea4cf9,
`tools/verify_exact_objects.py`). The per-function checks (`text_piece`,
`symmetric_aliases`, `pdata_entry`, `seed_registry`, `pdata_catalog`, the
duplicate-definition scan and the relocation normalization in
tools/ppc_exact_coff.py) are the fork's, unchanged in substance. What changed
is the inventory and layout: the fork read its own unit manifests and build
receipts; this version reads main's `MATCHING_UNITS` (as an AST literal from
tools/matching.py, never executed), `config/54540859/ltcg_units.json`,
`config/54540859/objects.json`, and a finished `tools/matching.py` work
directory (`analysis/symbols.txt`, `analysis/splits.txt`, `split/obj/`,
`rebuilt/`, `objdiff-project/objdiff.json` and `report.json`). The fork's
provenance-receipt checks (INPUTS.json, BUILD-RECEIPT.json, pinned tool hashes)
have no counterpart in main and are not ported; instead the receipt records the
hash of every input read.

What it checks, for every function main claims as matching (objdiff similarity
is never an acceptance criterion):

  * the function is a single external definition in both the split target
    object and the rebuilt object, in `.text`, and the next function symbol (or
    the section end) is exactly at the claimed size: whole-extent, no padding;
  * the target extent equals the flat retail image bytes at the function's
    address (address from the build's `analysis/symbols.txt`, cross-checked
    against the name's `_XXXXXXXX` suffix and the unit's `splits.txt` ranges);
  * after masking relocation fields, the target and rebuilt code are
    byte-identical, and every relocation resolves to the same virtual address
    and addend on both sides (ADDR32, REL24, REL14, REFHI/REFLO/PAIR only;
    any other kind or an unresolvable name fails closed);
  * `.pdata`: exactly one entry for the function on both sides when the retail
    image has one, none when it has none, with identical packed length/flags.

Per unit it also checks the external-function inventory of both objects equals
the claimed symbol set (the fork's whole-object condition), and across the
whole rebuilt tree it reports duplicate external function definitions.

Usage:

    python3 tools/flatten_pe.py --output work/exact-crosscheck/Swing_DLL.flat.pe
    python3 tools/verify_exact_objects.py \\
        --pe work/exact-crosscheck/Swing_DLL.flat.pe \\
        --work-dir work/matching-latest \\
        --rev HEAD \\
        --out work/exact-crosscheck/receipt.json

`--rev` reads tools/matching.py, ltcg_units.json, objects.json and
symbols.seed.txt from that git revision (use the commit the work directory was
built from); without it the working tree is read. `--only SOURCE` (repeatable)
restricts the run to some units. The receipt is create-new JSON with per-unit
and per-function verdicts; it holds hashes and counts only, no game bytes.
Exit status is 0 only when every claimed function and unit is exact and every
duplicate external function definition is an IMAGE_COMDAT_SELECT_ANY COMDAT.

Standard library only (Python 3.9+). A full run takes about 3.5 minutes.
"""
from __future__ import annotations

import argparse
import ast
import hashlib
import json
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ppc_exact_coff as P  # noqa: E402

ck = P.ck
sha = P.sha
ROOT = Path(__file__).resolve().parents[1]
VERSION = "54540859"
IMAGE_BASE = 0x88000000
PE_SHA_ALLOWED = {
    "7b92548a9c2158b78928e0e3b31760e341aad6cbccf58a7112da761125c4b936",  # fork: historical T02 flat image
    "d78f393eb434b283040f002cd5346b0a70732df8b1fc0798c7a0be8546f27997",  # tools/flatten_pe.py output
}
IMAGE_COMDAT_SELECT_ANY = 2
ADDRESS_SUFFIX = re.compile(r"_([0-9A-Fa-f]{8})$")


# --------------------------------------------------------------- fork checks

def pdata_catalog(flat):
    pe = struct.unpack_from("<I", flat, 0x3c)[0]
    ck(flat[pe:pe+4] == b"PE\0\0", "PE signature")
    opt = pe + 24
    ck(struct.unpack_from("<I", flat, opt+28)[0] == IMAGE_BASE, "PE image base")
    rva, length = struct.unpack_from("<II", flat, opt+96+3*8)
    ck(length % 8 == 0 and rva+length <= len(flat), "pdata directory bounds")
    found, spans = {}, []
    for off in range(0, length, 8):
        begin, packed = struct.unpack_from(">II", flat, rva+off)
        size = ((packed >> 8) & 0x3fffff) * 4
        ck(size > 0 and begin not in found, "duplicate/zero retail pdata")
        found[begin] = {"entry_va": IMAGE_BASE+rva+off, "packed": packed, "size": size}
        spans.append((begin, begin+size))
    return found, sorted(spans)


def ext_defs(c):
    if "_ext_defs" not in c:  # memoized per parsed object; same predicate as the fork
        c["_ext_defs"] = [s for s in c["symbols"].values() if s["section"] > 0 and s["storage"] == 2 and s["type"] & 0x20]
    return c["_ext_defs"]


def function_starts(c, section):
    """Values of every function symbol (any storage class) in one section."""
    if "_starts" not in c:
        starts = defaultdict(list)
        for x in c["symbols"].values():
            if x["type"] & 0x20:
                starts[x["section"]].append(x["value"])
        c["_starts"] = starts
    return c["_starts"].get(section, [])


def seed_registry(seed_text, names):
    """Merge pinned source symbol registry; reject any conflicting address."""
    out = dict(names)
    for line in seed_text.splitlines():
        m = re.match(r"^(\S+) = \.?([A-Za-z0-9_]+):0x([0-9A-Fa-f]+);", line)
        if m:
            name, section, addr = m.groups(); va = int(addr, 16)
            ck(name not in out or out[name] == va, f"conflicting seed symbol VA: {name}")
            out[name] = va
    return out


def bind_float_literals(rebuilt, refs, original, names, image):
    """Resolve MSVC single- and double-precision pool symbols at corresponding REFHI sites."""
    sites = {e["offset"]: e for e in original if e["kind"] == "REFHI"}
    for offset, index, kind in refs:
        if kind != 16:
            continue
        sym = rebuilt["symbols"][index]
        name = sym["name"]
        if not name.startswith("__real@"):
            continue
        site = sites.get(offset)
        if not site or not site["addends"] or any(site["addends"]):
            raise ValueError(f"{name}: expected a direct reference to a literal")
        address = site["symbol_va"]
        if not 0 < sym["section"] <= len(rebuilt["sections"]):
            raise ValueError(f"{name}: missing constant definition")
        sec = rebuilt["sections"][sym["section"] - 1]
        data = sec["data"]
        # Only accept a standalone read-only float or double with no internal relocations.
        if (sec["name"] != ".rdata" or sym["value"] or sec["rel"] or len(data) not in (4, 8)
                or name != "__real@" + data.hex()
                or image.words(address, len(data)) != struct.unpack(">I" if len(data) == 4 else ">II", data)):
            raise ValueError(f"{name}: literal differs from original at {address:08X}")
        if names.setdefault(name, address) != address:
            raise ValueError(f"{name}: conflicting literal addresses")


def symmetric_aliases(trel, brel, tsyms, bsyms, known):
    tnames = dict(known); bnames = dict(known); aliases = []
    t = {(o, k): tsyms[i]["name"] for o, i, k in trel if k != 18}
    b = {(o, k): bsyms[i]["name"] for o, i, k in brel if k != 18}
    ck(len(t) == sum(k != 18 for _, _, k in trel) and len(b) == sum(k != 18 for _, _, k in brel), "duplicate relocation slot")
    for slot, tname in t.items():
        bname = b.get(slot)
        if bname is None:
            continue
        if tname not in tnames and bname in bnames:
            m = re.fullmatch(r"(?:fn|lbl)_([0-9A-F]{8})", tname)
            ck(m is not None and int(m.group(1), 16) == bnames[bname], "target alias registry/slot mismatch")
            tnames[tname] = bnames[bname]; aliases.append({"side": "target", "slot": slot, "alias": tname, "canonical": bname, "va": tnames[tname]})
        if bname not in bnames and tname in tnames:
            m = re.fullmatch(r"(?:fn|lbl)_([0-9A-F]{8})", bname)
            ck(m is not None and int(m.group(1), 16) == tnames[tname], "base alias registry/slot mismatch")
            bnames[bname] = tnames[tname]; aliases.append({"side": "base", "slot": slot, "alias": bname, "canonical": tname, "va": bnames[bname]})
    return tnames, bnames, aliases


def text_piece(c, symbol, size):
    defs = [s for s in ext_defs(c) if s["name"] == symbol]
    ck(len(defs) == 1, f"external function definition count {len(defs)}")
    s = defs[0]; section = c["sections"][s["section"]-1]
    ck(section["name"] == ".text", "function not in text")
    begin = s["value"]; end = begin+size
    ck(end <= len(section["data"]), "truncated function code")
    # All function symbols, including static helpers, establish boundaries.
    later = [v for v in function_starts(c, s["section"]) if v > begin]
    boundary = min(later, default=len(section["data"]))
    ck(boundary == end, f"code boundary/padding differs from declared length: +{boundary-begin} versus {size}")
    rel = [(off-begin, idx, typ) for off, idx, typ in section["rel"] if begin <= off < end]
    ck(all(off >= 0 and off+4 <= size and off % 4 == 0 for off, _, _ in rel), "invalid code relocation offset")
    return section["data"][begin:end], begin, rel


def pdata_entry(c, symbol, address, size, retail, target):
    secs = [s for s in c["sections"] if s["name"] == ".pdata"]
    if not secs:
        ck(retail is None, "missing expected pdata section")
        return {"present": False}
    matches = []
    for sec_index, sec in enumerate(secs):
        ck(len(sec["data"]) % 8 == 0, "mis-sized pdata section")
        ck(len(sec["rel"]) == len(sec["data"])//8, "pdata relocation count")
        for off, idx, kind in sec["rel"]:
            ck(off % 8 == 0 and kind == 2 and idx in c["symbols"], "pdata relocation kind/slot/symbol")
            sym = c["symbols"][idx]
            ck(sym["section"] > 0 and sym["type"] & 0x20 and c["sections"][sym["section"]-1]["name"] == ".text", "pdata targets nonfunction")
            if sym["name"] == symbol:
                matches.append((sec_index, off, idx))
    ck(len(matches) == (1 if retail else 0), f"function pdata entry presence/count {len(matches)} (retail {'has' if retail else 'has no'} entry)")
    if retail is None:
        return {"present": False}
    sec_index, off, idx = matches[0]
    sec = secs[sec_index]
    raw, packed = struct.unpack_from(">II", sec["data"], off)
    ck(packed == retail["packed"] and retail["size"] == size, "pdata packed size/flags")
    ck(raw == (address if target else 0), "pdata relocation raw begin/addend")
    return {"present": True, "packed": packed}


# ------------------------------------------------------------- main's layout

def repo_text(repo: Path, rev: str | None, relative: str) -> str:
    if rev is None:
        return (repo / relative).read_text(encoding="utf-8")
    return subprocess.run(["git", "-C", str(repo), "show", f"{rev}:{relative}"],
                          check=True, capture_output=True).stdout.decode("utf-8")


def text_sha(text: str) -> str:
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def literal_matching_units(text: str) -> list[dict]:
    """Read MATCHING_UNITS from tools/matching.py as AST data, never execute it."""
    tree = ast.parse(text, filename="tools/matching.py")
    nodes = [n for n in tree.body if isinstance(n, ast.Assign)
             and any(isinstance(t, ast.Name) and t.id == "MATCHING_UNITS" for t in n.targets)]
    ck(len(nodes) == 1, "MATCHING_UNITS literal count")
    return list(ast.literal_eval(nodes[0].value))


def parse_splits(text: str) -> dict[str, list[tuple[str, int, int]]]:
    out, current = defaultdict(list), None
    for line in text.splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            current = line[:-1]
            continue
        m = re.match(r"^\s+(\S+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", line)
        if m and current and current != "Sections":
            out[current].append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    return out


def objects_status(text: str) -> dict[str, str]:
    data = json.loads(text)
    out = {}
    for group in data.values():
        if isinstance(group, dict):
            for path, entry in group.get("objects", {}).items():
                out[path] = entry.get("status") if isinstance(entry, dict) else entry
    return out


def comdat_selections(path: Path) -> dict[int, int]:
    """{1-based section number: COMDAT selection} from section-definition aux records."""
    d = path.read_bytes()
    _, _, _, sp, nsym, _, _ = struct.unpack_from("<HHIIIHH", d)
    out, i = {}, 0
    while i < nsym:
        o = sp + i * 18
        _, value, sec, _, storage, aux = struct.unpack_from("<8sIhHBB", d, o)
        if storage == 3 and aux == 1 and value == 0 and sec > 0:
            out.setdefault(sec, d[o + 18 + 14])
        i += 1 + aux
    return out


class Coffs:
    def __init__(self):
        self.cache = {}

    def __call__(self, path: Path):
        if path not in self.cache:
            self.cache[path] = P.coff(path)
        return self.cache[path]


def check_function(ctx, unit, tc, bc, symbol, size):
    names, flat, pdata, spans = ctx["names"], ctx["flat"], ctx["pdata"], ctx["spans"]
    ck(symbol in names, "symbol not in symbols.txt")
    addr = names[symbol]
    m = ADDRESS_SUFFIX.search(symbol)
    if m and 0x88000000 <= int(m.group(1), 16) < 0x90000000:
        ck(int(m.group(1), 16) == addr, "name address suffix differs from symbols.txt")
    ck(isinstance(size, int) and size > 0 and size % 4 == 0, "invalid function size")
    ranges = ctx["splits"].get(unit["source"], [])
    ck(any(sec == ".text" and lo <= addr and addr + size <= hi for sec, lo, hi in ranges), "outside the unit's splits.txt .text ranges")
    ck(not any(lo < addr < hi for lo, hi in spans), "retail pdata interior")
    expected = pdata.get(addr)
    ck(expected is None or expected["size"] == size, "retail pdata packed length differs from claimed size")
    tcode, toff, trel = text_piece(tc, symbol, size)
    bcode, boff, brel = text_piece(bc, symbol, size)
    ck(tcode == P.pe_read(flat, addr, size), "target/flat retail full extent")
    # MSVC names pooled floats by bits, whereas the split names them by
    # address. Prove each literal at its original site before resolving names.
    if unit.get("route") == "plain" and any(
            kind == 16 and bc["symbols"][idx]["name"].startswith("__real@")
            for _, idx, kind in brel):
        sites, _, _ = P.normalize(tcode, toff, trel, tc["symbols"], names, addr, True)
        if "literal_names" not in ctx:
            ctx["literal_names"] = names.copy()
        names = ctx["literal_names"]
        bind_float_literals(bc, brel, sites, names, ctx["image"])
    tnames, bnames, aliases = symmetric_aliases(trel, brel, tc["symbols"], bc["symbols"], names)
    te, tm, tp = P.normalize(tcode, toff, trel, tc["symbols"], tnames, addr, True)
    be, bm, bp = P.normalize(bcode, boff, brel, bc["symbols"], bnames, addr, False)
    ck(tm == bm, "relocation-masked code differs")
    ck(te == be, "effective relocation target or addend differs")
    pt = pdata_entry(tc, symbol, addr, size, expected, True)
    pb = pdata_entry(bc, symbol, addr, size, expected, False)
    ck(pt["present"] == pb["present"], "pdata target/base presence")
    return {"symbol": symbol, "address": f"0x{addr:08X}", "size": size,
            "target_code_sha256": hashlib.sha256(tcode).hexdigest(),
            "relocations": len(te), "relocation_kinds": sorted({e["kind"] for e in te}),
            "aliases": len(aliases), "pdata": pt["present"]}


def check_unit(ctx, unit, coffs):
    source = unit["source"]
    result = {"source": source, "object": unit["object"], "route": unit["route"],
              "flags": unit.get("extra_flags", unit.get("flags", [])),
              "functions": len(unit["symbols"]), "unit_problems": [], "exact": [], "rejected": []}
    obj = ctx["project"].get(source)
    if obj is None or not obj.get("base_path"):
        result["unit_problems"].append("not in the build's objdiff project")
        result["rejected"] = [{"symbol": s, "size": z, "reason": "unit not built"} for s, z in unit["symbols"].items()]
        return result
    build = ctx["build"]
    target, base = Path(obj["target_path"]).resolve(), Path(obj["base_path"]).resolve()
    stem = source.rsplit(".", 1)[0]
    problems = result["unit_problems"]
    if not (target.is_relative_to(build) and base.is_relative_to(build)):
        problems.append("object outside the work directory")
    if target != (build / "split" / "obj" / (stem + ".obj")).resolve() or base != (build / "rebuilt" / unit["object"]).resolve():
        problems.append("object path binding")
    if ctx["objects_status"].get(source) != "Matching":
        problems.append(f"objects.json status {ctx['objects_status'].get(source)!r}")
    if source not in ctx["splits"]:
        problems.append("no splits.txt entry")
    if not (target.is_file() and base.is_file()):
        problems.append("target/base object missing")
        result["rejected"] = [{"symbol": s, "size": z, "reason": "object missing"} for s, z in unit["symbols"].items()]
        return result
    tc, bc = coffs(target), coffs(base)
    result["target_object_sha256"], result["base_object_sha256"] = tc["sha256"], bc["sha256"]
    required = set(unit["symbols"])
    for side, c in (("target", tc), ("base", bc)):
        defined = {x["name"] for x in ext_defs(c)}
        if defined != required:
            extra, gone = sorted(defined - required), sorted(required - defined)
            problems.append({"inventory": side, "extra_count": len(extra), "extra": extra[:10],
                             "missing_count": len(gone), "missing": gone[:10]})
    if unit["route"] == "ltcg":
        # Diagnostic only, never acceptance: tools/ltcg_route.py writes the rebuilt
        # object as the split target with verified code patched in, so its
        # relocation fields hold linked values, not compiler addends.
        tt = [s["data"] for s in tc["sections"] if s["name"] == ".text"]
        bt = [s["data"] for s in bc["sections"] if s["name"] == ".text"]
        result["ltcg_text_identical_to_target"] = tt == bt
    ctx = ctx.copy()
    for symbol, size in unit["symbols"].items():
        try:
            result["exact"].append(check_function(ctx, unit, tc, bc, symbol, size))
        except Exception as error:  # noqa: BLE001 - every failure is a recorded verdict
            result["rejected"].append({"symbol": symbol, "size": size, "reason": str(error)})
    return result


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repo", type=Path, default=ROOT)
    ap.add_argument("--work-dir", type=Path, default=ROOT / "work" / "matching-latest")
    ap.add_argument("--pe", type=Path, required=True, help="flat image from tools/flatten_pe.py")
    ap.add_argument("--rev", help="git revision to read the unit inventory from (default: working tree)")
    ap.add_argument("--only", action="append", default=[], help="check only this source (repeatable)")
    ap.add_argument("--out", type=Path, required=True, help="receipt JSON (must not exist)")
    a = ap.parse_args()
    repo = a.repo.resolve(); build = a.work_dir.resolve()
    ck(not a.out.exists(), "receipt already exists")
    program_hashes = {"checker_sha256": sha(Path(__file__)), "ppc_exact_coff_sha256": sha(Path(P.__file__))}

    pe_sha = sha(a.pe)
    ck(pe_sha in PE_SHA_ALLOWED, "flat retail PE hash")
    flat = a.pe.read_bytes(); pdata, spans = pdata_catalog(flat)

    symbols_path = build / "analysis" / "symbols.txt"
    splits_path = build / "analysis" / "splits.txt"
    seed_text = repo_text(repo, a.rev, f"config/{VERSION}/symbols.seed.txt")
    names, _ = P.symbols_index(symbols_path)
    names = seed_registry(seed_text, names)
    matching_text = repo_text(repo, a.rev, "tools/matching.py")
    ltcg_text = repo_text(repo, a.rev, f"config/{VERSION}/ltcg_units.json")
    objects_text = repo_text(repo, a.rev, f"config/{VERSION}/objects.json")
    units = [dict(u, route="plain") for u in literal_matching_units(matching_text)]
    units += [dict(u, route="ltcg") for u in json.loads(ltcg_text)]
    sources = Counter(u["source"] for u in units)
    ck(all(n == 1 for n in sources.values()), "duplicate source across MATCHING_UNITS/ltcg_units")
    claimed = Counter(s for u in units for s in u["symbols"])
    ck(all(n == 1 for n in claimed.values()), "symbol claimed by two units")
    if a.only:
        units = [u for u in units if u["source"] in set(a.only)]
        ck(len(units) == len(set(a.only)), "--only names an unknown source")

    objdiff_path = build / "objdiff-project" / "objdiff.json"
    report_path = build / "objdiff-project" / "report.json"
    project = json.loads(objdiff_path.read_text(encoding="utf-8"))
    by_source = {}
    for obj in project["units"]:
        source = obj.get("metadata", {}).get("source_path")
        if source:
            ck(source not in by_source, "duplicate objdiff source")
            by_source[source] = obj
    report = json.loads(report_path.read_text(encoding="utf-8"))
    objdiff_pct = {}
    for unit in report.get("units", []):
        for fn in unit.get("functions", []):
            objdiff_pct.setdefault(fn["name"], []).append(fn.get("fuzzy_match_percent"))

    from decomp_survey import Image
    ctx = {"image": Image(a.pe, flat=True), "names": names, "flat": flat, "pdata": pdata, "spans": spans, "build": build,
           "project": by_source, "splits": parse_splits(splits_path.read_text(encoding="utf-8")),
           "objects_status": objects_status(objects_text)}
    coffs = Coffs()
    rows = []
    for i, unit in enumerate(units, 1):
        rows.append(check_unit(ctx, unit, coffs))
        if i % 500 == 0:
            print(json.dumps({"units_processed": i}), flush=True)

    # Whole rebuilt tree: a duplicate external function definition would make an
    # otherwise exact unit unsafe to link. Only duplicates whose every copy is an
    # IMAGE_COMDAT_SELECT_ANY section (inline/compiler helpers) are link-legal; with
    # /Gy every function is a COMDAT, so the COMDAT flag alone is not enough.
    definitions = defaultdict(set); select_any = defaultdict(set); missing = []
    for obj in project["units"]:
        path_text = obj.get("base_path")
        if not path_text:
            continue
        path = Path(path_text).resolve()
        if not path.is_file():
            missing.append(str(path)); continue
        c = coffs(path); selections = None
        for s in ext_defs(c):
            definitions[s["name"]].add(str(path.relative_to(build)))
            if selections is None:
                selections = comdat_selections(path)
            if selections.get(s["section"]) == IMAGE_COMDAT_SELECT_ANY:
                select_any[s["name"]].add(str(path.relative_to(build)))
    duplicates = {k: sorted(v) for k, v in definitions.items() if len(v) > 1}
    dup_conflicts = {k: v for k, v in duplicates.items() if set(v) != select_any.get(k, set())}

    exact_fn = sum(len(r["exact"]) for r in rows)
    rejected_fn = sum(len(r["rejected"]) for r in rows)
    exact_units = [r for r in rows if not r["rejected"] and not r["unit_problems"]]
    reasons = Counter()
    for r in rows:
        for x in r["rejected"]:
            reasons[re.sub(r"\+[0-9A-F]+\b", "+X", x["reason"])] += 1
    unit_problem_kinds = Counter()
    for r in rows:
        for p in r["unit_problems"]:
            unit_problem_kinds["inventory:" + p["inventory"] if isinstance(p, dict) else p] += 1
    agreement = Counter()
    for r in rows:
        exact_names = {x["symbol"] for x in r["exact"]}
        for symbol in r["exact"] + r["rejected"]:
            name = symbol["symbol"]
            pct = objdiff_pct.get(name)
            od = "objdiff-100" if pct and all(p == 100.0 for p in pct) else "objdiff-absent" if not pct else "objdiff-below-100"
            agreement[f"{'exact' if name in exact_names else 'rejected'}/{od}"] += 1
    kinds = Counter(k for r in rows for x in r["exact"] for k in x["relocation_kinds"])
    summary = {
        "units_checked": len(rows),
        "units_by_route": dict(Counter(r["route"] for r in rows)),
        "functions_claimed": exact_fn + rejected_fn,
        "functions_exact": exact_fn,
        "functions_rejected": rejected_fn,
        "bytes_claimed": sum(x["size"] for r in rows for x in r["exact"] + r["rejected"]),
        "bytes_exact": sum(x["size"] for r in rows for x in r["exact"]),
        "units_fully_exact": len(exact_units),
        "units_with_rejected_functions": sum(1 for r in rows if r["rejected"]),
        "units_with_unit_problems": sum(1 for r in rows if r["unit_problems"]),
        "unit_problem_kinds": dict(unit_problem_kinds),
        "rejection_reasons": dict(reasons.most_common()),
        "objdiff_agreement": dict(agreement),
        "exact_relocation_kinds": dict(kinds),
        "duplicate_external_function_definitions": len(duplicates),
        "duplicate_definitions_not_select_any": len(dup_conflicts),
        "missing_rebuilt_objects": len(missing),
        "objdiff_report_matched_functions": report.get("measures", {}).get("matched_functions"),
    }
    result = {
        "schema": "main-independent-full-object-exact/1",
        "summary": summary,
        "inputs": {
            "flat_pe_sha256": pe_sha, "work_dir": str(build), "rev": a.rev,
            "symbols_sha256": sha(symbols_path), "splits_sha256": sha(splits_path),
            "symbols_seed_sha256": text_sha(seed_text), "matching_py_sha256": text_sha(matching_text),
            "ltcg_units_sha256": text_sha(ltcg_text), "objects_json_sha256": text_sha(objects_text),
            "objdiff_project_sha256": sha(objdiff_path), "objdiff_report_sha256": sha(report_path),
            **program_hashes,
            "python": sys.version.split()[0],
        },
        "duplicate_definitions": duplicates,
        "duplicate_definitions_not_select_any": dup_conflicts,
        "missing_rebuilt_objects": missing,
        "units": rows,
    }
    with a.out.open("x", encoding="utf-8", newline="\n") as f:
        json.dump(result, f, sort_keys=True, indent=1); f.write("\n")
    print(json.dumps({"out": str(a.out), "sha256": sha(a.out), **{k: summary[k] for k in (
        "units_checked", "functions_claimed", "functions_exact", "functions_rejected",
        "units_fully_exact", "duplicate_definitions_not_select_any")}}))
    ok = rejected_fn == 0 and not any(r["unit_problems"] for r in rows) and not dup_conflicts and not missing
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
