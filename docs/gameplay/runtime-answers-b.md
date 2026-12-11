# Runtime checks R13, R17, R20, R21, R22, R24: static answers (agent RQ-B)

These answers come from the code and the shipped data, without running the game. They answer the
runtime checks of `OPEN.md` s11 (R13, R17, R20, R21, R22, R24) and the open items 3.14, 3.15 and
3.16 as far as static reading allows. A runtime log can still confirm them.

Confidence tags: **C** = read from code or data, **I** = inferred.

## Inputs and tools

| item | value |
|---|---|
| Code | `orig/54540859/Swing_DLL.dll`, 13848064 bytes, sha256 `a7f28b29ef72fcc88c9b7c8208d27367b2e1bcfdafbeaddc49b9e8d32f952ba9` |
| Data | `data/gameplay/animation_rules.yaml`, sha256 `3f6b28f01006a564c1ec0716e2579683593a07cd2b4a524b9c68bdab8101e634`; `data/gameplay/special_swings.yaml`, sha256 `c52ff9c33c35b1a12e2c190e4b80b88405620b90f7e9e1ca1765feb52e4ff5a9` |
| Tools | Python 3.13.18, capstone 5.0.7 (PPC big-endian, skipdata on), symbols from `config/54540859/symbols.txt` |

The scratch scripts are not in the repository. They are small standard-library + capstone helpers:

* `ppcd.py ADDR` disassembles one function. Example: `python3 -I ppcd.py 886BF260`.
* `jt.py ADDR N` dumps a jump table.
* `callers.py ADDR...` lists `bl` callers and pointer references.
* `offscan.py` / `incscan.py OFF` list loads, stores and `+1` increments at one field offset over 0x88600000-0x88700000.
* `exits.py animation_rules.yaml LO HI` gives, for each sub-group, which TransitionEvent its matrix exits leave from.

To reproduce, use any PPC disassembler on the addresses given.

---

## R20 (OPEN 3.14): the request flags ctrl+0x38, ctrl+0x59D, ctrl+0x59E and the walk skip

**Question.** Which in-rally situations set ctrl+0x38, ctrl+0x59D and ctrl+0x59E? When does
`fn_886B0250` skip the clip walk?

**Plain answer.**

* **ctrl+0x38 is a frame counter, not a flag.** It counts frames spent in the swing request's current
  state. It is 0 on the frame a state is entered and goes up by one on each later frame.
  * The "ctrl+0x38 > 0" test in the pre-wait state means only "not on the first frame".
  * That test applies to **both** a real button press and the synthesized no-press swing.
  * So a request always waits at least one frame after the stroke is reset.
* **ctrl+0x59D = "the movement planner went into Rush during this stroke".** It is set when the
  planner enters Rush (state 20) and cleared when each new stroke starts.
* **ctrl+0x59E = "the one re-press has been used".** It is cleared when each new stroke starts.
  * A human can restart a committed swing request once per stroke: press any face button again
    after the planner has switched to Rush.
  * That restarts the request and zeroes the charge.
* **The walk is skipped**, so no swing clip is searched for, in three cases:
  * the point is over;
  * the "end of point" behaviour flag is set;
  * in a match (world mode 2), the incoming shot's grade is `0x280AE84D`. That grade means the
    ball is far out (beyond the OutFar box, more than 150 cm outside the lines) or a Wood shot.
  * In each case the player does not try to play the ball.

**Evidence.**

* **Tick, ctrl+0x38 (C).** The tick `fn_886BF260` runs the request state machine, a record at ctrl+0x2C:
  cell, owner, state at +0x8 (= ctrl+0x34), frames at +0xC (= **ctrl+0x38**).
  * On a transition it calls exit `fn_88678468` and enter `fn_886A84C0` and stores frames = 0
    (`886BF2F4 stw r27(=0),0xC(r31)`). It loops at most 8 times.
  * With no transition it stores the state and does frames += 1 (`886BF308..886BF314`).
  * Stroke start `fn_886BCE88` (vtable slot 12) forces state `0x93E5E96D` and stores 0 at
    `886BD46C stw r31(=0),0x38(r30)`.
  * The pre-wait gate in `fn_886B3CF8` is at `886B4244 lwz r11,0x38(r31); cmplwi; ble -> stay`.
  * Command: `python3 -I ppcd.py 886BF260`, `ppcd.py 886BCE88`, `ppcd.py 886B3CF8`, `incscan.py 38`.
* **ctrl+0x59D (C).** It has one writer of 1: the per-state prepare `fn_88699300`, case 20 (Rush,
  `0x88699B34`).
  * Jump table: `python3 -I jt.py 88699330 23`. Case 20 is `0x88699B34`.
  * That case sets S+0xBD2 = 1, IsVolley S+0x5D9 = 0, ModeBaseLine S+0x574 = 1, S+0xDE8 = 1.0 and the
    ctx+0x38/0x39 bytes.
  * It then finds the PlayerController component, key `0xC4CEEEC0`, in the ctx list +0x94..+0x98,
    and stores `88699D08 stb r29(=1),0x59D(r11)`.
  * The only clear is stroke start, `0x886BD500`.
* **ctrl+0x59E (C).** It is written by the re-press check `fn_88698538` and cleared at stroke start
  `0x886BD508`. The re-press fires when **all** of these hold:
  * the player is human;
  * any face button A/B/X/Y level is held (S+0x470..0x473);
  * the request is committed (ctrl+0x58C);
  * the state is `0xAFAF1093` or `0xF6EB6636`;
  * ctrl+0x59D is set;
  * ctrl+0x59E is clear.
* **ctrl+0x59C, autoswung (C).** It is set by the walk `fn_886AFDF8` when a deferred query result is
  below the limit, and cleared at stroke start `0x886BD55C`.
* **Walk skip, `fn_886B0250` (C).** It returns early in any of these cases:
  * (pctx+0x48)+0x78 → [0] == 2 and the incoming record's grade +0x84 == `0x280AE84D`;
  * match state +0x318 == `0x85E3E155`;
  * S+0xFBC is set.
* **Correction to gp3 (C).** World mode 2 is **match**, not doubles. Doubles is team+0x2C == 2.
* **Correction to controls s18.3 (C).** The ctrl+0x38 gate is not specific to the synthesized swing, and
  its meaning is no longer open.
* **Not settled here.** The prediction snapshot pred+0x5E0 and the readers of PT+0x5CC / PT+0x5D0, which
  OPEN 3.14 also lists.

**Confidence.** C for every writer, reader and condition. I only for the designer wording
"far out" of grade `0x280AE84D`, which comes from the grade table, not from this function.

---

## R21 (OPEN 3.15): what gates a Fatality put-away

**Question.** Which gates in `fn_886AFDF8` must pass for a Fatality clip, in order, with the real
data values? Which situations pass every gate, and which gate blocks?

**Plain answer.** A Fatality needs all of these, in this order:

1. **A held, charged forehand groundstroke.**
   * The press must be at least 12 frames old when the walk runs (power ≥ 0.15). Otherwise the
     shot is FlatFinesse, where the Fatality row can never pass.
   * Flat, TopSpin and Lob qualify. Slice, drop shot, volley and smash do not.
2. **The rally is live.** For a human this means not in a let. The AI must also have waited out its
   reaction time.
3. **Not heading to the net.** Holding RB inside the central corridor (|z| < 300 cm) blocks it. So does
   an AI serve-and-volley flag.
4. **A Fatality clip must fit the ball.**
   * The ball must be on the forehand, close enough horizontally, and reached within 40 frames.
   * Ball height is not a hard gate: it only makes a clip score worse.
5. **New: the player must be standing or taking small steps when the clip starts, not jogging,
   running or rushing.**
   * The animation transition table lets a Fatality clip start only from:
     * standing idle (Idle_Baseline);
     * the forehand small-step set (Steps_FH Front, FrontRight or Stand);
     * backsteps, sidesteps, or forehand backsteps.
   * It never lets one start from Jog, Jog_FH/BH, Rush, the approach-to-stand clips (InPositioning) or
     volley repositioning.
   * Only the small-step, forehand-backstep and some sidestep entries line up within the 40-frame
     window. Idle, Backsteps Back and most Sidesteps enter at the clip's start, 97-158 frames before
     contact (I).
6. **First fit wins.** On the first frame on which any clip in the list fits, that clip starts.
   * Fatality is row 0, so it is always tried first.
   * But if on that frame it does not fit and a later row does (FlatFollowNet, reach, FlatPower...),
     the chance is gone for that shot.

**So the situations that pass every gate (I):**

* A human holds the shot button early on a short, mid-height ball to the forehand.
* The player is already at the ball and moving with small forehand steps or standing still.
  * Typically a player who arrived in good time and is set up.
  * Also a player in the Jog_FH move set who has come to a stop: its "Stand" sector is Steps_FH Stand,
    which is an allowed entry.
* RB is not held in the middle of the court.
* The ball reaches the racket point within 40 frames of the clip start.

**What blocks it most often (I):**

* The player is still jogging or rushing on the frame the first clip fits. The transition table allows
  no Fatality entry from those move sets, so a running-forehand or reach clip wins.
* After that, a tap or late press (power < 0.15).

**Evidence.**

* **Row walk (C).** `fn_886AFDF8` (`python3 -I ppcd.py 886AFDF8`).
  * Reaction gate: human `fn_8866D930` (rally active). AI: frames since the opponent's launch must be
    above AI record +0x1C0 and above 1.
  * The walk takes 0x14-byte rows. The condition `fn_88697E98` is skipped when the row's Condition ==
    None `0xDFA2AFF1`.
  * For each row it writes S+0x360 = Value, S+0x368 = S+0x36C = None.
  * Immediate query `fn_886AC7E0(ctx, 0, 3)`, when any of these holds: a Normal walk, ctrl+0x59C,
    (ctrl+0x58D and the row's EasyAutoSwing byte +0xC), or S+0x7CC > 0.5.
  * Otherwise deferred query `fn_886AC7E0(ctx, 1, window)`, window/limit 5/8, 10/20 inside-out, 15/20
    with S+0xBD2.
  * The loop stops on result 0 (clip started).
* **Fatality row data (C, data).** `special_swings.yaml` `Fatality.rule_rows`: row 0 with EasyAutoSwing in
  all six FlatPower/FlatFinesse lists of the Normal, AutoSwingGood and AutoSwingBad modes.
* **Fatality condition `0xC78C8F06` (C).** Controls s18.7: not (AI and S+0x4E0), not (sticky RB
  PC+0x3D and |z| < PT+0x6F0 = 300), S+0xE00 > 0.15. Class FlatPower needs power ≥ 0.15, which is 12
  charge frames, so the `> 0.15` edge is reached at the same 12 frames (I: the charge is whole frames).
* **Query (C).** `fn_886AC7E0` → `fn_886DAA48` → `fn_886D9958` → `fn_886C9228`.
  * `fn_886AC7E0` loops the SwingPreferenceLevel list PT+0x5B0, writing each level to S+0x380.
  * `fn_886C9228` runs a grid query over clip windows (`fn_886C4190`) and keeps each candidate that
    `fn_886C5A08` (the transition matrix) allows, within horizon f1 = now + 40.
  * Fit gate: |e.x| < tol_x, |e.z| < tol_z from AnimIface +0x3D8/+0x3DC. Height is in the cost only
    (stats-swing-clipfit s4). The per-clip Tolerancy box is not read (OPEN 3.6).
* **Qualifiers (C, data).** All 37 Fatality clips carry PositionOnCourt Baseline, Category Swing,
  SwingType FH, Power VeryGood, Control VeryGood, SwingCategory Fatality, SwingPreferenceLevel 5.
  * There is **no Height qualifier**. "Shoulder" is only in the clip names.
  * This corrects controls s18.7 item 4: a low ball is not excluded outright. It only costs more in
    the fit (I: row 0 is queried on its own, so within that query a high-cost Fatality clip still
    starts if it passes the x/z gate).
* **Entry table (C, data).** The transition matrix in `animation_rules.yaml` stores rows as `from: [[to,
  rule], ...]` (movement-and-animation s2.2). Entries into the Fatality sub-groups:
  * 64 Front, 21 clips: (73,101), (90,0), (93,0), (94,0), (129,13), (130,0), (131..135,13), (142,0), (143,0).
  * 65 FrontRight, 6 clips: (73,101), (93,0), (94,0), (129,13), (130,0), (131,13), (142,0), (143,0).
  * 66 FrontLeft, 10 clips: (73,101), (90,0), (94,0), (129,13), (130,13), (131,0), (132,13), (133,0),
    (134,13), (135,13), (142,0), (143,0).
  * Sub-groups: 73 Idle_Baseline; 90/93/94 Steps_FH Front/FrontRight/Stand; 129 Backsteps Back;
    130-135 Sidesteps; 142/143 Backsteps_FH Left/FrontLeft.
  * No Jog, Jog_FH/BH, Rush, InPositioning or Volley_Repositioning sub-group has an entry. For
    comparison, Swings_FH_Stand_OpenStance accepts Jog and Jog_BH, and Swings_FH_Jog_Medium accepts
    Jog_FH, Rush and InPositioning.
  * Command: `grep -n "^    [0-9]*: .*\[6[456]," data/gameplay/animation_rules.yaml`.
* **Rules (C, data).**
  * Rule 0 = Allow, SourceEventIndex 1 → DestEventIndex 1.
  * Rule 13 = event 1 → 0.
  * Rule 101 = Allow 0 → 0.
* **Fatality TransitionEvents (D).**
  * TE0 (In+Out) at phase 0..0.08.
  * TE1 (In) at 0.14..0.55, 8-11 to 137 frames before contact.
  * TE2 (Out) at about 0.8.
  * Example clip i 768: `tr` rows at 0.0, 0.1446, 0.7975.
  * Entries at dest event 0 put contact 97-158 frames ahead, beyond the 40-frame horizon. So only rule-0
    entries (dest event 1) can be selected (I: it assumes the horizon bounds the time from entry to
    contact, as the doc's "now+40" reading says).
* **Move sets (C, data).** The `Jog_FH` move set's Stand sector is `[Steps_FH, Stand]` (sub 94), so a
  jogging forehand player who stops is in an allowed entry. Command: `awk 'NR>=13599 && NR<13926'
  data/gameplay/animation_rules.yaml | grep -n "id:\|Steps_FH"`.
* **Root motion (D).** Fatality clips travel 58-173 cm forward in their last 40 frames (s8.1). So the
  player must stand about that far behind the contact point when the clip starts (I).

**Confidence.**

* C: the gate order and the condition values, the row position, the qualifier keys and the matrix
  entries.
* I: that the horizon excludes dest-event-0 entries; that the clip's start-phase alignment with the
  source step clip is the binding constraint; how often each gate blocks.
* Not checked: the SourceEventIndex 1 timing of the Steps_FH and Sidesteps clips (when in their step
  cycle a switch is allowed).

---

## R22 (OPEN 3.16): can the put-away follow-through be cut short?

**Question.** `fn_886CD3C8` reads every Fatality clip (3 TransitionEvents) as "not busy". Does that
let the player start moving during the follow-through?

**Plain answer.** **No.** The follow-through always plays to its exit point, about 30-58 frames after
contact (median 45).

* The "not busy" reading only makes the **movement planner** believe the player is free early. It then
  plans the recovery run (and its reach estimates) as if the swing were over.
* The animation system still refuses to leave a Fatality clip before its third TransitionEvent (the
  Out at phase ~0.8).
* So the effect is a planning error, not a shorter swing. It matters little, because a put-away
  usually ends the point (I).

**Evidence.**

* **Busy test (C).** `fn_886CD3C8` (`python3 -I ppcd.py 886CD3C8`) takes the top active layer
  (`fn_886C4638`).
  * It returns 0 unless the clip's TransitionEvent count (record +0x74) == 2 (`886CD404..886CD40C`).
  * Otherwise it returns max(0, (TE1.Position - t0)(ratio - 1) + base - now).
  * Fatality clips have 3 events, so they return 0.
* **Readers of busy (C).** `callers.py 886CD3C8`: `fn_88688948` (lead = busy + 15), `fn_8868B4E8`,
  `fn_88691E90`, `fn_88699300` cases 6 and 22 (`0x8869974C`, `0x88699918`), and `fn_886AA280`
  (`0x886AA414`). All are planner-side estimates.
* **Exits from Fatality (C, data).** Rows 64, 65 and 66 of the transition matrix each list 72 targets,
  all locomotion or idle sub-groups (73-264). All use rule 114 = Allow, SourceEventIndex **2** →
  DestEventIndex 0.
  * There is no swing → swing entry, so a new swing cannot chain out of a put-away either.
  * Command: `python3 -I exits.py data/gameplay/animation_rules.yaml 64 66` prints `{2: 72}` for each.
* **Matrix check (C).** The matrix is checked by `fn_886C5A08`, the only legality test for a new node
  (movement-and-animation s7.5). No rule reads the stick.

**Confidence.**

* C: busy = 0 for Fatality, and exit only at event 2 through the matrix.
* I: no other path (cutscene, miss or end-of-point reset) clears the layer early during play. Those
  paths are not driven by the stick.

---

## R17: can the swing tail be cut short (all swings)?

**Question.** During a normal groundstroke, does pushing the stick start locomotion before the clip's Out
event?

**Plain answer.** **No.** Every swing clip can only hand over to movement at one fixed exit point:
* ordinary swings: their second TransitionEvent, 27-44 frames after contact for groundstrokes (p10-p90);
* put-aways: their third TransitionEvent.

The stick has no say in when that happens. During the tail the root motion of the clip moves the
player.

**Evidence.**

* **Exits (C, data).** `python3 -I exits.py data/gameplay/animation_rules.yaml 0 72` gives the source
  event index of every matrix exit for the swing and special sub-groups:
  * sub-groups 0-63 and 67-69: all exits from **event 1**;
  * 64-66 (Fatality): event 2;
  * 70: event 0;
  * 71 and 72: event 1.
* **Event 1 (D).** For a 2-event swing clip, event 1 is the Out-only window. Example clip i 0: TE1
  at phase 0.6098, In 0, Out 1.
* **Rules (C, data).** Rules carry only kind, group/sub-group, event indexes, vivacity speed and blend
  counts. None names an input.
* **Code (C).** The only legality test is `fn_886C5A08`. The tail lengths are in
  movement-and-animation s7.5.
* **Exception (D).** Sub-group 70 exits from event 0, its first window. It was not identified further;
  check its name in `anim_groups` before relying on it.

**Confidence.** C for the data and the single legality test. I that no code path outside the matrix
replaces a playing swing layer during a rally.

---

## R13 (OPEN 3.2): the replan check `fn_886A9678`

**Question.** When does `fn_886A9678` return 1 (→ planner state 9, Replan) or -1 (→ 13, Hold)?

**Plain answer.** While the player runs to the ball, the planner asks each frame: "will I be in place
in 20 frames?"

* "In place" means:
  * less than 40 cm to the side of the line from the stand point to the ball;
  * along that line, inside a short window: -30..0 cm when still closing in, -20..+30 cm otherwise.
* If in place with **10 frames or fewer** left to the ball, it re-plans the final approach (state 9).
* If in place **earlier**, it stops and holds (state 13). So a player who arrives early plants and
  waits instead of overrunning.
* Before the swing clip has passed its marked event, the check only updates the swing target and
  returns 0.

**Evidence.**

* **Callers (C).** `fn_886A9678` is called from the planner state function `fn_886B88BC` at five sites:
  `0x886B9114`, `0x886B9228`, `0x886B9980`, `0x886B9E78`, `0x886BA038` (`python3 -I callers.py 886A9678`).
  These are states 4, 6, 12 and 16 (movement-and-ai A.4c).
* **Latch (C).** `fn_886A0188` at `0x886A96E8` reads the animation history, giving the latch P+0x123.
* **Prediction (C).** `fn_8868ED00` at `0x886A97B4` is the 20-frame position prediction.
* **Pool constants (C).** `lfs` at `0x886A993C` (+0x404), `0x886A998C` (+0x79C), `0x886A9994` (+0x42C) and
  `0x886A99B0` (+0x134). These are 40, -30, 30 and -20 per movement-and-ai A.4c (the pool is relocated
  data, so the raw dump shows garbage). The return is 0 at `0x886A9A38`.
* **No grade read (C).** The function reads no PlayerState grade. The A.4c correction stands.

**Confidence.**

* C for the conditions and the callers.
* No frequency estimate: it depends on the run-time ball and player paths. I: an early arrival (-1 →
  Hold) is the common case on slow balls; state 9 is the common case on balls the player reaches late.

---

## R24: the no-press synthesized auto swing

**Question.** When does a swing request start without any button press, and what shot comes out?

**Plain answer.** If the player never presses, the game still swings for him in three fast-ball cases:

* a **fast return of serve** that arrives close to him (within the Return-rated distance);
* a **fast ball at the baseline** that arrives close (within the Hand-rated distance);
* a **fast volley at the net** in singles (not doubles mode) that arrives quickly and close.

It never fires on the first frame after the stroke reset. The swing is uncharged, so the shot is a
**Flat Finesse** groundstroke or a **FlatVolley**: a soft block back, never a put-away.

**Evidence (C).** Pre-wait state `0x93E5E96D` in `fn_886B3CF8`, gate at `0x886B4244`. With no button
held, it enters `0xAFAF1093` when ctrl+0x38 > 0 (not the entry frame, see R20) **and** one of:

| case | fast-ball flag (Planner_Reset `fn_886BA768`, sample y < 240) | evaluation |
|---|---|---|
| return of serve | S+0x5DD: frames < 65 (PT+0x110), \|dz\| < 300 (PT+0x124) | S+0x7C4 > 0.5, graph 177: depth CF4 < lerp(200, 400, Return) |
| baseline | S+0x5DF: frames < 50 (PT+0x118), \|dz\| < 250 (PT+0x12C) | S+0x7C0 > 0.5, graph 176: CF4 < lerp(150, 400, Hand) |
| volley | IsVolley and S+0x5DE: frames < 35 (PT+0x114), \|dz\| < 200 (PT+0x128), and team mode != 2 | S+0x7BC > 0.5, graph 175: CF0 < 40 and CF4 < lerp(175, 250, Hand) |

* **Raised entries (C).** It raises the Flat (`0xF578057A`) ShotTriggers entries. Latched ctrl+0x58D
  stays 0, so the charge stays 0. Power < 0.15 gives class FlatFinesse (volley: FlatVolley), and the
  Fatality row cannot pass (R21 gate 1).
* **Mode (C).** In the autoswing walk the mode is AutoSwingBad unless S+0xD10 or SlowDown holds
  (controls s18.2). The fast-ball cases fail graph 179 (CF0 ≥ 60), so the mode is normally
  AutoSwingBad (I).
* **Ratings (I).** The flags need both a short flight and a short lateral distance. A higher Hand or
  Return rating widens the distance band, so better players get the auto block more often.

**Confidence.** C for the conditions and the shot class. I for how often it fires; that depends on
the ball and the ratings, and no simulation was run.

---

## Corrections to existing docs (for the doc owners)

* **controls s18.3, "Meaning of ctrl+0x38 is open".** ctrl+0x38 is the frames-in-state counter of the
  request state machine. It gates both the pressed and the synthesized request (C).
* **gp3.** World mode 2 = match, not doubles (C).
* **controls s18.7 item 4.** There is no Height qualifier on Fatality clips. Height only enters the fit
  cost (C). A new item is the move-set entry gate: no Fatality from Jog, Rush or InPositioning (C, data).
* **OPEN 3.16 / R22.** busy = 0 is a planner-estimate issue only. The tail is not cut (C + I).
