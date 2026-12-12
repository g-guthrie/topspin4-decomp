#!/usr/bin/env python3
"""Input-latency report for a keyboard run of the native build (docs/port/input-and-latency.md).

    python3 tools/recomp/latency_report.py RUN_DIR [--cols s_btn_lvl,s_pos.x,...]

Reads, from RUN_DIR (written by tools/recomp/rexproj with TS4_KEY_SCRIPT):
  input.csv   TS4_INPUT_LOG: key events (UI thread) and every guest poll of the keyboard pad
  swaps.csv   TS4_SWAP_LOG: host time of every VdSwap (guest frame boundary)
  watch.csv   TS4_WATCH: guest memory per swap (watch_input.txt)
  pollwatch.csv (optional) TS4_POLL_WATCH: the same watch list read on the guest thread inside
              every keyboard-pad poll, i.e. once per simulation tick, before that tick's mapper and
              gameplay step. This is the exact measure: a field that differs in poll row i+1
              changed during tick i, so "@0" = the tick that read the key acted on it.

Conventions. "swap k" = the k-th VdSwap. A poll logged with swap=k runs in guest frame k+1 (after
swap k, before swap k+1). The watch row k+1 is read within ~0.2 ms after swap k+1, so it shows the
state frame k+1 produced. Game lag in frames = (first watch row that changed) - (poll swap + 1);
0 means the frame that read the key already acted on it. The per-swap watch is sampled by a host
thread at VdSwap time, which races the simulation thread (one tick per frame, measured with gdb and
pollwatch.csv), so it shows 0/2-tick aliasing; trust the pollwatch section when it is present.
Standard library only.
"""
import argparse
import bisect
import csv
import os
import statistics


def load(path):
    with open(path, newline="") as f:
        return list(csv.DictReader(f))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("run")
    ap.add_argument("--cols", default="rec0_78,rec0_7c,rec0_80,rec0_9c,rec0_a0,rec0_a4,rec0_a8,"
                    "s_btn_lvl,s_btn_press,s_btn_rel,s_trig,s_risk_shot,s_stick_move_x,s_stick_move_y,"
                    "s_polar_power,s_req_power,s_req_dir,s_pos.x,s_pos.z,s_charge_frames,pc_latch")
    ap.add_argument("--window", type=int, default=12, help="swaps to search after the poll")
    a = ap.parse_args()
    inp = load(os.path.join(a.run, "input.csv"))
    swaps = load(os.path.join(a.run, "swaps.csv"))
    watch = load(os.path.join(a.run, "watch.csv"))
    st = [int(r["t_us"]) for r in swaps]
    sn = [int(r["swap"]) for r in swaps]
    polls = [r for r in inp if r["kind"] == "poll"]
    pt = [int(r["t_us"]) for r in polls]
    wrow = {int(r["swap"]): r for r in watch}
    cols = [c for c in a.cols.split(",") if watch and c in watch[0]]

    # Poll cadence and phase inside the frame.
    per_swap = {}
    for r in polls:
        per_swap.setdefault(int(r["swap"]), []).append(int(r["t_us"]))
    phases, counts, ftimes = [], [], []
    for k, ts in per_swap.items():
        i = bisect.bisect_left(sn, k)
        if i >= len(sn) - 1 or sn[i] != k or sn[i + 1] != k + 1:
            continue
        t0, t1 = st[i], st[i + 1]
        if t1 <= t0:
            continue
        counts.append(len(ts))
        ftimes.append(t1 - t0)
        phases += [(t - t0) / (t1 - t0) for t in ts]
    print(f"polls: {len(polls)} over {len(per_swap)} frames; per frame median {statistics.median(counts) if counts else 0}, "
          f"max {max(counts) if counts else 0}")
    if phases:
        q = statistics.quantiles(phases, n=10)
        print(f"poll phase in frame (0 = just after VdSwap, 1 = next VdSwap): p10 {q[0]:.2f} median {statistics.median(phases):.2f} p90 {q[-1]:.2f}")
        print(f"frame time here: median {statistics.median(ftimes)/1000:.1f} ms")
    threads = sorted({r["thread"] for r in polls})
    print(f"poll threads: {threads}; key threads: {sorted({r['thread'] for r in inp if r['kind'] != 'poll'})}")

    print("\nevent | UI delivery us | key->first poll us | poll swap | first change (watch swap - poll swap - 1 = game frames)")
    for r in inp:
        if r["kind"] not in ("inject", "key"):
            continue
        t = int(r["t_us"])
        q = r["detail"].split(" q")[-1]
        i = bisect.bisect_right(pt, t)
        if i >= len(polls):
            continue
        p = polls[i]
        ps = int(p["swap"])
        before = wrow.get(ps)  # state at the end of the frame before the reading frame
        changes = []
        if before:
            for c in cols:
                for k in range(ps + 1, ps + 1 + a.window):
                    w = wrow.get(k)
                    if w and w[c] != before[c]:
                        changes.append(f"{c}+{k - ps - 1}")
                        break
        print(f"{r['detail'].split(' q')[0]:12s} | {q:>6s} | {int(p['t_us']) - t:>8d} | {ps:>5d} | {' '.join(changes)}")

    pw = os.path.join(a.run, "pollwatch.csv")
    if os.path.exists(pw):
        prow = load(pw)
        pcols = [c for c in cols if c in prow[0]]
        print("\nper-tick (pollwatch.csv): pad change seen by poll i -> first field change in tick i+k (@k)")
        for i in range(1, len(prow) - 1):
            a0, a1 = prow[i - 1], prow[i]
            if (a0["buttons"], a0["lx"]) == (a1["buttons"], a1["lx"]):
                continue
            if a1.get("match_frame", "") in ("", "0x00000000"):
                continue
            out = []
            for c in pcols:
                for k in range(1, a.window + 1):
                    if i + k < len(prow) and prow[i + k][c] != prow[i + k - 1][c]:
                        out.append(f"{c}@{k - 1}")
                        break
            print(f"swap {a1['swap']:>5s} buttons {a0['buttons']}->{a1['buttons']} lx {a0['lx']}->{a1['lx']} | {' '.join(out)}")


if __name__ == "__main__":
    main()
