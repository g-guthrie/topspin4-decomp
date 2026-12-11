# Runtime checks answered statically (R5, R6, R7, R9, R10, R15)

Agent RQ-C, 2026-12-11. These answers come from reading code and game data; nothing was run on hardware. The questions are the ones in OPEN.md section 11, which this file leaves unchanged.

Tags: **C** means read directly from code or data. **I** means inferred.

## Provenance

| input | path | sha256 | size |
|---|---|---|---|
| Core.arc | orig/54540859/disc/Core.arc | 7df7bfd575150e9ff3b3a171bada368e8bb4d6676ef82505f46961da0aefbf50 | |
| State.bin | work/disc/core_all/623d0979.bin | ff871577ad82545a26bca27d220e758734093d52b0f3b2f697337408aa1c4aeb | 273,746 |
| Settings.bin | work/disc/core_all/334e7e0d.bin | 55cb175dbaf64e30d75f6fe72ae71305a39a39cffca7a2fa3b2e5471431a0167 | 286,492 |
| Expressions.bin | work/disc/core_all/fa94f637.bin | fd3bc49b44ca4b77deebc58acaefe67763a273538f4901266f949e9ec9dedee9 | |

Tools: Python 3.13.18 and capstone 5.0.7.

- Disassembly: `TS4_MATCHING_DIR=work/matching-latest python3 tools/fn_asm.py fn_XXXXXXXX`
- Constants: `python3 tools/sym_info.py data <addr> <len>`
- Split objects: read with `tools/xcoff.read_coff`. binutils objdump cannot read these COFF files.
- The scratch scripts named below (r15_sim.py, r10_model.py, scan_disp.py) are kept outside the repo.

Constants used throughout:
- Script constant pool 0x880D0F70: +0x00 = 1.0, +0x20 = 100.0, +0x1E0 = 5.0
- 0x8814B440 = 0.0
- lbl_8814B910 = 0.5

---

## R5: live ball image +0x4C0..+0x4E1, and the net height at ball+0x124 (OPEN 2.3)

**Question.** What values does the live ball hold at +0x4C0..+0x4E1, and what is the net height that the ball reads at +0x124?

**Answer.**

1. **(C) The ball block comes from the MainBallState image in State.bin.** The first copy starts at file offset 0x424 (= ball+0). An identical second copy starts at 0x964; that is the one `templates.py` reads. Both copies hold:

   | ball offset | field | value |
   |---|---|---|
   | +0x4C0..+0x4CC | Wood deviation | (−800, −400, −400, 400) |
   | +0x4D0 | Radius (cm) | 4.0 |
   | +0x4D4 | "Mass" (the a4 drag term) | 0.06 |
   | +0x4D8 | Gravity | 9.81 |
   | +0x4DC | BounceCount | 5 |
   | +0x4E0 | 6f926e0e | 1 |
   | +0x4E1 | 8a4bccf7 (no_sidespin) | 1 |

   These agree with `data/gameplay/tunables/State/02_MainBallState.yaml`.

2. **(C) The net height is not a constant.** ball+0x120..+0x12C is "CurrentTrajectory/Let[0..3]" and is 0 in the image. For each shot, the planner fn_886AE528 calls `fn_889C1340(out, ball, cfg+0x124)` and stores the result vec to ball+0x120 (r16 = 0x120) at 0x886AEDFC and 0x886AEE9C:

   vec = (x_cross, NetCurve(z_cross), z_cross, 0)

   ball+0x124 is vec.y, the net height in cm at the point where the planned ball track crosses the net.

3. **(C) cfg+0x124 is ShotResolutionSettings/NetLetSettings/NetCurve.** Settings.bin file 0x148 points to rel 0x289FC, which holds file 0x28B44 with 12 keys. The curve is linear between keys and clamped beyond ±600:

   | z (cm) | ±600 | ±500 | ±400 | ±300 | ±200 | ±100 | 0 |
   |---|---|---|---|---|---|---|---|
   | height (cm) | 97 | 95 | 93.6 | 91 | 89.2 | 87.8 | 86.5 |

   The centre is 86.5 cm, not the 91.4 cm that `ball_model.simulate(net_cm=91.4)` and parts of ball-physics.md use. At the singles sidelines (|z| ≈ 411) the height is about 93.9 cm.

4. **(C) How the value moves at launch.**
   - S+0x754 = vec.y.
   - The command takes r19+0x20 = mirror(ball+0x120) at 0x886AF4A8..0x886AF4D0.
   - fn_886B5128 copies C+0x20 to ball+0x120 at launch (li r18 = 0x20, li r19 = 0x120).

   So the live ball net-checks against the height at the crossing point the shot planned for.

5. **(I) Ordering.** The planner's solver probe fn_889C2678 at 0x886AEE4C runs before the new +0x124 is stored. The solver reads +0x124 at 0x888ABA40, 0x888AC8B4, 0x888ACBE8 and 0x888ACF28, so the probe's clearance check probably uses the previous trajectory's Let height. The scratch ball is saved and restored around this by the 0x1A0 block (fn_882724A8 plus memcpy), so the effect is limited to that planning pass.

**Evidence.**
- `fn_asm.py fn_886AE528` (0x886AEDFC, 0x886AEE9C, 0x886AF4A8)
- `fn_asm.py fn_886B5128`
- `fn_asm.py fn_889C1340`
- `scan_disp.py <repo> 0x124`: 209 hits, of which the solver reads are listed above
- byte reads of State.bin at 0x424 + 0x4C0 and of Settings.bin at 0x148 / 0x28B44

**Confidence.** High for the values and the NetCurve source. Medium for the ordering point in item 5.

---

## R6: bounce rotation in fn_889C1C80 (OPEN 2.4)

**Question.** Write out the full bounce formula and check it against the reference model.

**Answer (C).** For an incoming velocity v at a bounce (up = (0,1,0)):

1. v.y = −v.y
2. axis = v × up when |v̂·up| < 0.99999; otherwise axis = (0,0,1)
3. θ = atan2(v.y, v.x); if θ > π/2, θ = π − θ (this is elevation in the x–y plane; z is ignored)
4. Curve lookups:
   - loss = c40(spin_a)
   - decay = c4C(spin_a)
   - yaw = c64(spin_b)
   - out = c58(θ)
5. weight = |5 · spin_a|. It is not clamped.
6. tilt = fmadds(wrap_π(out − θ), weight, θ) − θ = wrap_π(out − θ) · |5·spin_a|
7. v ← v · (1 − loss)
8. Rotate v by tilt about the axis (right-handed).
9. Rotate v by yaw about up.
10. Spin update:
    - spin_a ← spin_a · (1 − decay)
    - spin_b ← spin_b · (1 − decay)
    - if no_sidespin (ball+0x4E1 = 1, as in the image), spin_b = spin_c = 0; otherwise spin_c ← spin_c · (1 − decay)
11. arc2 = (pos, v), then fn_889C0DC0(ball, 0) refreshes the drift.

**Example: template row 0 (TopSpinFinesse, from data/gameplay/ball_templates.yaml).**
- loss: −0.2 → 0.05 over spin_a ∈ [−0.4, 0]
- decay: 0.7 → 0.9 over spin_a ∈ [−0.4, 0]
- c58: out = 0.9667·θ over θ ∈ [0, 1.5]. This slope is not 1, so tilt = −0.0333·θ·|5·spin_a|. The bounce comes out slightly flatter, and more so with more spin.
- yaw: 0

**Cross-check (C).** The formula matches both references step for step:
- `ref/gameplay/ball.c:685 ball_bounce_response`. It also applies extra port scale hooks, which are 1 in the original.
- `tools/ts4data/ball_model.py:206 bounce()`. It computes the axis after the loss scaling, which is the same direction, and wraps tilt into [−π, π).

The references implement the same order (loss, then tilt, then yaw), the same |5·spin_a| gain and the same spin handling. The only difference is cosmetic.

**Evidence.**
- `fn_asm.py fn_889C1C80`
- `sed -n 685,715p ref/gameplay/ball.c`
- `sed -n 206,245p tools/ts4data/ball_model.py`

**Confidence.** High.

---

## R7: polarity of the net hit-test in fn_889C1F70 (OPEN 2.7)

**Question.** Does the test detect a hit or a clearance?

**Answer (C).** The net branch is at 0x889C2250..0x889C22E8, with r29 = pos (+0x40) and r19 = prev (+0x60).

1. Skip the branch when prev.x · pos.x ≥ 0 (the ball has not crossed the net plane), or when the check flag +0x31 == 0.
2. Compute the crossing point c = prev + (pos − prev) · |prev.x| / (|prev.x| + |pos.x|).
3. The ball **clears** only if (P0.x · P1.x > 0) **and** pos.y · 100 > ball+0x124.
   - P0 is ball+0x100 and P1 is ball+0x110; the 100 is pool+0x20.
   - pos.y is the **end-of-tick** height, not c.y.
4. Otherwise it is a **hit**: arc2 = c, touched_net = 1, then the solid handler (+0x32) or the cord handler (+0x33) runs.

So:

hit = (P0.x · P1.x ≤ 0) || (pos.y · 100 ≤ net_cm)

This matches ball-physics.md section 5.6. A shot planned to land on its own side always hits the net if it crosses.

**Net flags from fn_889C0C70 (C).**

| condition / mode | (check, solid, cord) at +0x31/+0x32/+0x33 |
|---|---|
| bounce_count != 0 | (1,1,0) |
| 0x9CAFB633 (Wood), 0xCAA7531F | (1,1,0) |
| Let hashes 0x8F903DFB / 0x02315629 | (1,0,1) |
| 0x5D25ED1D, 0x9EA301C2 | (0,0,0) |
| 0x81A72B79, 0xCA68AAEC | (1,1,0) if P0.x · P1.x > 0, else (0,0,0) |

**Evidence.** `fn_asm.py fn_889C1F70` and `fn_asm.py fn_889C0C70`.

**Confidence.** High.

---

## R9: the let input at 0x886AEEFC (OPEN 1.12)

**Question.** `#fea37f2e` = ball.y − LetHeight. Which point does fn_889C1340 evaluate, and why does the step come first?

**Answer.**

**(C) What fn_889C1340(out, ball, curve) evaluates.**
- Line 1 is the net line: point 0, direction +z.
- Line 2 is the ball's planned from (+0x340) → to (+0x350), with y zeroed and the direction normalised.
- fn_881896F8 intersects the two lines in x–z.
- The result is out = (x, NetCurve(z), z, 0).

So LetHeight is the NetCurve height at the point where the **planned ground track** crosses the net. It is not taken from the flown ball.

**(C) Normal path at 0x886AEE10 (taken when r21 == 0).**
1. planned = 1; mode = 0xCA68AAEC, or 0x9CAFB633 when r22 != 0.
2. Probe fn_889C2678.
3. If r20 == 0 and r22 == 0:
   - The Let vec goes to ball+0x120 and S+0x754 = vec.y.
   - pos = P0 (+0x100); +0x43C = 1; +0x530 = 1; prev = pos; +0x20 = 0.
   - **fn_886AB250** steps the ball with fn_889C2818 until pos.x · P0.x ≤ 0 **and** |pos.x| ≥ 5 cm (pool+0x1E0), up to 600 ticks.
   - **fn_889C1F70** then advances one more step.
   - ball+0x48C (`ae9668bd`) = pos.y and ball+0x490 (`fea37f2e`) = pos.y − vec.y.
   - ts4_write_mirrored_vec follows.

The other branch (r21 set, 0x886AED88..0x886AEE0C) only sets the Let vec and S+0x754.

**(C) Why the step comes first.** The let decision needs the ball's height on the far side of the net, so the planner simulates the planned trajectory forward. The input is the ball height at the first tick at least 5 cm past the net plane, plus one more tick, minus the net height at the planned crossing z. The State dump names these LetCommands/Inputs: Angle, Speed, Random, ae9668bd, fea37f2e (ball+0x480..+0x490).

**(I) Consequences.**
- The height is sampled 1–2 ticks past the plane, not at the plane. A descending ball therefore reads a few cm lower than its true clearance, and a rising ball reads higher.
- The z used for LetHeight is the planned crossing, not where the simulated ball actually crosses. The two differ only if the drift curves the track.

**Evidence.** `fn_asm.py fn_886AE528` (0x886AED88..0x886AEF10), `fn_asm.py fn_886AB250`, `fn_asm.py fn_889C1340`, `fn_asm.py fn_881896F8`.

**Confidence.** High for the sequence. Medium for the size of the sampling offset.

---

## R10: inside-out side tests at fn_886AE528 +0x78..+0x3B4 (OPEN 1.6)

**Question.** What do the two fn_881896F8 side tests compute, and how do they behave on the far court?

**Answer (C). This corrects the GE2 transcription and controls-and-shot-selection.md section 15.4.**

**Gate and result.**
- The block runs only when S+0x5DC != 0 and S+0x7C8 < 0.5.
- It sets S+0x7C8 = (s1 != s2) ? 1.0 : 0.0, and S+0x5DC = (s1 != s2).

**fn_881896F8.** A 2-D (x,z) line intersection. It returns the point, tA and tB, with denom = dx·ez − dz·ex. It returns 1, or for parallel lines it returns whether the points are equal.

**Line A** is the incoming shot P0 → P1 in world space, flattened to x–z.

**Test 1.**
- P = fn_8865EC70, which is S+0x8E0 with x and z negated when the own court tag is 0xA2EDA1E7.
- Intersect line A with the line through P along z, giving z1 = P.z + tB.
- Mirror (P.x, 0, z1) by the own tag (ts4_if_get_8865E730).
- s1 = (mirrored.z < P.z).

**Test 2.**
- At 0x886AE704 the scratch slot 0xB0 is overwritten with **S+0xE30** (r5 = r1+0xB0, r6 = S, r31 = 0xE30).
- fn_886B5128 writes S+0xE30 at launch (0x886B5F38) for every player on the team that did not hit. The value is that receiver's own position at the moment the incoming shot was launched, mirrored by its tag.
- s2 is the same test run at E30.x.

So the second test is **not** the degenerate repeat through B0 that GE2 and controls section 15.4 describe.

InsideOut = 1 when the ball track's side relative to the player has changed between the incoming launch and now. In other words, the player has run around the ball, which is the forehand inside-out setup.

**Far court (C plus I).** The track is in world space, but it is evaluated at the mirrored x (−X), not at the player's world x. The result is therefore exact only for tracks parallel to the x axis (down the line). `r10_model.py` gives:

| case | near court IO | far court IO (as coded) |
|---|---|---|
| cross-court, run-around | 1 | **0** |
| cross-court, no run-around | 0 | 0 |
| down the line, run-around | 1 | 1 |
| down the line, no run-around | 0 | 0 |

**(I)** The player on the far side therefore misses most cross-court inside-out detections. This looks like an original bug, but it should be confirmed at runtime before anyone relies on it.

`ref/gameplay/movement.c mv_inside_out` follows the old B0 reading and needs updating.

**Evidence.**
- `fn_asm.py fn_886AE528` (+0x78..+0x3B4, store at 0x886AE704)
- `fn_asm.py fn_881896F8`
- `fn_asm.py fn_886B5128` (0x886B5F38)
- `python3 r10_model.py`

**Confidence.** High for the code reading. Medium for the far-court asymmetry being visible in play.

---

## R15: distributions of PowerfulFactor S+0x778, w = clamp01(1−PF), and spin blend S+0x774 (OPEN 2.6)

**Question.** What values do PF, w and the spin blend take in normal play?

**Answer.**

**(C) Graph 198 (2c3e6b9c) is a no-op clamp.**
- curve1 has the single key [0, 500, 0, 0], so its term is always 0.
- curve2 is [0, 1, 0, 1].
- Graph 198 is therefore clamp01(PF), so it does not matter whether it runs before or after the PF read.

**(C) Where the values are read.** In the class Element list run at 0x886AEA94:
- PF is read at 0x886AEAB4 and stored to r19+0x30.
- The blend is read at 0x886AEAC8 and stored to r19+0x34.

**(C) The blend.**
- For non-TopSpin classes, blend = PF (graph 242).
- For TopSpin classes, graph 241 lifts it slightly (PF 0.82 gives 0.856).

**Simulation (I for the input distributions).** `r15_sim.py` was run with `python3 r15_sim.py <repo> 4000`, seed 1234. It uses the `tools/design/retune_baseline.py` evaluator (Ctx, CLASSES, GROUND, SERVES, LEVELS). Inputs:
- random stroke and hand
- equal mix of tiers; frames uniform within each tier
- charge model: power = min(f/60, 1.25)/1.25, with Finesse < 0.15 ≤ Medium < 0.7 ≤ Power
- timing ~ N(0, 0.3), clamped to ±1 and rounded to 0.05
- random player level

All ground strokes (4000 samples). No PF value fell outside [0, 1].

| quantity | p5 | p25 | p50 | p75 | p95 |
|---|---|---|---|---|---|
| PF | 0.594 | 0.706 | 0.789 | 0.883 | 1.000 |
| w = 1−PF | 0.000 | 0.117 | 0.211 | 0.295 | 0.406 |
| blend | 0.595 | 0.712 | 0.815 | 0.903 | 1.000 |

Median PF by class:

| class | Finesse | Medium | Power |
|---|---|---|---|
| Flat | 0.642 | 0.712 | 0.759 |
| Slice | 0.670 | 0.883 | 0.803 |
| TopSpin | 0.800 | 0.883 | 0.841 |

**Sensitivities (C from graphs, evaluated in the simulation).**
- **Charge.** It has no effect inside the Finesse and Medium tiers. In the Power tier, PF rises from 0.744 at 53 frames to 0.791 at 75+ frames (Flat, median rating, t = 0).
- **Timing.** Mistiming lowers PF: FlatFinesse goes from 0.758 to 0.536 at t = +0.5. TopSpinMedium and SliceMedium stay at 0.883 regardless of timing.
- **Other strokes.**
  - Lob: 0.19–0.41, lowest at t = 0.
  - Volleys: 0.85–0.88 at t = 0.
  - Returns: 0.765–0.841 at t = 0, and 0.53–0.70 when late.
- **Serves.**
  - Finesse: 0.010
  - Medium: 0.123
  - Powerful: 0.561 at t = 0, and 0.42 off-timing
  - Advanced: 0.646 at t = 0, and about 0.32 off-timing

**Summary.** w is about 0.2 for typical ground strokes, so PF is mostly between 0.6 and 1. It is near 0.99 for Finesse serves and about 0.6–0.8 for lobs.

**Confidence.** High for the graph reading and the evaluator. Medium for the percentiles, because they depend on the assumed input mix.

---

## Corrections to existing docs

These are not applied here; they are listed for whoever owns the files.

1. **Net height.** It is NetCurve(z_cross), 86.5–97 cm, not a constant 91.4. This affects ball-physics.md and the `ball_model.simulate(net_cm=91.4)` default.
2. **Inside-out second test.** It uses S+0xE30 (the receiver's position at the incoming launch), not B0. This affects controls-and-shot-selection.md section 15.4, GE2 and `ref/gameplay/movement.c mv_inside_out`.
3. **Graph 198.** It is clamp01 (a no-op on PF in [0, 1]). This affects graphs-decoded.md.
