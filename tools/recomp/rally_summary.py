#!/usr/bin/env python3
"""Points and shots from a headless match run's watch.csv (RC3; tools/recomp/rexproj/watch_rally.txt).

  python3 tools/recomp/rally_summary.py RUN/watch.csv [--shots shots.csv]

A point starts when the match state word ([inst0+0x30]+0x318) becomes 0x029EAAF4 (the serve phase
seen in runs m5-m7) and is in play while it is 0x02083CFD. A shot is a sign change of the ball's x
velocity (ball+0x4F0) while the ball is live (position not 0,0,0 / 100000); the hitter's court
side is the sign of the ball x at that swap. The player on the negative-x side is taken from the
first serve of each point: the server is p0 when p0_serving (S+0x5D8) was 1. These state words and
the hitter rule are observations from these runs (I), not names read from code.
"""
import argparse
import csv

SERVE, RALLY = 0x029EAAF4, 0x02083CFD


def f(x):
    try:
        return float(x)
    except ValueError:
        return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("watch")
    ap.add_argument("--shots")
    a = ap.parse_args()
    rows = list(csv.DictReader(open(a.watch)))
    points, cur, shots = [], None, []
    last_vx = None
    for r in rows:
        try:
            st = int(r.get("m_state") or "0", 16)
        except ValueError:
            continue
        swap = int(r["swap"])
        if st == SERVE and (cur is None or cur["state"] != SERVE):
            cur = {"start": swap, "server": None, "shots": [], "state": st, "end": None, "end_state": None}
            points.append(cur)
            last_vx = None
        if cur is None:
            continue
        if st == SERVE and r.get("p0_serving") == "1":
            cur["server"] = "p0"
        if st != cur["state"]:
            if cur["state"] == RALLY and st != SERVE:
                cur["end"], cur["end_state"] = swap, "0x%08X" % st
            cur["state"] = st
        bx, vx = f(r.get("ball_pos.x", "")), f(r.get("ball_vel.x", ""))
        if bx is None or vx is None or bx in (0.0, 100000.0) or st not in (SERVE, RALLY):
            continue
        if last_vx is None or (vx != 0 and last_vx != 0 and (vx > 0) != (last_vx > 0)):
            side = "neg" if bx < 0 else "pos"
            shot = {"swap": swap, "side": side, "ball_x": bx, "ball_y": f(r["ball_pos.y"]),
                    "speed": f(r.get("ball_speed", "")), "p0_power": r.get("p0_power"),
                    "p0_timing": r.get("p0_timing"), "p1_power": r.get("p1_power"),
                    "p1_timing": r.get("p1_timing")}
            cur["shots"].append(shot)
        if vx != 0:
            last_vx = vx
    for p in points:
        if p["shots"]:
            first = p["shots"][0]["side"]
            p0_side = first if p["server"] == "p0" else ("pos" if first == "neg" else "neg")
            for s in p["shots"]:
                s["hitter"] = "p0" if s["side"] == p0_side else "p1"
    print("point,start_swap,end_swap,end_state,server,shots,p0_shots,p1_shots,hitters")
    for i, p in enumerate(points):
        hs = [s.get("hitter", "?") for s in p["shots"]]
        print("%d,%d,%s,%s,%s,%d,%d,%d,%s" % (i + 1, p["start"], p["end"] or "", p["end_state"] or "",
              p["server"] or "p1", len(hs), hs.count("p0"), hs.count("p1"), "-".join(hs)))
    if a.shots:
        with open(a.shots, "w", newline="") as fh:
            w = csv.writer(fh)
            w.writerow(["point", "swap", "hitter", "ball_x", "ball_y", "ball_speed", "p0_power", "p0_timing",
                        "p1_power", "p1_timing"])
            for i, p in enumerate(points):
                for s in p["shots"]:
                    w.writerow([i + 1, s["swap"], s.get("hitter", "?"), s["ball_x"], s["ball_y"], s["speed"],
                                s["p0_power"], s["p0_timing"], s["p1_power"], s["p1_timing"]])


if __name__ == "__main__":
    main()
