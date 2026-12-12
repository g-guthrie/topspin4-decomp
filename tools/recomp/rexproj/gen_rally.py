#!/usr/bin/env python3
"""Append serve-and-rally lines for the human player (pad 0) to an input script (RC3).

  python3 tools/recomp/rexproj/gen_rally.py nav_match.txt OUT.txt [--cycles 80]

One cycle per shot of ours. The script cannot branch, so a timeout stands in for "we serve":
  wait f32 <p1 power> > 0 max=W   the CPU player (players[1]) swings: power S+0xE00 is set at its
                                  shot and cleared about 12 swaps later (run m5). Times out when the
                                  human has to serve, since the CPU then never swings.
  +D A                            start holding the shot button (A = Flat) D swaps after their hit
                                  (run m6: their hit to our contact took about 90 swaps)
  +H -                            release. On a serve, holding then releasing = toss, then hit at
                                  release. In a rally the game fires the shot by itself 12 frames
                                  before contact when the button is still held
                                  (controls-and-shot-selection.md s3), so H can be generous.
  wait f32 <p1 power> == 0 max=200
"""
import argparse

P1_POWER = "[[[[[[0x88D45B00]+0x78]]+0x04]+0x04]+0x74]+0xE00"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("base")
    ap.add_argument("out")
    ap.add_argument("--cycles", type=int, default=80)
    ap.add_argument("--wait", type=int, default=300, help="swaps before assuming we serve")
    ap.add_argument("--delay", type=int, default=35)
    ap.add_argument("--hold", type=int, default=70)
    ap.add_argument("--button", default="A")
    a = ap.parse_args()
    lines = [open(a.base).read().rstrip("\n"), "# --- serve and rally (gen_rally.py) ---"]
    for _ in range(a.cycles):
        lines += [f"wait f32 {P1_POWER} > 0 max={a.wait}",
                  f"+{a.delay} {a.button}",
                  f"+{a.hold} -",
                  f"wait f32 {P1_POWER} == 0 max=200"]
    open(a.out, "w").write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
