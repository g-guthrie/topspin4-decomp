#!/usr/bin/env python3
"""Summarise the guest's file accesses from a headless run (RC3).

Input: the REX_FILE_LOG csv written by the patched runtime (tools/recomp/patches/rexglue/0006), one
line per successful NtCreateFile/NtOpenFile (O) and per NtReadFile (R), stamped with the VdSwap count,
plus the run's watch.csv (TS4_WATCH) for the RUI scene name active at each swap.

  python3 tools/recomp/file_access.py RUN/files_raw.csv RUN/watch.csv OUTDIR \
      [--iso IMAGE.iso] [--inventory work/disc/inventory]

Writes into OUTDIR:
  file_access.csv   one row per distinct read (path, offset, size, first_swap, scene, count,
                    plus the .arc member(s) the range falls in when --iso is given)
  file_summary.csv  per file: file size, opens, reads, bytes read, distinct bytes, merged ranges,
                    first/last swap, scenes
  scene_summary.csv per scene (scene at the swap of the read): reads, bytes, files. "(no scene)" =
                    the RUI scene chain was unreadable: the Loader phase, and Part switches
  arc_members.csv   per .arc member touched (--iso): arc, member hash, name, offset, size, first swap,
                    scene, bytes of the member covered by reads

With --iso, each .arc's FAT is read straight from the disc image (tools/xiso.py walk, then
tools/ts4data/arc.py Arc on the header bytes only), so nothing is extracted. Member names come from
the inventory TSVs (key<TAB>...<TAB>name) when given. Standard library only.
"""
from __future__ import annotations

import argparse
import bisect
import csv
import os
import struct
import sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", "ts4data"))


def norm_path(p: str) -> str:
    while "\\\\" in p:
        p = p.replace("\\\\", "\\")
    return p


def disc_rel(p: str) -> str | None:
    pre = "\\Device\\Cdrom0\\"
    return p[len(pre):].replace("\\", "/") if p.startswith(pre) else None


def scene_lookup(watch_csv: str):
    swaps, scenes = [], []
    with open(watch_csv, newline="") as f:
        r = csv.reader(f)
        head = next(r)
        si = head.index("scene_name") if "scene_name" in head else None
        last = None
        for row in r:
            if si is None or len(row) <= si:
                continue
            s = row[si] or "(no scene)"
            if s != last:
                swaps.append(int(row[0]))
                scenes.append(s)
                last = s

    def at(swap: int) -> str:
        i = bisect.bisect_right(swaps, swap) - 1
        return scenes[i] if i >= 0 else "(no scene)"
    return at


def merge(ranges):
    out = []
    for a, b in sorted(ranges):
        if out and a <= out[-1][1]:
            out[-1][1] = max(out[-1][1], b)
        else:
            out.append([a, b])
    return out


def load_arc_fats(iso: str, arc_paths, names):
    import xiso  # tools/xiso.py
    from arc import Arc  # tools/ts4data/arc.py
    fats = {}
    with open(iso, "rb") as h:
        base, root_sector, root_size = xiso.find_partition(h)
        index = {p.lower(): (sec, size) for p, sec, size, is_dir in xiso.walk(h, base, root_sector, root_size)
                 if not is_dir}
        for rel in arc_paths:
            ent = index.get(rel.lower())
            if not ent:
                continue
            sec, size = ent
            h.seek(base + sec * xiso.SECTOR)
            head = h.read(16)
            fat_size = struct.unpack_from(">I", head, 0)[0]
            if fat_size == 0xFFFFFFFF:
                fat_size = struct.unpack_from(">I", head, 12)[0]
            h.seek(base + sec * xiso.SECTOR)
            a = Arc(h.read(16 + fat_size))
            starts = sorted((a.data_start + off, a.data_start + off + sz, hsh) for hsh, off, sz in a.entries)
            fats[rel] = (a, starts)
    return fats


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("raw")
    ap.add_argument("watch")
    ap.add_argument("outdir")
    ap.add_argument("--iso")
    ap.add_argument("--inventory")
    args = ap.parse_args(argv)
    scene_at = scene_lookup(args.watch)

    opens = defaultdict(int)
    sizes = {}
    reads = {}  # (path, off, size) -> [first_swap, count, bytes]
    with open(args.raw, newline="") as f:
        r = csv.reader(f)
        next(r)
        for row in r:
            if len(row) < 5:
                continue
            op, swap, _h, path = row[0], int(row[1]), row[2], norm_path(row[3])
            if op == "O":
                opens[path] += 1
                sizes[path] = int(row[4] or 0)
            elif op == "R" and len(row) >= 7:
                off, req, got = int(row[4]), int(row[5]), int(row[6])
                if got == 0:
                    continue
                k = (path, off, got)
                if k in reads:
                    reads[k][1] += 1
                else:
                    reads[k] = [swap, 1]

    names = {}
    if args.inventory and os.path.isdir(args.inventory):
        for fn in os.listdir(args.inventory):
            if not fn.endswith(".arc.tsv"):
                continue
            arc = fn[:-4]
            for line in open(os.path.join(args.inventory, fn), encoding="utf-8", errors="replace"):
                if line.startswith("#"):
                    continue
                parts = line.rstrip("\n").split("\t")
                if len(parts) >= 6 and parts[5]:
                    names[(arc.lower(), parts[0].lower())] = parts[5]

    arc_paths = sorted({disc_rel(p) for p, _, _ in reads if disc_rel(p) and p.lower().endswith(".arc")})
    fats = load_arc_fats(args.iso, arc_paths, names) if args.iso else {}

    os.makedirs(args.outdir, exist_ok=True)
    member_hits = {}  # (arc, hash) -> [first_swap, scene, start, end, covered ranges]
    per_file = defaultdict(lambda: {"reads": 0, "bytes": 0, "ranges": [], "first": None, "last": 0,
                                    "scenes": set()})
    per_scene = defaultdict(lambda: {"reads": 0, "bytes": 0, "files": set()})
    with open(os.path.join(args.outdir, "file_access.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["path", "offset", "size", "first_swap", "scene", "count", "arc_members"])
        for (path, off, size), (swap, count) in sorted(reads.items(), key=lambda kv: (kv[1][0], kv[0])):
            scene = scene_at(swap)
            rel = disc_rel(path)
            members = []
            if rel in fats:
                _a, starts = fats[rel]
                i = bisect.bisect_right(starts, (off, 1 << 62, 0)) - 1
                i = max(i, 0)
                while i < len(starts) and starts[i][0] < off + size:
                    s, e, hsh = starts[i]
                    if e > off:
                        key = "%08x" % hsh
                        nm = names.get((os.path.basename(rel).lower(), key), "")
                        members.append(nm or "0x" + key)
                        mk = (rel, hsh)
                        if mk not in member_hits:
                            member_hits[mk] = [swap, scene, s, e, nm, []]
                        member_hits[mk][5].append((max(s, off), min(e, off + size)))
                    i += 1
            w.writerow([path, off, size, swap, scene, count,
                        ";".join(members[:8]) + (";+%d" % (len(members) - 8) if len(members) > 8 else "")])
            pf = per_file[path]
            pf["reads"] += count
            pf["bytes"] += size * count
            pf["ranges"].append((off, off + size))
            pf["first"] = swap if pf["first"] is None else min(pf["first"], swap)
            pf["last"] = max(pf["last"], swap)
            pf["scenes"].add(scene)
            ps = per_scene[scene]
            ps["reads"] += count
            ps["bytes"] += size * count
            ps["files"].add(path)

    with open(os.path.join(args.outdir, "file_summary.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["path", "file_size", "opens", "reads", "bytes_read", "distinct_bytes", "n_ranges",
                    "first_swap", "last_swap", "scenes", "ranges"])
        for path in sorted(set(per_file) | set(opens)):
            pf = per_file.get(path)
            m = merge(pf["ranges"]) if pf else []
            distinct = sum(b - a for a, b in m)
            rng = " ".join("%X-%X" % (a, b) for a, b in m[:40]) + (" ..." if len(m) > 40 else "")
            w.writerow([path, sizes.get(path, ""), opens.get(path, 0), pf["reads"] if pf else 0,
                        pf["bytes"] if pf else 0, distinct, len(m), pf["first"] if pf else "",
                        pf["last"] if pf else "", "|".join(sorted(pf["scenes"])) if pf else "", rng])

    with open(os.path.join(args.outdir, "scene_summary.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["scene", "reads", "bytes_read", "n_files", "files"])
        for scene, ps in sorted(per_scene.items(), key=lambda kv: -kv[1]["bytes"]):
            w.writerow([scene, ps["reads"], ps["bytes"], len(ps["files"]),
                        " ".join(sorted(p.rsplit("\\", 1)[-1] for p in ps["files"]))])

    if fats:
        with open(os.path.join(args.outdir, "arc_members.csv"), "w", newline="") as f:
            w = csv.writer(f)
            w.writerow(["arc", "member_hash", "name", "member_offset", "member_size", "first_swap",
                        "scene", "covered_bytes"])
            for (rel, hsh), (swap, scene, s, e, nm, cov) in sorted(member_hits.items(),
                                                                    key=lambda kv: (kv[1][0], kv[0])):
                covered = sum(b - a for a, b in merge(cov))
                w.writerow([rel, "0x%08X" % hsh, nm, s, e - s, swap, scene, covered])
        tot = {rel: len(st) for rel, (_a, st) in fats.items()}
        hit = defaultdict(int)
        for rel, _h in member_hits:
            hit[rel] += 1
        for rel in sorted(tot):
            print("%-40s members touched %5d of %5d" % (rel, hit[rel], tot[rel]))

    tb = sum(p["bytes"] for p in per_file.values())
    td = sum(sum(b - a for a, b in merge(p["ranges"])) for p in per_file.values())
    print("files %d, reads %d, bytes read %d, distinct bytes %d" %
          (len(per_file), sum(p["reads"] for p in per_file.values()), tb, td))
    return 0


if __name__ == "__main__":
    sys.exit(main())
