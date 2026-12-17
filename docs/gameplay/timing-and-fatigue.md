# Groundstroke timing and vigor (agent GE1)

Closes two items of [OPEN.md](OPEN.md): how the shot timing value `TimingState.TimingValue`
(S+0xD08) is computed (1.8), and how vigor is integrated (5.1, `S+0xF54/0xF64`).
Grades: **C** = read from code (`Swing_DLL.dll`, `tools/fn_asm.py`), **D** = read from
`Settings.bin` (sha256 `55cb175d...a0167`), **I** = inferred.

## Receiver timing at launch

Swing 0x88661B60 resets the timing block through +0xD10, including the
autoswing-good flag. The bounds at +0xCF8 and +0xCFC start at −1000 and
1000. With no prediction the remaining fields stay zero. Otherwise
0x8865EC70 negates player X and Z for court side 0xA2EDA1E7.

The sample search (0x886600E0) uses the sign of last X minus first X
to choose direction. Before the final record it tests the sign bit of
sample X minus player X for descending paths, or the reverse for ascending
paths. A positive-zero difference continues the search. Negative zero
counts as a crossing. If no earlier sample passes, the caller takes the
last one. This can select a different tick from a nearest-distance search.
The game indexes by tick difference, so `ts4_receiver_timing` requires
consecutive samples as produced by `ball_predict`.

The selected tick minus the match clock gives frames left (+0xCF0),
which can be negative. The absolute Z gap goes to +0xCF4 and the XYZ
velocity magnitude times 3.6 goes to +0xD00 in km/h. The receiver's
Idle test reads the new delay during the same call.

Run `python3 tools/check_receiver_idle.py` with the local Swing image
and Xbox compiler. The prediction cases execute the original position,
sample search and timing routines in both receiver paths, supplying the
two earlier setup services. They compare all 49 timing bytes against
the portable model for synthetic consecutive samples. The interpreter
models reciprocal square root using division. This does not verify
hardware rounding for arbitrary flight speeds.

## Receiver position and direction before timing

The receiver setup uses **two different prediction samples**. At
0x8869D8D0 the nearest X sample supplies the tick difference at +0xC70.
Equal distances keep the earliest sample. An empty prediction leaves
the old word intact. The later timing update uses the crossing rule
above. For X positions 0, 2, 4 and a player at 1, the nearest search picks
the first tick and the crossing search picks the second.

The line setup at 0x8869FCF0 and 0x88692670 projects the current and
last prediction points onto the court and normalizes their difference.
An empty prediction uses the two stored fallback points. Coincident
endpoints yield a zero direction. The receiver update then writes:

* +0xC5C and +0xC60 hold distance and squared distance to the extended
  line. +0xC64 and +0xC68 repeat this after shifting player X by the
  tuning value at +0x75C, subtracting for tag 0x317C51B7 and adding otherwise.
* +0xC6C is the lateral offset from a positive-Z probe at the player's
  X, with its sign reversed for the mirrored side. This is the value
  compared with ±200 by the Idle direction gate.
* +0xC74 is the horizontal distance from the current ball to the
  perpendicular intersection on the line. A negative dot product of
  the displacement with the line direction negates this distance.

The geometry cases in `tools/check_receiver_idle.py` supply shot lines
directly, then a separate set runs the original endpoint setup as well.
Both compare the receiver draft to the original caller and check
`mv_receiver_update` against the seven state fields. Geometry uses
2e-6 relative or 2e-5 absolute tolerance for floating-point results.
Ticks and flags must match exactly. Inputs are synthetic.

## 1. TimingValue: frames to the ball (C, D)

`fn_8867DF68` runs every frame from the per-player update (`fn_886BF360 +0xC0`, call at
`0x886BF420`). No analyser graph writes `S+0xD08`.

1. `TimingBaseFrame (S+0xD04) = 600`. If the ball prediction buffer (`(ctx+0xB4)->+0x88 +0x5A0`)
   is empty, `TimingValue = -1` and stop.
2. Reference point: the player's look-ahead position (`fn_8867A908`), moved 50 cm toward the
   ball (`SwingTimingSelectionList/<Baseline|Volley>/6d669a99` = 50).
3. Walk the predicted ball samples (0x30 bytes each) from the first; take the first whose `|x|`
   is beyond the reference `|x|` (I: the ball reaching the player's contact depth). Then
   `f = sample.tick - clock` (frames from now), stored in `TimingBaseFrame`. With no such
   sample the last one is used.
4. `TimingValue = lerp(curve_worst(f), curve_best(f), TimingAbility S+0xD0C)`, with the curve pair
   `SwingTimingSelectionList/Baseline/5ae85f27/{848c2a13, BestAbility}` (`PT+0x5D4`, file 0x778 /
   0x784) when `Context.IsVolley` is 0, else `.../Volley/...` (`PT+0x5F0`). `TimingAbility` is
   the output of the timing graphs (BaselineTimingAbility, VolleyTimingAbility).
   The curve evaluator is `fn_881899D8` (C): the last range with `InStart <= f` (else the first),
   ramped and clamped, the same semantics as the analyser curves (`graphs-decoded.md` s2).
5. The value is also copied to the GameplayInterface per-player block `+0x130` (HUD).

The request state machine freezes it: each of the three commit sites of `fn_886B3CF8`
(`0x886B3F28`, `0x886B45A0`, `0x886B4654`) stores `ManualShotTiming (S+0x544) = TimingValue`.

**Shipped curves** (D; worst and best are identical, so the TimingAbility graphs have no effect
in the retail game):

| frames to the ball at commit | <= 10 | 12 | 15 | 20 | 25 | 30 | >= 40 |
|---|---|---|---|---|---|---|---|
| baseline TimingValue | +1 | +0.5 | +0.25 | **0** | -0.25 | -0.5 | -1 |
| volley TimingValue | +1 | +0.6 | +0.3 | **0** | -0.3 | -0.6 | -1 |

Positive is **late**, negative **early**. Perfect timing is a commit **20 frames (1/3 s) before
the ball arrives**. Under normal conditions the fault graphs forgive `|t| < 0.3` (`graphs-decoded.md` s11), which is
about 14.4 to 26 frames for a groundstroke: a 12-frame (0.2 s) window. A volley's window is
15 to 25 frames.

What a player feels (C for the mechanism):
* The swing commits on the **release** of the shot button, or automatically **12 frames
  before contact** if the button is still held (`controls-and-shot-selection.md` s4). A held
  button therefore commits at about 12 frames, which reads as **late (t = +0.5)**.
* The power tier needs a long hold (Powerful from 53 frames). Combined with this, a powerful
  shot needs the button **pressed at least about 73 frames (1.2 s) before the ball arrives**,
  and released 20 frames before.
* The early/late asymmetry of groundstrokes is not in this curve, which is symmetric in frames.
  It is in the fault graphs (late errors cost about twice as much) and in the serve table
  (`controls-and-shot-selection.md` s9.3).

Tuning: edit the `Range[k]/InStart/InStop/OutStart/OutStop` rows of
`/SwingTimingSelectionList/<Baseline|Volley>/5ae85f27/<848c2a13|BestAbility>` in
`data/gameplay/tunables/Settings/02_PlayerSettings.yaml` (file 0x2B420..), then
`tools/ts4data/patch_tunables.py`. Making `BestAbility` differ from `848c2a13` turns the timing
ability graphs on.

## 2. Vigor (C; graph numbers from `graphs-decoded.md` s6.2)

PlayerState `Fatigue` block (`S+0xF20`, names from `Layoutall.bin`): `Input.SumAcceleration`
0xF20, `Input.SumPowerfulFactor` 0xF24, `Input.#080853e1` 0xF28 (animation costs),
`Input.#908acc60` 0xF2C (fatigue carried from earlier points), `Input.Random` 0xF30;
`Output.#3122036a` 0xF44 (this point's cost, FatigueIngame), `Output.#2c8fcdcc` 0xF48 (match
total), `Output.#09ff7c93` 0xF50 (recovery per rest unit), **`CurrentVigor` 0xF54**,
`CurrentRecovery` 0xF58, `#a50ecfff` 0xF5C, `#b2f052bb` 0xF60 (capacity), **`VigorMax` 0xF64**,
`Tired` 0xF68.

**Match start** (`fn_886902E8`): sums and outputs 0, `CurrentVigor = CurrentRecovery =
VigorMax = 1`; then the constant graphs run (FatigueConst, `80ce1a10`).

**During a point**, every frame of an active rally (`fn_88690540`, only when the controller mode
is 2 and the rally clock runs):
1. Movement load: `a = |second difference of the look-ahead positions at 10 and 20 frames| x
   0.1 x 0.001` (`g_ts4_script_constants+0x2AC`, `+0x80`; I for the geometric meaning). If
   `a > 0.02` (`+0x408`), `SumAcceleration += a`.
2. Animation load (`fn_8866ECA8`): for each animation qualifier of the frame that matches an
   entry of the `PT+0x618` table `/Fatigue/AnimationFeedback/Qualifier[]` (entries `{Name +0,
   Value +4, RecoveryValue +8, InsideOut +0xC, #be15a7a9 +0x10}`), `#080853e1 += RecoveryValue`
   (+ `InsideOut` when `IsInsideOut`). Shipped (D, file 0x2BC30): `Effort` = Low 4, Medium 10,
   High 15 (InsideOut +1 each), `Recover` -0.1 (InsideOut 0).
3. FatigueIngame (graph 10) turns the sums into this point's cost `#3122036a`.
4. **`CurrentVigor = max(0, 1 - (carried + cost) / (2 x capacity))`**.

**At the end of a point** (`fn_8866EE48`, from `fn_8869F760` and `fn_886A5D38`):
1. `total += cost`, then `total = max(total - bonus, 0)` where the bonus is `F78` = 10 on a set over or
   `F74` = 5 on a game over (offsets in the fatigue block; base `+0x34` / `+0x30` of the Output block).
   *Settled (runtime-answers-d R11, C):* `fn_88669878` publishes the match-info bytes `+0xD4` = game
   over, `+0xD5` = set over, `+0xD6` = match over, `+0xDC` = ends changed (not in a tie-break); the
   caller `fn_886A5D38` also sets `#cfd8dd5d` (F40) = F7C (5) on a game or set over, else runs graph 11.
2. `CurrentRecovery = max(1 - total / (2 x #a50ecfff), 0)` (when `#a50ecfff` is not 0).
3. **`vigor = min(#09ff7c93 x rest + CurrentVigor, VigorMax)`** (`fmadds`; the term is `#09ff7c93`
   S+0xF50, **not** CurrentRecovery F58), with `rest` = `/Fatigue/a15d9c95` = 3 when the set-over flag
   `+0xD5` is set, `/Fatigue/3cd7e708` = 2 when the ends-changed flag `+0xDC` is set, else
   `/Fatigue/2aa60eef` = 1 (`PT+0x624/0x628/0x62C`, file 0x7C8..0x7D0; 0 means 1). So rest 1 = an
   ordinary point, **2 = a change of ends** (not a game end), 3 = a set end (runtime-answers-d R11, C).
   **In retail the rest multiplier is inert:** FatigueConst (graph 13) sets `#09ff7c93` = 1.0 at match
   start, so `1.0 x rest >= 1 >= VigorMax` and every recovered point end restores vigor to VigorMax
   whatever `rest` is (C while F50 stays 1.0; I: no other writer of F50 was found). Game and set ends act
   through the total bonus (step 1) and `#cfd8dd5d` instead.
4. `carried = (1 - vigor) x 2 x capacity`; `SumAcceleration = SumPowerfulFactor = 0`.

So **VigorMax is the ceiling of between-point recovery**, not of in-point vigor. Graph `80ce1a10`
sets it to `lerp(lerp(0.5, 0.65, Stamina), 1, ramp(#cfd8dd5d 1..5))`: a low-stamina player can
recover only to about 0.5-0.65 until the ramp input grows. CurrentVigor feeds the fault graphs
(`ramp(vigor 0..0.2..0.4: -0.3 -> -0.1 -> 0)` in the control sum), RushSpeedCoef and
SwingSpeedCoef (movement and swing animation speed), Vivacity (transition speed), IsTired, the
wood graph 280 and the serve window. In code it also gates the sprint: RB sets the sprint flag only while `CurrentVigor >= 0.1`
(`fn_8865E430`, `g_ts4_script_constants+0x2AC`; OPEN 3.1).

Tuning: capacity and per-point recovery are the FatigueConst / `80ce1a10` graph keys
(`ts4_analyser_patch.py`); the rest multipliers and the animation cost table are in
`02_PlayerSettings.yaml` (`/Fatigue/...`). The rest multipliers only matter once FatigueConst's
`#09ff7c93` is lowered below 1.

## 2b. G8: the charge and the cost of a powerful swing

Agent G8; full account in controls-and-shot-selection s18.6, numbers in `data/gameplay/charge_table.yaml`
(`python3 tools/ts4data/charge_table.py --out data/gameplay/charge_table.yaml`). C = code, D = data.

* **Counter** (C): S+0xDFC +1 per frame from the press (states AFAF / F6EB / 658B, latched or AI) until
  the commit: the release, or the 12-frame auto-commit (PT+0x740) which uses the TimingValue of that
  frame. A re-press while committed (`fn_88698538`) zeroes it.
* **Power** (C+D): min(frames / 60, 1.25) / 1.25; tiers start at 12 (Medium) and 53 (Powerful) frames,
  full at 75. Holding longer changes nothing. A press must come at least 24 / 65 frames before contact
  to reach Medium / Powerful before the auto-commit freezes it.
* **Timing cost** (D): a late Powerful flat is the risky case: at ManualShotTiming +0.5 a full charge
  gives P(error) 0.222 (median) and aim efficiency 0.45, against 0 and 0.6 at charge 0.8; Medium and
  Finesse stay at P(error) 0.
* **Stamina cost** (C+D): `fn_8865FA70` adds the shot's PowerfulFactor to SumPowerfulFactor S+0xF24 for
  Flat/Slice/TopSpin Powerful rows, serve Powerful rows and Advanced serves (not Lob Powerful).
  FatigueIngame (graph 10) adds 25 x that sum to the rally cost (a 0.8-PF shot = 20), the same at every
  Stamina; graph 12 capacity runs from lerp(40, 80, Stamina) at CurrentRecovery 0 to lerp(100, 200,
  Stamina) at 1. Since vigor = 1 - cost / (2 x capacity), one powerful shot costs about 20 / 160 =
  0.125 vigor at Stamina 0 and recovery 0, and 20 / 400 = 0.05 at Stamina 1 and recovery 1 (capacity
  S+0xF60 is the s2 denominator; graph 12's second output is VigorMax S+0xF64).

## 3. Reference model

`ref/gameplay/timing.c` (`ts4_range_curve`, `ts4_timing_value`, shipped curves) and
`ref/gameplay/fatigue.c` (`ts4_fatigue_init`, `_add_acceleration`, `_update_vigor`,
`_point_end`), tested by `ref/gameplay/test_timing_fatigue.c` (run by
`tests/test_gameplay_ref.py`). The graph outputs (FatigueIngame cost, FatigueConst capacity and
rates, TimingAbility) are inputs of the model.

## 4. Reproduction

```sh
python3 tools/fn_asm.py fn_8867DF68 fn_88661B60 fn_886B3CF8 fn_88690540 fn_886902E8 fn_8866ECA8 fn_8866EE48
python3 tools/ts4data/ps_layout.py --range 0xCE0 0xD20      # TimingState
python3 tools/ts4data/ps_layout.py --range 0xF20 0xF80      # Fatigue
grep -n 'SwingTimingSelectionList\|/Fatigue/' data/gameplay/tunables/Settings/02_PlayerSettings.yaml
```
