# Controls and shot selection: from the pad to the chosen shot (agent G2)

This note follows the path from the controller to the shot the game picks. It covers the pad driver,
the data-driven InputMapper, the PlayerState input block, the shot-button latch, the power (charge)
value and its Finesse / Medium / Powerful tiers, the timing inputs, the full shot-selection decision
tree in `Settings.bin`, where the Risky rows go, aim, serve, and how the AI feeds the same path.

It builds on and **corrects** `input-to-shot.md` and `shot-to-template.md` (section 13 lists the
corrections). Agent G2b extended it with the power counter and divisor, the trigger chain, the
serve path, the stick channel, wood, and a full trace of RT/LT (section 15). Values are quoted where they explain behaviour. The full dump is
`data/gameplay/shot_tree.yaml`, and the flat tree for the C reference is `data/gameplay/shot_tree.tree`.

Confidence tags: **H** = read in code or data and reproducible. **M** = consistent structural
evidence, partly interpreted. **L** = inference. **U** = unknown. Addresses are xex VAs. `S` is the
PlayerState element (0x1070 bytes, `PC+0x74`). `PC` is the PlayerController. Every name hash is
`zlib.crc32` of the ASCII name.

## 0. The model in plain terms

1. **Pad to PlayerState** (H). The pad driver fills a 0xC4-byte record. The InputMapper (data,
   `Settings.bin` `cfg+0x8E0`) writes it into `S.InputState` (S+0x40C..0x4F0) as named bools and floats:
   `Buttons/@A..@RT`, `ShotTriggers`, `@Risk`, `@Rush`, the sticks and the serve inputs.
   - A/B/X/Y = Flat/TopSpin/Slice/Lob.
   - LT **or** RT = `@Risk`. A trigger counts as held above 128/255. LT is also read on its own
     (`Buttons.LT`, s15).
   - RB = `@Rush`, `@ReqFastRepos`, `@ReqVolleyRepos` (go to the net). LB = `@ReqSpeedSwing`,
     `@ReqBaselineRepos`.
   - Left stick = aim **and** movement. Right stick = advanced serve.
   - Every control, edge, output path, offset and stick parameter is in `data/gameplay/input_map.yaml`.
2. **Stroke**. The first held face button is latched (priority Flat > TopSpin > Slice > Lob). When the
   request starts, `fn_8868F178` writes the 12-byte `S.ShotSelection.Request` (S+0x400):
   `IsFlat, IsSlice, IsTopSpin, IsLob, IsRisk, IsPowerful, IsMedium, IsClassicServe, IsAdvancedServe,
   IsSmash, IsWood, IsWoodDown`. **IsSmash** replaces the stroke when the overhead situation flag
   (`S+0x5DA`, Context.IsSmash) is set. (H)
3. **Power = how long the shot button is held** (H, s5). A frame counter (S+0xDFC) starts at 0 when the
   request starts and counts every frame until the swing is committed. The commit happens when the
   button is **released**, or automatically 12 frames before contact if it is still held. Each frame
   `power = min(frames / 60, 1.25) / 1.25` (`fn_8869D720`). The divisor 60 is
   `GameplayInterface.bin` `EngineConfig/@Frequency`.
4. **Tiers** (H). Three one-curve analyser graphs read `power` and give
   **Finesse = power < 0.15**, **Medium = 0.15 <= power < 0.70** and **Powerful = power >= 0.70**.
   In hold time: **Finesse below 0.1875 s (about 11 frames), Medium to 0.875 s (52.5 frames),
   Powerful from 0.875 s, saturated at 1.25 s (75 frames).**
   - Each bool is "graph output > 0.5" (`fn_886872A0`).
   - `fn_886783B0` copies Powerful/Medium into `IsPowerful`/`IsMedium`. Finesse is the "neither" branch of the tree.
5. **Tree** (H). A 33-node binary tree in `Settings.bin` (walker `fn_8865A938`) tests in this order:
   1. WoodDown, Wood
   2. classic serve (stroke x tier), then advanced serve (stroke)
   3. Smash
   4. baseline: tier x stroke, with Slice+Risk = drop shot
   5. volley: stroke only (no tier), with Slice+Risk = drop volley

   The leaf names a template row by id. The planner (`fn_886B0490`) runs at the **animation point**,
   12 frames before contact (`PlayerTuning+0x740`), not at the release (s4).
6. **RT/LT do not make a "risk shot"** (H, s15). The Risk bit changes the row only under Slice
   (drop shot, drop volley). Otherwise it is only copied to the HUD/telemetry and statistics. No
   analyser graph and no ball routine reads it. The Risky rows 12-15 are reachable only through the
   debug shot override. **LT** additionally requests an **inside-out** shot: it feeds
   `Context.InsideOutRequested` and, with the left stick pushed sideways, forces the movement planner
   to commit a swing side at once (s15).
7. **Aim** (H). It uses `Stick_Move` (S+0x448/0x44C). depth = min(|stick|, 1). angle = atan2 of the
   stick, with +pi on the mirrored side. The stick channel itself has a 0.4 **radial** dead zone
   rescaled to 0..1 (s3.2).
8. **Timing** (H for the code, M for the meaning).
   - `S+0xCF8` = frame the shot button was pressed minus the frame of the last launch.
   - `S+0x544` (`ShotContext.ManualShotTiming`) = `TimingState.TimingValue` (S+0xD08) at commit.
   - The **GoodTiming** graph takes the signed timing value in -1..1. Its window is |t| < 0.3 for a
     skill input of 0 and widens to |t| < 0.8 for 1.
   - A **Wood** (frame) shot is forced when |`S+0x544`| >= 0.1 while the animation controller has armed
     the wood check (racket close to the ball).
9. **Serve** (H, s9). Toss with A/B/X (or flick the right stick for the advanced serve), hit on the
   release. Serve power = release time / toss length (0..1), and **Powerful above 0.8, Medium from 0.1**.
   Serve timing comes from a per-animation curve of the frames between release and contact; late
   releases are penalised faster than early ones.

## 1. Provenance

| item | value |
|---|---|
| `Settings.bin` (`Core.arc` 334e7e0d) | 286,492 B, sha256 `55cb175dbaf64e30d75f6fe72ae71305a39a39cffca7a2fa3b2e5471431a0167` |
| `Expressions.bin` (`Core.arc` fa94f637) | 581,988 B, sha256 `fd3bc49b44ca4b77deebc58acaefe67763a273538f4901266f949e9ec9dedee9` |
| `Layoutall.bin` (disc root) | 760,816 B, sha256 `67793f5b7dc771f8fde298ef07e8976d9362c864ac577a4c9db6b2bf874788c5` |
| `Swing_DLL.dll` (PE image) | 13,848,064 B, sha256 `a7f28b29ef72fcc88c9b7c8208d27367b2e1bcfdafbeaddc49b9e8d32f952ba9` |
| tools | Python 3.13.18 (stdlib), capstone 5.0.7 (`work/disc/ppcd.py`), `tools/fn_asm.py` with `TS4_MATCHING_DIR=work/matching-b9`, cc 13.3.0 |
| `GameplayInterface.bin` (`Core.arc` f26cdc20) | 5,748 B, sha256 `8d4f3685bd5ca2246525e983bebfd9176a247d5dca1b0f8374786fefe2c5dd83` (disc and TU1) |
| extractor | `python3 tools/ts4data/shot_tree.py --settings work/disc/core/334e7e0d.bin --expressions work/disc/core/fa94f637.bin --layout work/disc/Layoutall.bin --interface work/disc/core_all/f26cdc20.bin --input-map data/gameplay/input_map.yaml --out data/gameplay/shot_tree.yaml` |
| values written | `data/gameplay/shot_tree.yaml`, `shot_tree.tree` (adds `risk_curve`, `frequency`), `input_map.yaml` (every control, stick item and serve table) |
| reference C | `ref/gameplay/shot_select.{h,c}`, test `ref/gameplay/test_shot_select.c` (synthetic; optional real-file walk) |

## 2. PlayerState schema from `Layoutall.bin` (new, H)

`Layoutall.bin` holds the reflected layout of every XData type. That includes PlayerState: the type
whose fields put `ShotSelection` at 0x400, with size 0x1070. This turns every XData path in
`Settings.bin` into a byte offset, and it settles which byte is which. `shot_tree.py` resolves the
offsets with its `Layout` class.

Format, refining `docs/disc-data.md` s3:
- The type records are an array `{rel, count 3642}` at file 0x20, at 0x40 bytes each.
  Word 12 is the type crc and word 13 is the size.
- Words 6/7 point to 7-word scalar-field records `{type, size<<16, next-name, OFFSET, type, NAME, align}`.
- Words 9/10 point to 9-word field records `{TYPE, size<<16, NEXT, ?, kind 0xD543463B, NAME, OFFSET, align, 0}`.
- A field's type crc is stored in the record of the **preceding** field (the `{type, next-name}` pair).
  For the first field it is in words 0..5 of the type record.

Validation:
- Six independent anchors from code agree: Flat 0x400, Slice 0x401, TopSpin 0x402, Lob 0x403,
  Risk 0x404 (`fn_8868F178`) and Smash 0x409.
- InputState.Risk = 0x4D8 matches `fn_88687528`.
- Stick_MovePolar Power/Angle = 0x440/0x444 match the "stick used" test of gp2.

Names marked `?` are unresolved hashes.

| S offset | field (XData path) | role |
|---|---|---|
| 0x040 | `PSMove` {Preparation{MaxSpeed,?,Length} 0x40, Swing{...} 0x4C, Output{PressAndHold} 0x58, ? 0x5C, int 0x60} | motion-controller swing model (PS Move legacy). `S+0x58` caps power (s5) |
| 0x3A8 | `SwingSelection.Request.Power` = {RequirePowerful 0x3A8, RequireMedium 0x3A9, RequireFinesse 0x3AA} | tier flags (s5) |
| 0x3AC | `SwingSelection.Request.Style` | style hash (PlayerTuning +0x14 or +0x18, handedness) |
| 0x3B0 | `SwingSelection.Output` {Timing, Power, Control, ...} | grade hashes |
| 0x3D4 | `SwingSelection.EvaluationOutputs` {RequireFinesse 0x3D4, RequireMedium 0x3D8, RequirePowerful 0x3DC, ? 0x3E0, ? 0x3E4, GoodTiming 0x3E8, Wood 0x3EC, ? 0x3F0} | rule graph outputs |
| 0x400 | `ShotSelection.Request` (12 bools) | the tree conditions (s6) |
| 0x40C | `InputState.Shots` list `{Id, Raise}` | RELEASE events per shot id |
| 0x418 | `InputState.ShotTriggers` list `{Id, Raise}` | LEVEL (held) per shot id. Read by `fn_8868F178` |
| 0x424 | `InputState.?` (5 bools) | `S+0x424/0x425` select the serve/return hash in the latch |
| 0x429 | `InputState.DPad` {Up, Down, Right, Left} | |
| 0x430 | `InputState.Stick_Aiming` {X, Y} | left stick (filter header 1) |
| 0x438 | `InputState.d3ef3bda` {X, Y} | unmapped by the config |
| 0x440 | `InputState.Stick_MovePolar` {Power, Angle} | left stick polar (movement, InputNotation) |
| 0x448 | `InputState.Stick_Move` {X, Y} | left stick. **Used by aim** `fn_8869C010` |
| 0x450 / 0x460 / 0x468 | `Stick_1` (D-pad x25) / `Stick_3` (right stick x25) / `PolarStick_3` | |
| 0x470 | `InputState.Buttons` {A, B, X, Y, PressA..PressY, ReleaseA..ReleaseY, LB, RB, LT, RT} (16 bools) | levels 0x470..0x473, press edges 0x474..0x477, release edges 0x478..0x47B |
| 0x480 | `InputState.Serve.Classic` {Throw, ?, ThrowFlat, ThrowSlice, ThrowTopSpin, Flat, Slice, TopSpin} | classic serve: toss levels and hit-on-release |
| 0x488 | `InputState.Serve.Advanced` {PolarStick 0x488, CartesianStick 0x490, AnimationSpeedFactor 0x498, SpeedFactor, Amplitude, Precision, ?, ?, ?, bool 0x4B4, Throw 0x4B5, ? 0x4B6, ...} | advanced serve. The four floats are the `State.bin` HUD "Serve" labels |
| 0x4C8 | `InputState.Serve.IsAdvanced` | |
| 0x4D8 | `InputState.Risk` | LT/RT level |
| 0x4D9 / 0x4DA | `InputState.ShotTriggerDetected` / `InputState.ShotDetected` | latch "held" / "released" bytes (swing trigger vtbl +0x28/+0x2C) |
| 0x4DB..0x4EA | SpecialShot, SpecialShotDetected, Rush, ReqBaselineRepos, ReqVolleyRepos, ?, ReqSpeedSwing, ReqFastRepos, OnRaiseReqBaselineRepos, OnRaiseReqVolleyRepos, InvertPaddle, RequestChallenge, ShotEditor_Launch, ShotEditor_Reset, AskNext, AskPrevious | |
| 0x500 | `Context.ShotContext` (0x80) | 0x544 = `ManualShotTiming` (s7). 0x560 IsHuman. **0x574 ModeBaseLine** (tree `IsBaseLine`). 0x575 IsSmash |
| 0x5D8 / 0x5D9 / 0x5DA | `Context.IsServing` / `Context.IsVolley` / `Context.IsSmash` | serve situation, volley mode, overhead situation |
| 0x5DC / 0x5DD / 0x5E1 | `Context.InsideOutRequested` / `IsFastBall` / `IsPrepared` | 0x5DC = LT inside-out request (s15.4) |
| 0x7C8 | `#7e28dbc0.InsideOut` (float 0/1) | inside-out decision, input of 27 control graphs (s15.3) |
| 0xA40 | `ReceiverState` (0x440, also `PC+0x20`) containing `TimingState` (0xCE0) | `S+0xCF8` = press-to-launch frames. `S+0xD08` = `TimingValue`, copied to `S+0x544` |
| 0xDFC | `ReceiverState.82526c5c.{FrameCount 0xDFC, Value 0xE00}` | power: hold frames and power value (s5). Input of the tier graphs |
| 0xE04 | `ReceiverState.8cbcac9b.{FrameCount 0xE04, Value 0xE08}` | Risk hold frames and value (curve `cfg+0x908/0x920`); no reader |
| 0xE80 | `ServeState.HumanState` {mode 0xE80, 0xE84, ServeClass 0xE88}; `ServerState` counter 0xEBC | human serve input node (s9.1) |

## 3. Pad and InputMapper (values in `data/gameplay/input_map.yaml`)

### 3.1 Buttons

- **Driver** `fn_888854B0` (H). Digital buttons give 0/255 and triggers 0..255. Axes are int16 with
  an invert byte. The records go into a ring at `lbl_88D45B1C+0x234`.
- **Mapper** `fn_88910F50` / `fn_8890DB90` (H).
  - A LEVEL bool is "value != 0", and for LT/RT "value > 0x80". Then `invert` is applied.
  - PRESS/RELEASE take bits 0x40/0x80 of the slot flag word and last one poll.
  - Root `cfg+0x8E0` -> file 0x2C110. Buttons at +0 (11 entries), stick channels at +0xC (3).
  - +0x18 holds 4 entries of 0x34 bytes keyed Slice/Flat/TopSpin/Lob, and +0x24 holds 3 entries with
    angle sectors in degrees (30-90, 90-150, 150-200, 200-270, 270-340, 340-360). The mapper loader
    does not read them; they look like PS Move gesture tables (U).
  - Floats 0.55 and 0.8 sit at +0x30/+0x34, words 1, 0 at +0x38 (U).
- **Shipped mapping** (H):

| control | outputs (S offset) |
|---|---|
| A / B / X | LEVEL `ShotTriggers/Shot[Id]/@Raise` (list 0x418); RELEASE `Shots/Shot[Id]/@Raise` (list 0x40C); LEVEL `Serve/Classic/@Throw<Stroke>` (0x482/0x484/0x483); RELEASE `Serve/Classic/@<Stroke>` (0x485/0x487/0x486); `Buttons` level/press/release |
| Y | the same shot pair for Lob; LEVEL `@SpecialShotDetected` (0x4DC), RELEASE `@SpecialShot` (0x4DB). No Lob serve |
| LT | `Buttons/@LT` (0x47E), LEVEL `@Risk` (0x4D8), PRESS `@AskNext` |
| RT | `Buttons/@RT` (0x47F), LEVEL `@Risk` (0x4D8), PRESS `@AskPrevious` |
| LB | `Buttons/@LB` 0x47C, `@ReqSpeedSwing` 0x4E1, `@ReqBaselineRepos` 0x4DE, PRESS `@OnRaiseReqBaselineRepos` 0x4E3 |
| RB | `Buttons/@RB` 0x47D, `@ReqFastRepos` 0x4E2, `@Rush` 0x4DD, `@ReqVolleyRepos` 0x4DF, PRESS `@OnRaiseReqVolleyRepos` 0x4E4 |
| Start / Back / R-click | `@ShotEditor_Launch`, `@RequestChallenge` (Hawk-Eye challenge), `@ShotEditor_Reset` |

`@AskNext`/`@AskPrevious` are menu/replay paging events (debug: `fn_886C0568` steps a debug index with
them). Hold durations are **not** a mapper feature: no item has a timer. Every hold-dependent
quantity comes from frame counters in the swing controller (s4, s5).

### 3.2 Stick channels (H for code, values from data)

Loader `fn_88910038` (item types `8312E402` cartesian, `B8ED75CD` polar, `A31497B5` direction),
runtime `fn_88910F50` -> `fn_8890E358`:
1. The raw int16 axis (`fn_8890D5F0`) is converted to float and **negated when the item's invert
   bool is 1**. The two "header words" of each item noted by G2 are the paths of those invert bools.
   In the shipped map every item binds them to `InputState/@InvertPaddle` (S+0x4E5).
2. `angle = atan2(x, y)` (`fn_88564BF8(f1 = x, f2 = y)`) and `mag = sqrt(x^2 + y^2)`.
3. Optional snapping of the angle to N sectors (runtime +0x24; not used by the shipped items).
4. **Radial dead zone**: if `mag <= dz * 32767` (const `0x880023EC`) every output is 0. Otherwise
   `m = clamp(mag / 32767, 0, 1)`, `out = (m - dz) / (1 - dz)`, and `(x, y) = out * (x, y) / mag`.
5. Orientation flags at runtime +0x28/+0x29, then `angle * 1/(2 pi)` (`g_ts4_script_constants+0x1B8`).
   *Read in full (runtime-answers-d R8, C):* the flags are item bytes +0x24/+0x25 XOR the
   `PlayerInputConfigState` FlipX/FlipY (entry +0xC/+0xD, true in all four shipped entries). (0,0) wraps
   the angle into [0, 2pi); (0,1) `2pi - a`, y negated; (1,0) `pi - a`, x negated; (1,1) `a + pi`, both
   negated. There is no additive 0.5. `Stick_MovePolar` (bytes 1,1) runs with (0,0), so its Angle over
   (-pi, pi) is **`atan2(-x, -y)`**; the Serve/Advanced, PolarStick and `PolarStick_3` items (bytes 0,1) run
   with (1,0).
6. **Cartesian** item: `X = x * scale[0]`, `Y = y * scale[1]`. **Polar** item: `Power = lerp(power_range, out)`,
   `Angle = lerp(angle_range, normalised angle)`. A running-average filter exists (item word +0x20:
   10 for `Stick_Move`, 1 for the others; M).

| channel | dead zone | items (S offset) |
|---|---|---|
| left stick | 0.4 | `Stick_Aiming` x1 (0x430), `Stick_Move` x1 (0x448, filter 10), `Stick_MovePolar` Power 0..1 / Angle -pi..pi (0x440/0x444) |
| D-pad | 0.4 | `Stick_1` x25 (0x450), `DPad/@Up..@Right` (threshold 0.5) |
| right stick | 0.4 | `Stick_3` x25 (0x460), `Serve/Advanced/CartesianStick` x10 (0x490), `Serve/Advanced/PolarStick` (0x488), `PolarStick_3` (0x468) |

`ref/gameplay` ports this as `ts4_stick_channel`, `ts4_stick_cartesian` and `ts4_stick_polar`
(snapping and filter left out). TU1 changes the left-stick axes `LeftX/LeftY` to `AnyX/AnyY` (s16),
which matches the 2011 patch note "Directional buttons player control added".

## 4. Shot request: latch, state machine, trigger chain

- **`ShotInputLatch`** `fn_88679C78` (PC+0x50, H). While nothing is latched it latches the first set
  of `Buttons.A/B/X/Y` (S+0x470..0x473) as Flat/TopSpin/Slice/Lob. Each frame it does the following:
  - `S+0x4D9` (`InputState.ShotTriggerDetected`, be84dbd4) = "a shot button is held" and `S+0x4DA`
    (`InputState.ShotDetected`) = "the latched button was released".
  - It appends `(S+0x9D4, S+0x9D0)` to the stick ring `S+0x4CC`.
  - It stamps the last frame each of `PressA..Y, ReleaseA..Y` (S+0x474..0x47B) was true at `latch+0x1C..0x38`.
- **Swing trigger interface** (`PC+0x44`, set in `fn_886B83B0`; human: `&PC+0xF4`, vtbl `0x880F46B8`;
  AI: `&PC+0x48`). Human slots (H):
  - `+0x28` = `S+0x4D9` (button held), `fn_8865AB98`.
  - `+0x2C` = `S+0x4DA` (released); it also loads a countdown `this+8 = PlayerTuning+0x74C` (40 frames), `fn_8865AB70`.
  - `+0x30` decrements that countdown, `fn_8865AB58`.
  - `+0x34` = **swing now**: `S+0x98` (`PlayerEvents.BallShot.AtFrame`, the predicted contact frame) is
    valid and `S+0x98 - clock <= PlayerTuning+0x740` (**12 frames**), `fn_88662458`.
- **Request state machine** `fn_886B3CF8(PC, state)` (called from `fn_886BF260`; H for flow).
  - **`0xAFAF1093`** (waiting). On `ShotTriggerDetected` the first time: `fn_8868F178` (Request) and
    `fn_8866B8C0` (press stamp, s7), and `PC+0x58D = 1` (latched). The re-press path is `fn_88698538`,
    which also resets the charge counter (FrameCount = 0, Value = 0). If the human releases in this
    state the swing is **committed** at once: `S+0x544 = TimingState.TimingValue (S+0xD08)`,
    `PlayerInfo[slot]+0xB4 = Good`, `PC+0x58C = 1`, `fn_8866B738`, next state `0xF6EB6636`. Otherwise
    `fn_8868E320`/`fn_8866B5B8`/`fn_886B0380` and next state `0x658B2E11`.
  - **`0x658B2E11`** (swing running). If vtbl `+0x34` (12 frames before contact): commit if not yet
    committed, `fn_886783B0`, then the planner **`fn_886B0490`**, next state `0xA1903341`. Else, if
    the human releases: commit.
  - In the three states above the charge counters advance while not committed (s5).
  - On interrupt, `fn_886B3AE8` copies shot state and calls the planner
    for a running swing even if already committed or AI-controlled. Only
    an uncommitted human swing copies +0xD08 to +0x544, writes Good to
    the slot grade and sets controller +0x58C. Aiming is checked and
    released if present after planning. States 0xAFAF1093 and 0xF6EB6636
    instead zero +0x24 and +0x28 in both animation channels. Aborted
    and completed requests skip both paths.
  - The second stop predicate (`0x8866BAE0`) tests clock equality with
    the event tick when flow +0x328 is set. Otherwise it requires doubles
    and a playing partner clip. On interrupt, flow +0x328 or a positive
    second predicate in doubles sets state +0xFBA and clears +0xFBC.
    Otherwise the inverse flags are written, the zone callback runs,
    and +0xFBC is read again before deciding whether to notify.
    Run `python3 tools/check_swing_interrupt.py` with the local Swing
    image to compare the predicate and interrupt writes. The replay
    supplies the zone and registry results and records outgoing calls.
    It does not execute the shot planner.
  - In state `0x93E5E96D` it runs one of three analysers (`this+0x328` when `Context.IsVolley`, else
    `+0x3B0`/`+0x36C`) and requests the swing if `S+0x5DD && S+0x7C4 > 0.5`, `S+0x5DF && S+0x7C0 > 0.5`
    or `S+0x5D9 && S+0x5DE && team mode != 2 && S+0x7BC > 0.5`.
  - With no button, the **auto swing** sets `Raise` on every ShotTriggers entry whose Id is Flat (`+0x5E0`).

  So **the power stops growing at the release** (or at the auto trigger, if the button is still held),
  while **the shot row is chosen at the animation point** 12 frames before contact. The state hashes are
  unnamed.
- **`fn_8868F178`** (H).
  1. It takes the first entry of **`InputState.ShotTriggers`** (S+0x418, the LEVEL list) whose
     `Raise` is 1, and stores its Id at `PC+0x3C`. **Smash replaces it when `S+0x5DA`** is set.
  2. It clears S+0x400..0x40B.
  3. It sets IsFlat/IsSlice/IsTopSpin/IsLob/IsSmash from the id and `IsRisk = InputState.Risk`.
  4. It calls `fn_8865ED78` (tree walk).
  5. If the chosen row id is `DropShotNormal` (c47dfdc1) or `DropVolley` (8ff66130), it sets
     `PC+0x3C = crc32("DropShot") = 0x990377A5`.
- **Sticky bits** `fn_88687528` / `fn_8867AEB8` (H). `PC+0x3C` (byte) |= `InputState.Risk` and
  `PC+0x3D` |= `InputState.ReqVolleyRepos` (RB) for the whole request; Risk is written back to S+0x4D8
  and `IsRisk`. With `Context.IsSmash` they set `IsSmash` and the Smash id. Both are cleared on entering
  `0xAFAF1093` (`fn_886A84C0`). So tapping RT/LT or RB at any time during the request counts.
- **`fn_886783B0`** (H). It copies a 0x40-byte block from the scratch ball into `S+0x500`, sets
  `IsPowerful = S+0x3A8`, `IsMedium = S+0x3A9`, the Smash id again when `S+0x5DA`, and
  **`ModeBaseLine (S+0x574) = !Context.IsVolley (S+0x5D9)`** (`+0xA4`).
- **Command copy** (`fn_886B5128 +0x44C`, H). When `*(PC+0x40)` is set (a recorded or remote command),
  it copies the command bytes into the state: C+0x99 -> IsVolley, C+0x98 -> IsSmash,
  C+0x9A -> **IsPowerful**, C+0x9B -> **IsRisk**.

## 5. Power (charge) and the Finesse / Medium / Powerful tiers

### 5.1 The counter (H)

`ReceiverState` hangs off `S+0xA40` (also `PC+0x20`). Two charge records live there:
- `ReceiverState.82526c5c` = `{FrameCount S+0xDFC, Value S+0xE00}` (the **power**).
- `ReceiverState.8cbcac9b` = `{FrameCount S+0xE04, Value S+0xE08}` (a **Risk hold** value).

`fn_886B3CF8`, states `0xAFAF1093` (+0x134), `0xF6EB6636` (+0x6EC) and `0x658B2E11` (+0x9C0):
```
if (!PC+0x58C committed && (AI || PC+0x58D latched)) {
    S+0xDFC += 1;                          // every frame from the press
    if (InputState.Risk) S+0xE04 += 1;     // only while LT/RT is held
}
fn_88698538 (new request): S+0xDFC = 0, S+0xE00 = 0
```

### 5.2 The value (H)

Every frame, before the state machine, `fn_886BF360 +0xF8` calls `fn_8869D720` (human, not PS Move):
```
D = **(World+0x44)                    // GameplayInterface root: EngineConfig/@Frequency = 60
alt = fn_8868F0D8(PC, "InstantRocket")   // Profile.SkillList skill value > 0.5
S+0xE00 = curve16(alt ? cfg+0x914 : cfg+0x8FC)(S+0xDFC / D)
S+0xE08 = curve16(alt ? cfg+0x920 : cfg+0x908)(S+0xE04 / D)
curve16 key {x0,x1,y0,y1}: y = y0 + clamp(x-x0, 0, x1-x0)/(x1-x0) * (y1-y0)
```
- `D` comes from `GameplayInterface.bin` (Core.arc `f26cdc20`, 5,748 B, sha256 `8d4f3685...dd83`,
  identical in TU1), type `5e16cf76`, `GameplayInputs.EngineConfig.Frequency` = **60** at root+0. The
  path string `GamePlayInterface:/SwingGameplayInterface/GameplayInputs/EngineConfig/@Frequency` is at
  `0x880C8F40` (resolved by `fn_886AD030`/`fn_886AC790`). So `S+0xDFC / D` is the hold time in seconds.
- `cfg+0x8FC` and `cfg+0x914` are both `[0..1.25 -> 0..1]`: **power = min(t_hold, 1.25 s) / 1.25**.
  The InstantRocket skill (G4b's scope) picks the alternate curve, which is identical in retail data.
- `cfg+0x908` = `[0..1 -> 0..1]`, `cfg+0x920` (InstantRocket) = `[0..0.9 -> 0..1]`. **No reader of
  S+0xE08 was found** in code or in any analyser graph: the Risk hold value is computed and unused.
- The planner `fn_886B0490` computes power itself only on the PS Move path (`IsPSMove`, then capped by
  `S+0x58 PSMove.Output.PressAndHold`) and for the AI (`min(previous, new)` with
  `F = clock - rally+0x68`). For a pad player it uses the counter value above.

### 5.3 Tiers (H)

1. `fn_886872A0` (each frame of the request) runs the analysers at controller
   `+0x108/+0x14C/+0x190/+0x2E4`, which write `SwingSelection.EvaluationOutputs`.
2. It sets `SwingSelection.Request.Power.RequirePowerful (S+0x3A8, 19e5a8dd) = out(0x3DC) > 0.5`,
   `RequireMedium (0x3A9, 4eb93f3d) = out(0x3D8) > 0.5` and `RequireFinesse (0x3AA, 1293ff81) =
   out(0x3D4) > 0.5`. EvaluationOutputs 0x3D4/0x3D8/0x3DC are `RequireFinesse/RequireMedium/RequirePowerful`.
3. `fn_886783B0` copies the first two into IsPowerful/IsMedium.

| graph (index) | input | curve | output cell | meaning |
|---|---|---|---|---|
| `Finesse` d0cb6659 (163) | `ReceiverState.82526c5c.Value` = S+0xE00, cell 107 | 1 on [0, 0.15), 0 on [0.15, 1] | 259 | Finesse |
| `Medium` c1df4081 (164) | same | 0, 1 on [0.15, 0.7), 0 | 260 | Medium |
| `Powerful` 912faaa2 (165) | same | 0 on [0, 0.7), 1 on [0.7, 1] (flat beyond) | 261 | Powerful |
| `PowerfulBall` 729975e2 (169) | hit-point block, cell 72 | 0 below 15, 1 from 15 | 264 | fast incoming ball |
| `GoodTiming` cfdbd245 (178) | ShotContext.ManualShotTiming, SkillList link | lerp(1 if \|t\|<0.3, 1 if \|t\|<0.8; skill) | 273 | timing window (s7) |
| `Wood` 9cafb633 (180) | TimingState (twice), cell 17, ShotContext 2cd48361, fatigue | product of two curve branches | 275 | frame-shot likelihood |

| tier | power | hold time (D = 60) |
|---|---|---|
| Finesse ("Control", tap) | < 0.15 | < 0.1875 s, frames 0..11 |
| Medium ("Normal") | 0.15 .. < 0.70 | 0.1875 .. 0.875 s, frames 12..52 |
| Powerful ("Power", hold) | >= 0.70 | >= 0.875 s, frames 53+, saturates at 75 |

Power is not only a tier: about 25 analyser graphs read S+0xE00 (cell 107) besides the three tier
graphs, and output `AimingState` (cell 145), `ControlValues` (cells 286..297) and related control
cells. So the hold time also feeds aiming precision and control directly (graph formulas: G1/G4b,
`graphs.yaml`). Nothing in code scales ball speed by power. The tier picks the template row
(gp4b, shot-to-template s7). `fn_886B5128 +0xC10` (0x886B5D38) reads `cfg+0xC74`, which is
**`Objective8AllAround.533e0737` = 0.7** inside the F2A0BD48 Objective block at `cfg+0xC34` (G5b names),
not a tier edge: it sets the shot descriptor byte `+0x3F` when the chosen row is one of the
`{Flat,Slice,TopSpin,Lob}Powerful` rows, or when it is a Risky row and `S+0xE00 > 0.7`; byte `+0x3E` is set
for the RiskyFinesse/Finesse group. `cfg+0xC6C/0xC70` are not read through that base (G6b, V). The tier
edges 0.15 / 0.70 come only from the three graphs above plus the `> 0.5` test in `fn_886872A0`.

## 6. The shot-selection decision tree (`Settings.bin`, H)

- **Root.** `cfg+0` = `{rel, 0x48BFC8B8}` -> file 0xD44. There are 33 nodes and 34 leaves.
- **Node record.** `{rel children, 2, 2, condition crc32, rel path, pre-order index}`. `fn_8865A9C8`
  numbers the nodes pre-order, true child first.
- **Walk** (`fn_8865A938`). Read the condition object's byte (bound to the node's XData path). If it is
  1, take child 0, otherwise child 1. A leaf `{id, row index}` gets its row index at init, from an
  exact match on `row+0x88`.
- **Re-walk.** `fn_8865ED78` runs after every Request change. The result is `PC+0xB0`.
- **Offsets.** Condition bytes resolve through the schema (s2) to S+0x400..0x40B. `IsBaseLine` is bound to
  `Context/ShotContext/@ModeBaseLine` (S+0x574).

```
n0  IsWoodDown        T: WoodDown (row 36)
n1   IsWood           T: Wood (row 35)
n2    IsClassicServe  T: n3   F: n11
n3     IsTopSpin   T: IsMedium ? row 20 : (IsPowerful ? row 21 : row 22)            kick serve, 150 km/h rows
n6     IsSlice     T: IsMedium ? row 23 : (IsPowerful ? row 24 : row 25)            slice serve, 140 km/h
                   F: IsMedium ? row 26 : (IsPowerful ? row 27 : row 28)            flat serve, 190 km/h
n11   IsAdvancedServe T: IsTopSpin ? row 29 : (IsSlice ? row 30 : row 31)           advanced serve, no tiers
n14   IsSmash         T: SmashNormal (row 33)
n15   IsBaseLine      T: n16  F: n30
n16    IsPowerful T: [IsTopSpin row 8 | IsSlice: (IsRisk ? DropShotNormal row 32 : row 9) | IsLob row 11 | row 10]
n21    IsMedium   T: [IsTopSpin row 4 | IsSlice: (IsRisk ? row 32 : row 5)                | IsLob row 7  | row 6 ]
                  F: [IsTopSpin row 0 | IsSlice: (IsRisk ? row 32 : row 1)                | IsLob row 3  | row 2 ]
n30    (volley)   IsTopSpin TopSpinVolley row 16 | IsSlice: (IsRisk ? DropVolley row 18 : SliceVolley row 17) | FlatVolley row 19
```

Rows 0..11 are named `{TopSpin, Slice, Flat, Lob} x {Finesse, Medium, Powerful}`: 0..3 Finesse,
4..7 Medium, 8..11 Powerful. The leaf ids are crc32 of exactly those names. The serve leaf names are
in s9.4. The full node table with file offsets is in `data/gameplay/shot_tree.yaml` (`tree_nodes`).

Consequences (H):
- **Test order.** Serve tests come before Smash and IsBaseLine. Wood/WoodDown override everything.
- **Tiers.** In the serve and baseline branches the tree tests **IsMedium before IsPowerful** in serves,
  but **IsPowerful before IsMedium** at the baseline. The two cannot both be set from the power graphs
  (disjoint intervals), so the order only matters for the command-copied flags.
- **Flat.** It is the fall-through of each stroke test: no IsFlat node.
- **Lob.** It has tiers at the baseline. In volley mode Y gives **FlatVolley**, and there is no lob volley.
- **Drop shot.** Slice + Risk at the baseline (all tiers) or at the net. **Risk has no other effect on
  the row.**
- **Not reachable from the tree.** Rows 12..15 (`TopSpinRisky`, `SliceRisky`, `FlatRisky`, `LobRisky`)
  and row 34 (`DefensiveShot`). The C test walks all 2^13 Request/context combinations of the real tree
  and reaches exactly rows 0..11, 16..33, 35 and 36.

### 6.1 The Risky rows (12-15): how they can be reached (H)

1. **`PC+0xB0` has two writers.**
   - `fn_8865ED78` = tree result or the debug override. The override applies when
     `DebugConfig(+0x28 of match)+0xF57 != 0` and `+0x844 == 0`. It then takes the entry whose
     `row+0x88 == DebugConfig+0x840`.
   - `fn_886B1BA0` writes `+0x840/+0x844` and builds a Request directly. It is the shot editor (M for the name), launched by
     `@ShotEditor_Launch` = Start: it memsets the Request and sets stroke/Risk/`IsClassicServe = Context.IsServing`.
2. **The "Risky" id set is statistics only.** It is read in code only for statistics and reward
   classification (`fn_88666288 +0x130`, `fn_886B5128` `info+0x3D`).
3. **Animation-class lookup** (`S+0x70C`). It has no literal writer, and the id sets there are
   classification, not selection (shot-to-template s5).

So Risky rows are reached **only through the debug/shot-editor override** in this build. The retail
Risk bit (LT or RT) picks the drop shot under Slice and is otherwise only recorded (s15).
Retune lever: re-point any leaf id (4 bytes at the leaf record) to `4708429a`, `dba7dd53`, `8c2d5a8e` or
`de481349` to make a Risky row selectable, for example `IsRisk` under TopSpin/Flat/Lob. That needs new
nodes, because the tree only branches on Risk under Slice.

### 6.2 Who sets each Request byte in normal play

| byte | writer | confidence |
|---|---|---|
| IsFlat/IsSlice/IsTopSpin/IsLob/IsSmash | `fn_8868F178` from the first held ShotTriggers entry. Smash if `Context.IsSmash` | H |
| IsRisk | `fn_8868F178` = `InputState.Risk` (LT/RT), kept sticky by `fn_88687528`/`fn_8867AEB8`. Command copy `C+0x9B` | H |
| IsPowerful / IsMedium | `fn_886783B0` from the power graphs. Command copy `C+0x9A` (IsPowerful only). Serve: `fn_886723A8` (s9) | H |
| IsWood | `fn_886B0490` entry: if the anim controller's wood arm `*(PC+0x78)+0x431` is set and `|S+0x544| >= 0.1` (constants `+0x2AC/+0x474`), clear the arm and set IsWood. The arm is set to 1 by `fn_886D6EB0 +0x534` (called from `fn_886E2410`) when the squared 3-D distance between the racket point (`anim+0x250`) and the ball point is below `r28+0x4EC`, and cleared by `fn_886BCE88 +0x2E4` | H for code, M for "racket close to the ball" |
| IsWoodDown | aim builder `fn_886AE528 +0x618..+0x760`: the target x is pushed out to at least 50 from the centre line (`x < 0 ? min(x, -50) : max(x, 50)`); if `x < 0`, IsWood is not set and `|T - v127|^2 < 640000` (`g_ts4_script_constants+0x7EC`, 8 m) then IsWoodDown = 1 and the tree is walked again | H for code, L for meaning |
| IsClassicServe / IsAdvancedServe | **`fn_886723A8`** (serve Request builder): `IsClassicServe = Serve.Classic.Throw (S+0x480)`, `IsAdvancedServe = Serve.Advanced.Throw (S+0x4B5)` (or a motion controller) | H |
| IsBaseLine (ModeBaseLine S+0x574) | `fn_886783B0 +0xA4` = `!Context.IsVolley`; also the movement planner `fn_88699300` (+0x380, +0x55C, +0x728, +0x828, +0x874, +0xC58), `fn_886B8468 +0x8A0` (= `!S+0x5DE`) and `+0x1E34`, `fn_886BCE88 +0x4E8`, `fn_886BDCC0 +0xC8` | H |

## 7. Timing

- **Press stamp** (`fn_8866B8C0`, H). `S+0xCF8` (TimingState) = `latch.stamp[PressA..PressY of the
  held button] - rally+0x68`, as float frames. It is the frame the button was pressed, counted from
  the opponent's launch.
- **Signed timing value** (H for the copy, M for the meaning).
  - `S+0x544` = `Context.ShotContext.ManualShotTiming` (38453afd). It gets `TimingState.TimingValue`
    (S+0xD08) when the swing is committed (s4). For the serve it gets the serve timing curve (s9).
    The `PSMove` graph also writes it, for the Move controller.
  - Its range is -1..1, per the GoodTiming and Wood curves.
  - **GoodTiming** = 1 when |t| < 0.3 (skill 0) up to |t| < 0.8 (skill 1).
  - **Wood** (frame shot) triggers at |t| >= 0.1 when the wood check is armed (s6.2).
- **Hit-quality grade** (gp2 6.4, H). It is rolled once per commit by the analyser at `brain+0x19C`
  from distance, a random number, ball+0x68 and ticks:
  - `S+0x3A0 = out < 0.5 ? Bad : Good`
  - `S+0x3A4` = Bad / Medium / Good at 0.33 / 0.66
- **Five-level factors** (gp8 2.2). VeryGood 1, Good 0.75, Normal 0.5, Bad 0.25, otherwise 0
  (`fn_8865AC08`). `S+0x3B4/0x3B8` are only ever set to Good in this build.
- No code compares the press time with the ball arrival for groundstrokes. That comparison happens
  inside the TimingState analysers (`BaselineTimingAbility`, `VolleyTimingAbility`, `39CFDEBA`;
  analyser-graphs.md s6.2). The control graphs of the `Settings` list `00236a48` (s15.3) read
  `ManualShotTiming` through symmetric curves (for example graph 188: 0.4 at |t| >= 0.7, 0.6 for
  |t| <= 0.3).
- **Serve timing is asymmetric** (H, data `cfg+0x78C`, s9): 5 frames late or early cost the same
  (+-0.2), but 8 frames late give 0.5 against -0.32 early, and 10 frames late give 1.0 against -0.4.

## 8. Aim (H)

> **Superseded for the shot target (GE1, [aiming.md](aiming.md)).** `fn_8869C010` below is the
> planner's movement intent, called only by planner states. The landing target comes from the
> selector's vtbl slot 4 `fn_886935A0`, which reads `Stick_Aiming` (S+0x430) and the AimingConfig
> quads. The AI writes `Stick_Aiming` itself ([ai-inputs.md](ai-inputs.md)), so it is not zero.

`fn_8869C010`. The mode hash is in `aim+0x5C`.
- **Stick mode `0x9E51242B`.**
  - `(x, y) = Stick_Move (S+0x448, S+0x44C)`. Both are forced to 0 for non-human players.
  - `v = (y, 0, -x)`.
  - `depth = min(max(|v|, 0), 1)`. This is the **stick magnitude**, not the forward component.
  - `angle = wrap(atan2(v.x, v.z) + (pi if the hitter's court tag == 0xA2EDA1E7))`.
  - The result is written to `aim+0x30/+0x34` and mirrored to `+0x38/+0x3C`.
  - `S+0x5A0` is set to FLT_MAX first.
- **Neutral `0x8999A0BF`.** (0, 0).
- **Auto `0x487570E4`.** `fn_8869BEF0(aim, out, &dist, target - S.LocalPosition(0x8E0))`.
  1. It stores `dist = |target - player|` (S+0x5A0 and S+0x5A4).
  2. It asks `fn_8868ED00(ctrl, buf, 30)` for the ball state 30 ticks ahead (M).
  3. If `|aim.target - buf| > 30.0` (`g_ts4_script_constants+0x42C`), then `depth = 1` and
     `angle = -atan2(dx, dz)` of target - player. Otherwise both are 0.
- **Use.** The planner feeds `aim+0x30/+0x34` into `ball+0x430` / `ball+0x364` (input-to-shot s5). Depth and
  width come from the aim tables keyed by template name (`cfg` vectors at file 0x120 / 0x12C,
  shot-to-template s4). The landing-point maths there is G3's / gp4b's scope.
- **Ported in** `ts4_aim_from_stick` / `ts4_aim_auto`. The court-side tag decides the +pi.

## 9. Serve (H unless marked)

### 9.1 Human serve input node (`0x0E0DB124`, `fn_88696020`)

Pointers set in `fn_8865AEB8`: `this+0x20 = S+0x480` (Serve.Classic), `+0x28 = S+0xE80`
(`ServeState.HumanState`), `+0x2C = S+0xEBC` (`ServerState` frame counter), `+0x24 = cfg+0x92C`.
Each frame it increments `S+0xEBC` and clears `Classic.ShotDetected` / `Advanced.ShotDetected`. After
`S+0xEBC > cfg+0x9A8` (**30 frames**) it runs the mode `S+0xE80`:
- **0, waiting** (`fn_88681B80`):
  - A/B/X `Throw<Stroke>` -> mode 1 (classic), `Classic.Throw = 1`, `ServeClass S+0xE88` = 1 Flat / 2 Slice / 3 TopSpin.
  - a right-stick gesture (`fn_88672750`, record `cfg+0x95C` = `{MinPower 0.9, angle 0, tolerance 1.0,
    frames 1}`) -> mode 2 (advanced), `Advanced.Throw = 1`.
  - idle longer than `cfg+0x9AC` (**480 frames**, 8 s) -> mode 3 and `ThrowFlat` (automatic flat serve).
- **1, classic** (`fn_8865AE10`): keeps `Throw<Class> = 1`, `Throw = 1`, `Advanced.Throw = 0`; the
  release of the button sets `Classic.ShotDetected = 1`.
- **2, advanced** (`fn_8826B640`, `fn_88659BB0`): right-stick class per gesture.
- **3, auto**: `ShotDetected = 1`.

The other gesture records (file 0x970..0x9BC, all MinPower 0.9) have angles pi (tol 1.0), pi (0.5),
2.14 (0.5) and -2.14 (0.5); they are listed in `input_map.yaml` (`serve.right_stick_gestures`). The
AI serves through `fn_886825A0`, which writes the same InputState fields from its command block.

### 9.2 Serve controller (`fn_886B29C8`)

- Phase 0: wait for `Classic.Throw` or `Advanced.Throw`. Then `S+0xF9D = !S+0x4E0`,
  `S+0xF9E = S+0x4E0` (Baseline/VolleyServeInit), `IsVolley = ServeAndVolley`, `SwingCategory` =
  `0x1EB396F9` when serve-and-volley else Flat, `this+0x41 = Advanced.Throw`; toss `fn_88662F60`;
  `this+0x30` = toss start frame.
- Phase 1: toss. `this+0x28 = toss frames - PlayerTuning+0x744` (12); `S+0x98` = contact frame.
  `Classic.ShotDetected` (the release) records the release frame (`fn_8865AD50`, `this+0x34 = clock`).
- Phase 2: when `S+0x98 - clock <= PlayerTuning+0x744`, the hit `fn_886B2638`.

### 9.3 Serve hit (`fn_886B2638`) and the serve Request (`fn_886723A8`)

```
released = *(this+0x38)->byte_38 != 0     // sampled before fn_8865AD50
stamp = released ? release_frame : clock
frames = clock + *(this+0x20) - stamp
t = curve(PT+0x60C table, serve animation)(frames)  // Default fallback, then 1 if absent
S+0x66C = t
S+0x544 = GameplayInterface+0x17C = released ? t : 1.0
S+0x670 = clamp((stamp - toss_start) / this+0x28, 0, 1)
if this+0x41 == 0:
    PlayerInfo[slot]+0xC0 = t
    PlayerInfo[slot]+0xBC = grade(t)
-> fn_886B0490 (planner)
fn_886723A8:  IsFlat/IsSlice/IsTopSpin = Classic.ThrowFlat/ThrowSlice/ThrowTopSpin
              p = S+0x670;  IsPowerful = p > 0.8;  IsMedium = !(p < 0.1) && !IsPowerful
              IsClassicServe = Classic.Throw;  IsAdvancedServe = Advanced.Throw (or PS Move)
```
So the classic serve tier comes from **when in the toss the button is released**: before 10 % of the
toss = Finesse, 10..80 % = Medium, after 80 % = Powerful; holding to the end gives Powerful with
manual timing 1.0. The classic grade uses the separate curve sample. At
`0x886B2838` the held and released paths merge after selecting manual timing
in f31. The store to +0x66C still uses f1. For a 12-frame lead and the default
curve a held serve therefore has manual timing 1.0 but curve timing 0.5
(Good). Magnitudes below 0.2 are Excellent, below 0.6 are Good, and the
remaining negative/positive values are TooSoon/TooLate. Advanced serves skip
both slot writes. See `ts4_serve_hit` for this human hit path. The timing table (`cfg+0x78C`, 15 curves keyed by serve animation; values in
`input_map.yaml`) for the default animation `2ce33943` is:
`[10-12: 1 -> 0.5] [12-15: 0.5 -> 0.2] [15-20: 0.2 -> 0] [20-25: 0 -> -0.2] [25-30: -0.2 -> -0.4] [30-40: -0.4 -> -1]`.
The default curve reaches zero timing error 20 frames before contact. The
other 14 animation keys have different centers. The following values are in
game frames, measured backwards from contact.

| Zero-error frame | Animation IDs |
|---:|---|
| 19 | 299064bd, e66c131a, 8f9a54a3, e9533090, 62d37f3f, e807a8af |
| 20 | 2ce33943 (Default) |
| 21 | 3109f82e, fef58f89, 9703c830, be8bace6 |
| 23 | 625a398b |
| 30 | 313594c3 |
| 31 | deb70653 |
| 32 | 5d54c860 |

At `0x886B2638` the controller passes the key at animation state +0x478 to
`0x8826C388`. The lookup scans 16-byte records in order and compares the word
at +12. If it misses, it retries with the CRC of Default. The portable
`ts4_serve_curve_for` preserves first-match order for both lookups. Pass
the resulting keys to `ts4_serve_hit`, or NULL and zero on a double miss.

The six curves centered on 19 have two keys starting at 12. The recovered
`0x881899D8` stops at the first start greater than the input, so frame 12
uses the second key (0.5). Earlier inputs use the zero-width first key
and produce NaN in the host reference. This is a lookup edge case. It has
not been observed in a live serve.

Run `python3 -m unittest discover -s tests -p test_gameplay_ref.py` to
compare frames 0 through 60 for every extracted animation against the
matched lookup and run the shot tree tests.

### 9.4 Serve leaves and the Advanced block

Serve leaf names (crc32 verified): `Serve_TopSpinMedium` b31b5ee0, `Serve_TopSpinPowerful` 17c6bfe3,
`Serve_TopSpinFinesse` ea0cf389, `Serve_SliceMedium` 5f8e74c3, `Serve_SlicePowerful` 72d4edc1,
`Serve_SliceFinesse` 488717d1, `Serve_FlatMedium` 6bbc9a88, `Serve_FlatPowerful` 26eb8042,
`Serve_FlatFinesse` a9bdbd27, `Serve_AdvancedTopSpin` fa212c96, `Serve_AdvancedSlice` c1e2aa62,
`Serve_AdvancedFlat` a010111f.

`Serve.Classic` (S+0x480): Throw, ShotDetected 0x481, ThrowFlat, ThrowSlice, ThrowTopSpin, Flat, Slice,
TopSpin. `Serve.Advanced`: PolarStick 0x488, CartesianStick 0x490, AnimationSpeedFactor 0x498,
SpeedFactor 0x49C, Amplitude 0x4A0, Precision 0x4A4, DebugStickSpeed 0x4A8, ActualMovementWK 0x4B4,
Throw 0x4B5, ShotDetected 0x4B6, ShotFailed 0x4B7; `Serve.IsAdvanced` 0x4C8. The four advanced
factors are HUD/analyser values (`S+0x674..0x67C` `664e6855.{Speed, Amplitude, Precision}`).

## 10. AI (M)

The AI goes through the same PlayerState and tree:
- `PC+0x10 == 0` disables the stick terms (aim and InputNotation are zeroed, gp2 s7).
- The power path takes `min(previous, new)` (s5).
- Stroke and serve inputs come from command blocks such as `fn_886825A0`, or from the command copy of
  `fn_886B5128`. Those blocks are filled by the AI analysers: 24 `ShotComponents` graphs output a
  Flat/TopSpin/Slice/DropShot/Lob mix, and there are `ServeComponents`, `RepositioningComponents` and
  `PositioningComponents` graphs (analyser-graphs.md s6.5).
- The AI stroke choice from that mix is G4's / the AI package's scope. The interface into this package is:
  stroke id in ShotTriggers, Risk, IsPowerful (command byte `C+0x9A`), IsVolley/IsSmash.

## 11. Code constants vs data

| quantity | value | where | kind |
|---|---|---|---|
| trigger level | > 0x80 | `fn_8890DB90` | code |
| shot-button priority | Flat > TopSpin > Slice > Lob | `fn_88679C78` | code |
| tier bool test | > 0.5 | `fn_886872A0` (`lbl_8814B910`) | code |
| power divisor D | 60 (`EngineConfig/@Frequency`) | GameplayInterface.bin root+0, `fn_8869D720` | data |
| power curve | 0..1.25 -> 0..1 (ramp) | `cfg+0x8FC/0x914` | data |
| Risk hold curve | 0..1 -> 0..1 (0..0.9 InstantRocket) | `cfg+0x908/0x920` | data, unused |
| tier edges | 0.15 / 0.70 | graphs Finesse / Medium / Powerful | data |
| swing lead (planner runs) | 12 frames before contact | `cfg+0x8C0` = PT+0x740 | data |
| serve lead | 12 frames | `cfg+0x8C4` = PT+0x744 | data |
| release countdown | 40 frames | `cfg+0x8CC` = PT+0x74C | data |
| serve input delay / auto serve | 30 / 480 frames | `cfg+0x9A8` / `cfg+0x9AC` | data |
| serve tier edges | 0.1 / 0.8 | `g_ts4_script_constants+0x2AC/+0x110`, `fn_886723A8` | code |
| descriptor byte +0x3F (Risky row, power) | > 0.7 (`cfg+0xC74` = Objective8AllAround.533e0737; `cfg+0xC70` not read) | `fn_886B5128 +0xC10` | data |
| Fatality power edge | > 0.15 | `lbl_880D0934`, `fn_88697E98` | code |
| swing reach speeds | 3.5 / 4.5 m/s | `PT+0x1B0/+0x1B4` | data |
| wood arm radius^2 | 225 (15 cm) | `g_ts4_script_constants+0x4EC`, `fn_886D6EB0` | code |
| wood timing edge | abs(t) >= 0.1 | `g_ts4_script_constants+0x2AC/+0x474` | code |
| wood-down x clamp / radius^2 | +-50 / 640000 | `g_ts4_script_constants+0xF0/+0x570/+0x7EC` | code |
| GoodTiming window | abs(t) < 0.3 .. 0.8 by skill | graph `GoodTiming` | data |
| auto-aim distance | 30 (cm) | `g_ts4_script_constants+0x42C` | code |
| stick dead zone | 0.4, radial, rescaled | InputMapper channels; 32767 at `0x880023EC` | data + code |
| LT forced commit | power > 0.2, angle within 0.8727 of pi/2 (4.712 alt) | `g_ts4_script_constants+0x10C/+0xE8/+0x774/+0x778` | code |
| GoToNet zone | abs(z) < 300 | `cfg+0x870` = PT+0x6F0 | data |
| aim mirror | pi | `lbl_880C88DC` | code |

## 12. Open items

G6b status (details in s17): items 2, 3, 4 answered; 1, 5, 6, 8 still open.

1. **State hashes.** `0xAFAF1093`, `0x658B2E11`, `0xF6EB6636`, `0xA1903341`, `0x93E5E96D` are unnamed.
2. **Unnamed fields.** `S+0x424..0x428` (e4e2402d: 707fdc19..888ddb39), `S+0x438` (d3ef3bda), `S+0x5C`
   (d755a588), `S+0x60` (2ffcec37), `S+0xCF8` (02583288), `S+0x4E0` (3eb5a1c7, serve-and-volley
   request), PlayerTuning words baaa713d (12) / 32b6d5c1 (12) / 8946f070 (40), swing category
   `0x1EB396F9`.
3. **Human serve-and-volley writer.** Who sets `S+0x4E0` for a pad player (AI: `fn_886825A0`).
4. **Wood arm radius.** `r28+0x4EC` in `fn_886D6EB0` (object base not identified).
5. **Inside-out geometry.** The exact meaning of the two side tests in `fn_886AE528 +0x78..+0x3B4`, and
   which way the `pi/2` stick window points on screen (depends on the court frame and the `+0x60` flag).
6. **Skill link of the inside-out bonus** in the control graphs, and the consumer of the
   `Settings` list `00236a48` (which control graph runs for which shot).
7. **Risk hold value `S+0xE08`.** No reader found; check the TU1 code patch (`Swing_DLL.xexp`), which is
   not analysed.
8. **InputMapper `+0x18/+0x24` blocks** (gesture tables, probably PS Move) and the root floats 0.55/0.8.
9. **Groundstroke TimingValue (S+0xD08).** *Closed by GE1 (`timing-and-fatigue.md` s1):* no analyser
   computes it; code `fn_8867DF68` maps frames-to-ball through the `SwingTimingSelectionList` curves
   (0 = commit 20 frames before arrival). The early/late asymmetry is in the fault graphs
   (`graphs-decoded.md` s11: late about twice early).
10. **Polar stick angle offset.** ~~The port uses `Angle = atan2(x, y)` (normalised angle + 0.5); confirm
    the +0.5 under Xenia.~~ *Settled (runtime-answers-d R8, C):* retail has no +0.5; the half turn comes from
    the FlipX/FlipY flags, and `Stick_MovePolar.Angle = atan2(-x, -y)`. `ts4_stick_polar` now takes the
    runtime flags and reproduces the orientation step; the earlier port, fed unflipped axes, was off by pi.
    I: no gameplay code rewrites FlipX/FlipY at runtime (only the engine config reader `fn_88628D48`).

## 13. Corrections to earlier notes

| earlier statement | correct |
|---|---|
| `S+0x401` TopSpin, `S+0x402` Slice (input-to-shot s3, s4) | **0x401 = IsSlice, 0x402 = IsTopSpin** (`fn_8868F178` stores; Layoutall) |
| `S+0x470..0x473` are `ShotTriggers` level flags | They are `Buttons.A/B/X/Y`. `ShotTriggers` is the list at S+0x418 |
| `S+0x474..0x477` = Shots release events; `S+0x478..0x47B` = Buttons A/B/X/Y | `PressA..PressY` and `ReleaseA..ReleaseY` |
| `fn_8868F178` reads the `Shots` (release) list | It reads `ShotTriggers` (S+0x418, the level list) |
| aim from `S+0x448/0x44C` "aim stick"; depth = forward component | `Stick_Move`; depth = stick magnitude |
| IsMedium/IsPowerful source `S+0x3A8/0x3A9` "analyser bytes", thresholds unknown | `SwingSelection.Request.Power.RequirePowerful/RequireMedium` = (graph out > 0.5); tiers 0.15 / 0.70 |
| `S+0x405..0x408` cleared then "power tiers" | 0x405 IsPowerful, 0x406 IsMedium, 0x407 IsClassicServe, 0x408 IsAdvancedServe, 0x40A IsWood, 0x40B IsWoodDown |
| `S+0x5D9`/`0x5DA` = copies of command bytes | they are `Context.IsVolley` / `Context.IsSmash`; `S+0x5D8` = `Context.IsServing` |
| G2: power over "frames since the last launch", D unknown, computed by the planner | for a pad player power = **hold frames** (S+0xDFC, counted from the press until release/auto trigger) / **60**; the planner computes it only for PS Move and the AI |
| G2: the planner runs at the button release | it runs **12 frames before contact** (`PlayerTuning+0x740`); the release only stops the charge |
| G2: "the retail Risk button ... is counted (`team+0x3C4`)" | `S+0x3C4` relative to `ReceiverState` is the **Risk hold counter** `S+0xE04`; Risk counts only in statistics/telemetry (`PlayerInfo+0xAC`, `BallInfo+0x89`, shot record) |
| G2: ModeBaseLine has no literal store | `fn_886783B0 +0xA4` (`!IsVolley`) and the movement planner (s6.2) |
| G2: IsClassicServe / IsAdvancedServe written only through data binding | `fn_886723A8` writes them from `Serve.Classic.Throw` / `Serve.Advanced.Throw` |
| G2: IsWoodDown radius `obj+0x7EC` | `g_ts4_script_constants+0x7EC` = 640000 (a code constant) |
| G2: stick "header words" 0x28 / -1 | they are the invert-bool paths (`@InvertPaddle`); the dead zone is radial |
| `fn_886A3440` tests `bb+0x47E` "reaction allowed" (movement-and-ai.md, gp3.md) | S+0x47E is `Buttons.LT`; PS Move synthesises it in `fn_886BD690` |
| G2 s9: serve power is timing-derived through the shot power graphs | serve tier = toss fraction at release (`fn_886723A8`, 0.1 / 0.8) |
| `00236a48` list = reward/coach evaluators (G2b draft) | per-shot control graphs (outputs ControlValues and AimingState) |
| G2/G5: `cfg+0xC6C..0xC74` (0.3/0.4/0.7) are shot-request tier thresholds | they are `Objective8AllAround` fields; only `cfg+0xC74` is read (descriptor byte +0x3F, s5.3); tiers come from the graphs (G6b) |
| G2b s15.5: Fatality = "AI S+0x4E0, human sticky RB + zone, power > 0.15" | Fatality = **not** (AI and S+0x4E0) **and not** (sticky RB and zone) **and** power > 0.15: going to the net blocks the put-away clip (G6b, s17) |
| `S+0x4E0` = human serve-and-volley request | written only by the AI (`fn_886825A0 +0x1F4`); no InputMapper binding, so 0 for a pad player (G6b) |
| wood radius `r28+0x4EC`, base unknown | `r28 = g_ts4_script_constants`, +0x4EC = 225 = 15^2 (G6b) |

## 14. Reproduction

```sh
python3 tools/ts4data/shot_tree.py --selftest
python3 tools/ts4data/shot_tree.py --settings work/disc/core/334e7e0d.bin \
    --expressions work/disc/core/fa94f637.bin --layout work/disc/Layoutall.bin \
    --interface work/disc/core_all/f26cdc20.bin --input-map data/gameplay/input_map.yaml \
    --out data/gameplay/shot_tree.yaml           # also writes data/gameplay/shot_tree.tree
cc -std=c11 -Wall -Wextra -Werror -o /tmp/tss ref/gameplay/test_shot_select.c ref/gameplay/shot_select.c -lm
/tmp/tss && /tmp/tss data/gameplay/shot_tree.tree      # synthetic tests, then every Request combination
TS4_MATCHING_DIR=work/matching-b9 python3 tools/fn_asm.py fn_8868F178 fn_886783B0 fn_886872A0 \
    fn_8869D720 fn_886B0490 fn_8869C010 fn_8869BEF0 fn_8866B8C0 fn_8865ED78 fn_886825A0 \
    fn_886B3CF8 fn_88687528 fn_886723A8 fn_886B2638 fn_88696020 fn_88681B80 fn_886A3440 fn_886BD690 \
    fn_886AE528 fn_8890E358 fn_88662458
python3 work/disc/ppcd.py 886AD380 0x20        # rally+0x68 = clock at launch (fn_886AD278)
grep -n "offset: 0x7c8" data/gameplay/graphs.yaml   # the 27 InsideOut graph inputs (s15.3)
cc -std=c11 -Wall -Wextra -Werror -o /tmp/tsc ref/gameplay/test_swing_category.c ref/gameplay/swing_category.c -lm && /tmp/tsc
TS4_MATCHING_DIR=work/matching-b9 python3 tools/fn_asm.py fn_886B0250 fn_886B01A8 fn_886AFDF8 \
    fn_88697E98 fn_886AC7E0 fn_886DAA48 fn_886B0380 fn_886D6EB0 fn_886B5128   # s17
```

## 15. What RT and LT really do (agent G2b; answers the coordinator and R1 s8)

### 15.1 Short answer

- **RT** = drop-shot modifier. It sets `@Risk`. Risk changes the chosen row only under **Slice**:
  RT + X at the baseline gives `DropShotNormal` (row 32, any tier), RT + X at the net gives
  `DropVolley` (row 18). With A, B or Y it changes **nothing** in the shot: no other tree branch, no
  graph, no ball routine and no timing code reads it. TS4 has no TS3-style risk shot; the
  "harder / riskier" behaviour players describe is the **hold time** (power, s5).
- **LT** = the same `@Risk` bit (so **LT + X is also a drop shot**, an input quirk of the shipped map)
  **plus** the inside-out request: `Buttons.LT` feeds `Context.InsideOutRequested` and, with the left
  stick pushed sideways, forces the movement planner to commit a swing side at once. LT + A/B is not a
  drop shot (Risk is ignored outside Slice), so it acts as inside-out only.
- **RB** = `@Rush` / `@ReqFastRepos` (fast reposition) and `@ReqVolleyRepos`, kept sticky for the
  request (`PC+0x3D`). The sticky bit drives the swing-category condition `GoToNet` (follow the shot to
  the net). On the serve, the serve-and-volley byte `S+0x4E0` selects the volley serve init and
  SwingCategory `0x1EB396F9`.

### 15.2 Every consumer of Risk and of the triggers (H, addresses)

| consumer | what it does with it |
|---|---|
| InputMapper | LT -> `Buttons.LT` 0x47E + `@Risk` 0x4D8 + PRESS `@AskNext`; RT -> `Buttons.RT` 0x47F + `@Risk` + PRESS `@AskPrevious` |
| `fn_88687528`, `fn_8867AEB8` | sticky `PC+0x3C |= Risk`, written back to S+0x4D8 and `IsRisk` (S+0x404) |
| `fn_8868F178` | `IsRisk = Risk`, tree walk |
| shot tree | branches on `IsRisk` only under Slice (nodes 19, 24, 28 baseline; 32 volley) |
| `fn_886B3CF8` | `S+0xE04++` while Risk held -> `S+0xE08` (no reader) |
| `fn_886B0490 +0x5B0`, `+0x9E8` | `IsRisk` -> command byte `C+0x9B` and the shot record (stats); the shot record also takes `InsideOut` (`0x4DAA7349`) |
| `fn_886B5128 +0x48C` | command copy `C+0x9B -> IsRisk` (replay/remote); `+0xA30` command `+0x3C = InsideOut > 0.5` |
| `fn_886865D8` | `PlayerInfo[i]+0xAC = IsRisk` (+0xAD IsPowerful, +0xA4 power) for the HUD/GameplayOutputs |
| `fn_88675840` | `BallInfo+0x89 = IsRisk` (+0x88 IsPowerful) |
| `fn_886900E8` (debug) | DebugConfig copies to GameplayInterface +0x5C/+0x5D |
| `fn_886C0568` (debug) | AskNext/AskPrevious step a debug index |
| `fn_886A3440` | **`Buttons.LT`**: forced swing-profile commit (15.4) |
| `fn_886BD690 +0x494` | **`InsideOutRequested (S+0x5DC) |= Buttons.LT`** every frame (all players; on PS Move it first synthesises `Buttons.LT` itself, `+0x50..+0x114`) |

Reads of byte `0x9B` in `fn_8868E370`/`fn_8868EA30` are DebugConfig print flags, and the 0x98/0x99/0x9B
bytes in `fn_8869F760`/`fn_886A5D38` are `GameplayOutputs.RulesInfo.Service`; none is Risk.

### 15.3 Analyser graph bindings (G3b's question; exact result)

Search of every input port of `data/gameplay/graphs.yaml` by Layoutall offset:
- **No graph input is bound to** `ShotSelection.Request` (S+0x400..0x40B: IsRisk, IsPowerful, ...),
  any `InputState` field (S+0x40C..0x4EF: Risk, Buttons LB/RB/LT/RT, ShotTriggers, Shots, sticks,
  serve inputs) or `ReceiverState.8cbcac9b` (S+0xE04..0xE0B).
- Context inputs start at S+0x4F0 (ShotContext, copied from the ball block) and do not include
  `InsideOutRequested`.
- **`#7e28dbc0.InsideOut` (S+0x7C8, cell 127)** is an input of 27 graphs: indices 188-190, 202-207,
  209-211, 238-240, 243-245, 248-250, 252-254, 271-273. These are the per-shot **control graphs**
  listed by `Settings` `00236a48.8c5e64b4` (cfg+0x150, file 0x28C10; ids FlatFinesse, SliceMedium, ...,
  entry 11 `Risk` -> graph `0x90B9BEFC`), which output `ControlValues` (cells 286..297) and
  `AimingState.Efficiency` / `DeepDeviation`. In graph 188 the term is
  `r68 = InsideOut * curve([0..1 -> 0..0.2])(SkillList link r67)`, added into the sum r114 with the
  other bonuses: an inside-out shot gets a control bonus of up to 0.2 scaled by a skill (by its text,
  `InsideOutMaster` "more powerful inside-out (LT) shots"; the link's skill id is not resolved here).
- The power value S+0xE00 (cell 107) feeds the tier graphs and about 25 aiming/control graphs (s5.3).

So the only trigger effect visible to the graphs is **InsideOut**, set from LT (15.4). Risk reaches
nothing but the tree's Slice branches, statistics and the HUD.

### 15.4 LT and inside-out (H for code, M for the geometric meaning)

1. **Request.** `fn_886BD690` (from `fn_886BF260 +0xF0`, every frame when the match phase matches):
   `S+0x5DC InsideOutRequested |= Buttons.LT`.
2. **Decision.** Aim builder `fn_886AE528 +0x78..+0x3B4`: when `InsideOutRequested` and `InsideOut`
   (S+0x7C8) < 0.5, it projects two positions (`fn_881896F8`, `fn_8865E730`) and tests on which side of a
   reference line each falls. If the two sides differ it sets `InsideOut = 1.0`
   (`g_ts4_script_constants+0`) and keeps the request; otherwise `InsideOut = 0` and the request is
   dropped. I read this as "the ball is on the other side of the body from the natural stroke", i.e.
   a real run-around (M).
   *GE2 transcription (C; replaces GE1's reading of the line set-up):* `P` = the hitter's world
   position (`fn_8865EC70`: LocalPosition mirrored by the own court tag). `B0`, `B1` = the incoming
   shot's hit point and landing target (ball state `(world+0x5C)+0x20`, `+0x100` / `+0x110`; gp4 field
   map), flattened to y = 0. `fn_881896F8` (2-D line intersection, movement-and-ai A.4c) is called
   twice with line 1 = `B0 + t norm(B1 - B0)` (the shot's ground track):
   (a) line 2 = through `P` along `(0, 0, 1)` (constant `lbl_880FC6B0`), so `t2` is the z offset of
   the point `X` where the track crosses `x = P.x`; `X` is mirrored by the **own** court tag and
   `s1 = X'.z < P.z` (P in world coordinates);
   (b) ~~line 2 = through `B0` along `(0, 0, 1)`, degenerate~~. **Corrected (runtime-answers-c R10,
   C):** at `0x886AE704` the scratch slot `r1+0xB0` is overwritten with **S+0xE30** before the second
   call. `fn_886B5128` writes S+0xE30 at launch (`0x886B5F38`) for every player of the team that did
   not hit: the receiver's own position at the moment the incoming shot was launched, mirrored by
   its tag. So `s2` is the same test as `s1`, run through E30 instead of P.
   `InsideOut = (s1 != s2) ? 1.0 : 0.0` and `InsideOutRequested = (s1 != s2)`: **LT counts when the
   ball track's side relative to the player has changed between the incoming launch and now**, i.e.
   the player has run around the ball (the forehand inside-out set-up); handedness is not consulted.
   On the far court the world-space track is evaluated at the mirrored x, so the result is exact only
   for tracks parallel to x: down-the-line run-arounds give 1, but cross-court run-arounds give 0
   (R10 model; I: an original bug, to confirm at runtime before relying on it). Model:
   `mv_inside_out(p_now, p_launch, b0, b1, far)` in `ref/gameplay/movement.c`.
3. **Forced side commit.** Movement planner `fn_886A3440` (called by `fn_886A9E48` and `fn_886B8468`):
   for a human pad player with `Buttons.LT` held, `Stick_MovePolar.Power > 0.2` and the stick angle
   (plus pi on the mirrored court side `0xA2EDA1E7`) within **0.8727 rad (50 deg) of pi/2** (of
   `3 pi/2` = 4.712 when the flag `*(planner+0x2C)+0x60` is set) it immediately runs `fn_886A2E48` with
   swing profile `PlayerTuning+0x1F8` (flags `01 00 00 00`, speed limit 3 m/s, no volley limit). That
   function scores both sides (`ts4_selection_scorer_score_both_sides`, with the stick InputNotation
   choosing the window end) and commits `S+0xBC8` (sample) and `S+0xBD1` (side). Without LT the
   planner goes through its normal profile order (`+0x238/+0x248`, then `+0x218`, `+0x208`, `+0x228`).
   For the AI the same function commits `+0x1F8` whenever `Buttons.LT` is set. Ported as
   `ts4_lt_forced_commit`.
4. **Effects.** `InsideOut` is read by the 27 control graphs (15.3), by the shot record and the
   statistics counters 0x1F/0x20 (`fn_886567A8` from `fn_886AE528 +0x16B0`), and by the remote command
   (`fn_886B5128 +0xA30`). No code reads it to change the stroke row or the template. The stroke
   **side** (forehand/backhand) is fixed by the planner commit in step 3, not by the shot tree.

So the manual's "LT = inside out" is **confirmed** in code, with the side forced in the movement
planner (stroke-side selection), not in the shot tree.

### 15.5 R1 s8 hypotheses 1-5

| # | hypothesis | verdict |
|---|---|---|
| 1 | LT and RT both set `@Risk`; Risk only turns Slice into drop shot / drop volley; LT + X also drops; inside-out reads `Buttons.LT` and forces the stroke side outside the tree | **Confirmed** (H). LT + X = drop shot. Inside-out: `fn_886BD690` (request), `fn_886AE528` (decision), `fn_886A3440` -> `fn_886A2E48` (side commit) |
| 2 | RB = follow-to-net / fast reposition; RB on a serve = serve & volley; LB may be dead | **Partly confirmed.** RB -> `@Rush`, `@ReqFastRepos`, `@ReqVolleyRepos`; the sticky `PC+0x3D` drives the condition `GoToNet` (0x7E522D55: sticky RB and `|player z| < PlayerTuning+0x6F0` = 300) and blocks `Fatality` (0xC78C8F06: false when the AI has `S+0x4E0` set or when sticky RB holds in the same zone; otherwise power > 0.15; corrected by G6b, s17) in the swing-category rule list (`fn_886AFDF8` -> `fn_88697E98`, data at Settings file ~0x2AC00, category `0x1EB396F9`). `ReqVolleyRepos` is also read by the side filter `fn_8869A520 +0x210`. Serve & volley uses `S+0x4E0`; its human writer was not found (AI: `fn_886825A0`). RB's `@ReqFastRepos` 0x4E2 is read by `fn_8868C218` and `fn_8869B928`, `@Rush` 0x4DD by `fn_8865E430`. LB: `@ReqSpeedSwing` 0x4E1 is read by `fn_8868C660` and `fn_886BB0A8`, and the press edges `@OnRaiseReqBaselineRepos`/`@OnRaiseReqVolleyRepos` (0x4E3/0x4E4) by `fn_8866F9F0`; no reader of the level `@ReqBaselineRepos` 0x4DE was found. So LB is not dead in code even though the manual lists it as N/A (M) |
| 3 | Control / Normal / Power = Finesse / Medium / Powerful by hold time | **Confirmed** (H): < 0.1875 s, 0.1875..0.875 s, >= 0.875 s. The rows differ in template speed (gp4b); power also feeds 25 aiming/control graphs. Error growth with timing per tier is in those graphs (G4b) |
| 4 | Late timing penalised more than early | **Confirmed for the serve** (H, s9.3 table). For groundstrokes the control graphs' timing curves are symmetric in `ManualShotTiming` (graph 188); **superseded:** the fault graphs (`graphs-decoded.md` s11, graph 292) punish late about twice as hard as early; TimingValue itself is symmetric in frames (`timing-and-fatigue.md` s1) |
| 5 | Volleys ignore charge | **Confirmed for the row** (H): the volley branch (node 30) has no tier test, so the volley row is the same at any hold time. The charge counter still runs and S+0xE00 still feeds the analysers |

## 16. TU1 differences (H)

`orig/54540859/tu1/files/TitleUpdate.arc` (extracted copy in `work/disc/tu1_arc/`):
- `Settings.bin` (334e7e0d): 286,492 B, sha256 `a4d73994...4737`; 27 bytes differ from the disc. The
  left-stick channel axes change from `LeftX/LeftY` to `AnyX/AnyY` (D-pad movement), and one bool is
  inserted near file 0xAAC (a PlayerTuning field shift). The tree, the power curves and the tier graphs
  are unchanged.
- `GameplayInterface.bin` (f26cdc20) is identical (D = 60).
- `Expressions.bin` (sha256 `1351c0b9...909d`) does not parse with `ts4_analyser.py` ("unexpected
  signature"), so TU1 graph changes were not compared.
- TU1 also ships `Swing_DLL.xexp` (a code patch, not analysed) and a new `Layoutall.bin`.

## 17. Swing-category rule lists and G6b answers

Agent G6b. V = read instruction by instruction in `Swing_DLL.dll` (capstone 5, base 0x88000000).
Data: `data/gameplay/shot_tree.yaml` `swing_category_rules` (same command as s14). Reference model:
`ref/gameplay/swing_category.{h,c}` with `test_swing_category.c` (synthetic).

### 17.1 Who writes SwingCategory (S+0x360) (V)

1. `fn_886B3CF8` (normal request) calls `fn_886B0250(ctrl, 0)`. The autoswing check `fn_886B0380` runs
   the analyser at `ctrl+0x2A0` (volley) or `+0x25C` (baseline), writes `TimingState.0eaa0333`
   (S+0xD10) = `AutoSwingEvaluation` (S+0x7B4 volley / S+0x7B0 baseline) > 0.5, then calls
   `fn_886B0250(ctrl, 1)`.
2. `fn_886B0250` picks the **mode**: Normal for a normal request; otherwise `AutoSwingGood` (baeb910f)
   when S+0xD10 or `SlowDown` (S+0x7CC) > 0.5, else `AutoSwingBad` (3b574c5b).
3. `fn_886B01A8` picks the **class** from the swing class key S+0x35C, which `fn_886872A0` writes:
   Smash; else for volleys TopSpin -> VolleyPower, other -> VolleyStandard; else Slice/DropShot ->
   Slice; else RequireFinesse -> FlatFinesse; else FlatPower.
4. `fn_886AFDF8` walks the list at `PT+0x4D8 + 0x48*mode + 0xC*class` (descriptor {rel, count, cap}).
   Each 0x14-byte row is {Value, AltValue 5d78dedc, Condition 2ce1ada4, SkillId, byte EasyAutoSwing
   5b9470b9, byte e0dcd0b9}. The first row whose condition holds is stored to S+0x360 and the clip
   query runs; on "no clip" (-1) AltValue is tried; the walk stops at the first row whose query
   started a clip. If none does, the last row tried stays in S+0x360.
5. `fn_886AC7E0` (the query) loops `SwingPreferenceLevel` 8, 7, 6, 5, 4, 3 (PT+0x5B0), writes each to
   S+0x380 and calls `fn_886DAA48(animsel, autoswing, frames, flag)`. With autoswing 0 it starts the
   clip (`fn_886CEA10`) and returns 0, or -1. With autoswing 1 it returns the frames until the racket
   event (0 when within `frames`), and the walk sets the autoswing-due flag `PC+0x59C` when that is
   below the limit. Frame pairs (window, limit): 5/8 default, 10/20 inside-out, 15/20 with S+0xBD2
   (PT+0x6D0..0x6E4).

Shipped rows (Normal mode; the AutoSwing lists are similar, see the YAML):

| class | rows in order (Value <- condition) |
|---|---|
| FlatPower, FlatFinesse | Fatality <- Fatality; FlatFollowNet <- GoToNet; FlatPerfect <- IsPerfect; FlatClay <- 693616c3; FlatGoodReach <- de050fd0; FlatBadReach <- 42864090; FlatPower <- None; FlatReturn <- IsFastBall |
| Slice | SliceFollowNet <- GoToNet; SliceClay <- 693616c3; DropShot <- DropShot; SliceGoodReach <- de050fd0; FlatBadReach <- 42864090; Slice <- None; SliceReturn <- IsFastBall |
| VolleyStandard / VolleyPower | VolleyDropShot <- DropShot; VolleyForward <- VolleyForward; VolleyStandard/VolleyPower <- IsGoodVolleyRelease; VolleySpectacular <- VolleySpectacular; VolleyReflex <- None |
| Smash | Smash <- None |

`0x1EB396F9` = crc32("FlatFollowNet") (the category G2b could not name).

### 17.2 Conditions (`fn_88697E98`, V)

| condition | true when |
|---|---|
| None dfa2aff1 | always |
| Fatality c78c8f06 | not (AI and S+0x4E0) and not (sticky RB `PC+0x3D` and `fn_8866B6E0` zone \|z\| < PT+0x6F0 = 300) and S+0xE00 > 0.15 |
| GoToNet 7e522d55 | sticky RB and the zone |
| IsPerfect 07f0df25 | `PerfectShotEvaluation` S+0x7D4 > 0.5 |
| 693616c3 | min(LeftLine.MinSpeed S+0xA5C, RightLine.MinSpeed S+0xABC) > PT+0x1B0 (3.5 m/s) |
| 60d5b606 | the same minimum > PT+0x1B4 (4.5) |
| de050fd0 | minimum > 3.5 and (AI or -0.3 < ManualShotTiming S+0x544 < 0.1) |
| 42864090 | minimum > 4.5 and not in that window |
| BadTiming d00ac582 | TimingValue S+0xD08 > 0.1 |
| 4041760a | S+0x544 > 0.1 and SlowDown < 0.5 (no shipped row uses it) |
| IsFastBall fe98362e | S+0x5DD or S+0x5DF (IsBaselineFastBall acfa7448) |
| DropShot 990377a5 | latched stroke ctx+0x3C == DropShot |
| VolleyForward 7d633a62 | S+0x8E0 + (team mode 2 ? 600 : 450) < 0 and stroke not Slice/DropShot |
| IsGoodVolleyRelease 28d4d485 / IsBadVolleyRelease de102fec | S+0x7B8 > 0.5 / its inverse |
| VolleySpectacular 1de220e2 | S+0x388 |
| InsideOut bd8ea388 | S+0x5DB (IsInsideOut) |
| SkillRequired c42ef3fe | `fn_8868F0D8(SkillId)` |

So a **Fatality (put-away) swing** is played by a human when the shot is not a tap (power > 0.15),
the player is not following to the net with RB inside the central corridor |world z| < 300 cm
(lateral, not distance to the net; corrected by G8, s18.7), the class is FlatPower or FlatFinesse
(not Slice, volley or smash), and a clip of category Fatality matches the other keys at some
preference level. The four unnamed conditions are named in `shot_tree.py` by their tests only.

### 17.3 Answers to s12 and G2b

| item | answer |
|---|---|
| S+0x424..0x427 (e4e2402d) | GoToVolley 707fdc19, GoToBaseline a56afcd0, FreeMove1 fe4df5f2, FreeMove2 6744a448 (crc32 checked); 888ddb39 "SwitchToNext" doubtful |
| other names | AutoSwingEvaluation 533fe6b7 (S+0x7B0), SlowDown dd446c94 (S+0x7CC), PerfectShotEvaluation a0f3af10 (S+0x7D4), MoveToBaseline bde7e956 (S+0x3C0), IsInsideOut (S+0x5DB) |
| S+0x4E0 human writer | none: one writer, the AI `fn_886825A0` at 0x88682794 (= S+0x4DF, command float > f30); no InputMapper binding, so a pad player keeps 0 |
| wood radius `r28+0x4EC` | `r28 = g_ts4_script_constants`; +0x4EC = 225 (15 cm squared). `fn_886D6EB0` checks WoodUpCompliant unless the configuration byte at +0x1F bypasses the lookup. See the late contact gate below |
| cfg+0xC6C..0xC74 | Objective8AllAround fields; see s5.3 |
| 08950daa | `MatchAnalyser.Flammable` (+0xF94): `fn_886BDCC0` 0x886BE0B8..D4 stores 1.0 when team counter +0x30 >= 4; accepted in `names.yaml` |

Still open: the state hashes (s12.1), the inside-out geometry and its skill (s12.5-6), the consumer
of `00236a48`, the InputMapper `+0x18/+0x24` blocks, and the names of the conditions 693616c3,
60d5b606, de050fd0, 42864090, 4041760a.

## 18. Swing modes, automatic swings, special swings and the charge (agent G8)

Grades: **C** = read from code instruction by instruction (`Swing_DLL.dll`, capstone), **D** = read from
disc data (dumps named below), **I** = inferred. Reference model: `ref/gameplay/swing_category.{h,c}`,
G8 section (`sc_request_autoswing_call`, `sc_eval_*`, `sc_fast_ball`, `sc_autoswing_gate`,
`sc_ai_*`, `sc_charge_power`), tests in `test_swing_category.c`. Dumps: `data/gameplay/shot_tree.yaml`
`swing_category_rules` (now with `mode_selection`, `class_selection`, `list_descriptor_pt_offset`),
`data/gameplay/special_swings.yaml`, `data/gameplay/charge_table.yaml`.

### 18.1 The request state machine (`fn_886B3CF8`, C)

| state hash | role | what happens each frame |
|---|---|---|
| `0x93E5E96D` | pre-wait | IsVolley = S+0x5B4 > 0.5 when S+0xBC8 == -1; analysers ctrl+0x328 (volley), +0x3B0 (when ctrl+0x3E) or +0x36C. Goes to AFAF when the button is held (trigger vtbl +0x28), or when a synthesized auto swing holds (18.3) and ctrl+0x38 > 0. Skipped when match mode 2 and the record is Net `0xCAA7531F` |
| `0xAFAF1093` | waiting | on entry: AI or held-and-not-latched -> request `fn_8868F178`, press stamp, latched = 1; S+0xA04 = 5, PC+0x3C/0x3D = 0, IsPrepared = 1, S+0xA00 = 0; anim queries +0x424 (auto) and +0x420. Each frame: sticky bits `fn_88687528`, re-press check, charge, S+0xA00 += CurrentSpeed, miss checks (`fn_88698BA8` -> `0x35649982`, `fn_886A80F0` -> S+0xFB8 = 1). On **release** (vtbl +0x2C): commit (human S+0x544 = TimingValue S+0xD08, PlayerInfo +0xB4 = Good; AI S+0x3F4 = Good, S+0x3FC = 1), `fn_8890E988(ctrl+0x438)`, -> F6EB. Otherwise **human only**: if `fn_8866B5B8` and `fn_886B0380` (autoswing walk started a clip) -> 658B. The AI waits here for its release |
| `0xF6EB6636` | committed early | re-press check; charge if not committed; when no clip plays ((pctx+0x84)+0x14 == 0): `fn_886872A0`, then `fn_886B0250(ctrl, 0)` (**Normal** walk); a started clip -> 658B |
| `0x658B2E11` | swing clip running | no clip -> A190. At the 12-frame trigger (vtbl +0x34: contact frame S+0x98 - clock <= PT+0x740 = 12) a human who has not released is committed with the current TimingValue; then `fn_886783B0`, the planner `fn_886B0490`, -> A190. Before that, a human release commits. Charge counts until the commit |
| `0xA1903341` | running swing finished | also reached without planning if the clip disappears |
| `0x35649982` | miss / abort | |

**Human running clip, decision order.** The state change alone cannot prove
that a shot was planned. The branch at `0x886B4524` checks the clip before
testing the contact frame. In the table, "early release" means the release
trigger fired before the contact window and the shot was still uncommitted.

| First condition met | Timing write | Calls and state |
|---|---|---|
| Clip absent | None | Finish without the planner. Run the uncommitted tail if eligible. |
| Contact due, even if released this frame | If uncommitted, copy current TimingValue to +0x544 and set Good | Copy shot state at `0x886B45D4`, invoke planner at `0x886B45DC`, finish |
| Early release | Call `0x8866B738` first, then copy the existing TimingValue and set Good | Remain running. The later contact trigger preserves the committed value. |
| Otherwise | None | Remain running and run the uncommitted tail if eligible. |

The tail at `0x886B4684` tests the commit flag **after** those decisions.
For an uncommitted human, the latch gates the +0x3BC counter and the Risk
level independently gates +0x3C4. The tail calls `0x886872A0` then copies
shot state. These counter writes are separate from the power read earlier
in the update. Use `ts4_running_swing_step` for this branch instead of
also advancing `ts4_charge_update` on the same frame. The caller supplies
the current TimingValue and button stamps. The reference updates the
release offset directly and reports when to call the external planner.

**Button stamps.** `0x88679C78` records the match clock on press and release
edges, retaining each previous stamp when there is no edge. Both sets use
A, B, X, Y order. `0x8866B8C0` uses the first *held* button to select the
press stamp at latch +0x1C..+0x28. `0x8866B738` uses the *latched shot ID*
at +0x18 to select the release stamp at +0x2C..+0x38. For each, subtract
the last launch frame at team+0x24 → +0x68 as a signed 32-bit difference.
The results go to S+0xCF8 and S+0xCFC respectively, clearing +0x6F0 or
+0x6F1. An unknown human shot leaves the release offset unchanged. The
non-human release branch at `0x8866B8A0` zeroes +0xCF8 and clears +0x6F1.

The waiting branch stores timing before calling the release helper
(`0x886B3F28`, `0x886B3F58`). The running branch calls the helper
first (`0x886B462C`, `0x886B4654`). Neither call writes TimingValue
(+0xD08), so early release locks the current sample without calculating
a new grade from the release frame.

`test_running_swing.c` compares the trigger with the matched
`0x88662458` code for 25 lead settings and 143 frame values per setting,
then tests early release, simultaneous release, clip loss and repeat calls.

### 18.2 Which mode a swing uses (C)

`fn_886B0250(ctrl, autoswing)` returns without a walk at the end of the point (match state
`0x85E3E155`), with S+0xFBC `BehaviorTransitionState.EOP` set, or when (pctx+0x48)+0x78->[0] == 2 and the
incoming shot record is `0x280AE84D` (meaning I). Otherwise:

| who / input | walk | mode |
|---|---|---|
| human, released before any clip started | F6EB, `fn_886B0250(ctrl, 0)` | **Normal** (PT+0x4D8) |
| human, button still held (or synthesized auto swing), gate `fn_8866B5B8` open | AFAF, `fn_886B0380` -> `fn_886B0250(ctrl, 1)` | **AutoSwingGood** (PT+0x520) when S+0xD10 or SlowDown S+0x7CC > 0.5, else **AutoSwingBad** (PT+0x568) |
| AI | its release `fn_886AE0E8` (18.5), then F6EB | always **Normal** |

S+0xD10 = (volley ? AutoVolleySwing S+0x7B4 : AutoSwing S+0x7B0) > 0.5, written by `fn_886B0380`.
SlowDown S+0x7CC = 1.0 is written only by `fn_88699300` at planner state 19 (Reach, with S+0xFB7 = 1) and
reset by Planner_Reset `fn_886BA768`.

The autoswing gate `fn_8866B5B8` is open when any holds: TimingValue S+0xD08 > PT+0x5C0 = -1 (under 40
frames to the ball); the prediction snapshot pred+0x5E0 (I: the ball just after its second bounce) is in
front of the player's local x; Context IsSmash, IsVolley, S+0x5DD, S+0x5DE or S+0x5DF.

The class list (`fn_886B01A8`, by S+0x35C from `fn_886872A0`):

| class | key | list offset | written when |
|---|---|---|---|
| FlatPower | `0xDDDE0AE8` | +0x00 | default (Flat, **TopSpin and Lob groundstrokes**) |
| FlatFinesse | `0xB0043514` | +0x0C | RequireFinesse (power < 0.15) |
| Slice | `0xFC6F57A1` | +0x18 | Slice or DropShot |
| VolleyStandard | `0xB70A03F3` | +0x24 | volley, not TopSpin |
| VolleyPower | `0xBFB9D8C0` | +0x30 | volley TopSpin |
| Smash | `0x7EB30F90` | +0x3C | IsSmash |

An unknown key returns 0 (no walk). Because FlatFinesse means power < 0.15 and the Fatality condition needs
power > 0.15, **the Fatality row of FlatFinesse is dead** in every mode.

### 18.3 The walk, the evaluations and the 12-frame commit (C + D)

`fn_886AFDF8` tests AI reaction before starting the clip search. Frames
since the opponent's launch must be **strictly greater** than both one
and the AI record's +0x1C0 SwingReactionTime. A human skips only that
test. Both players then need `fn_8866D930` to pass. LetIn and LetOut
block the search through the deadline frame. Receiver movement states
17 and 18 block it regardless of the let timer. Failure skips the row
loop and resets ctrl+0x40 before the common tail below.

Then for each row whose condition holds it writes
S+0x360 = Value, S+0x368/0x36C (ProStyle/Surface) = None, and queries:

* **immediate** `fn_886AC7E0(pctx, 0, 3)` when already autoswung (ctrl+0x59C), or latched (ctrl+0x58D)
  and the row has EasyAutoSwing, or SlowDown > 0.5, or in any Normal walk: a fitting clip starts now;
* **deferred** `fn_886AC7E0(pctx, 1, window)` otherwise in an autoswing walk: returns the frames until
  the best clip's racket event and starts it only when <= window. Window/limit 5/8, 10/20 inside-out,
  15/20 with S+0xBD2 (PT+0x6D0..0x6E4).

A -1 with an AltValue tries the alt. The walk stops at the first started clip. After the loop: deferred
result below the limit -> ctrl+0x59C = 1 (so the next frame queries immediately); any result >= 0 ->
ctrl+0x40 = 0. Otherwise the signed test at 0x886B015C..0x886B0184
increments ctrl+0x40 when TimingBaseFrame S+0xD04 is **below 30**.
At 30 or above an unsuccessful search preserves the count. A blocked
walk reaches the same tail after resetting the counter, so it finishes
at one below 30 and zero otherwise.

Use `sc_walk_step` for consecutive calls and `sc_walk` for the row loop
alone. `python3 tools/check_swing_walk.py` checks 6,912 combinations against
the original reaction check, Receiver registry search, let timer and tail
using Unicorn 2 and the local Swing image. The harness supplies clip
availability between the entry and tail. It does not replay clip fitting.

The inside-out window takes priority over +0xBD2 when both bits are set.
The preference loop at `0x886AC7E0` rejects end-of-point phase 0x85E3E155
or a nonzero S+0xFBC before calling the clip finder. A gate rejection
returns -1, so the outer walk can still select an alternate category.
Each attempted preference is written to S+0x380. If no clip starts, that
field retains the last attempted level, even if a previous level gave a
better deferred result. A zero result clears the byte at player+0x80 → +0x8C
and in doubles also clears the partner's corresponding byte. Positive
results do not clear either byte.

Run `python3 tools/check_clip_queries.py` with Unicorn 2 and the local
Swing image. It compares the original category and preference loops for
two unconditional rows, three levels and eight scripted clip-result maps
across 1,024 flag combinations. The test checks the complete query sequence
and final flags. It supplies the result of `0x886DAA48` and does not test
the row condition evaluator or physical clip fit.

**Animation layer selection.** Swing 0x886C48C8 searches newest first
for a nonzero weight and an inclusive time window. At 0x886C66C0 a
clear owner flag +0x55 lets the newest layer with contact ID other than
0xFFFF override an older result, even outside its time window. The
gatherer at 0x886D5028 clears the key, segment and box vectors and
visits layers newest first through the selected pointer, inclusive.

The selected curve's weight at +0x50 overrides the default unless its
sign bit is set (including negative zero). No selection also uses the
default. The Xbox compiler matches all 120 bytes of 0x886C7C28 using
`swing_layer_weight.c`. The separate time-window helper in
`swing_layer_window_ctx.c` supplies compiler context only.
For Idle (0x7C161A2B), 0x886C7DD8 tests the sign of
`(delay + 20) - (end - now)`. Equality does not trigger it.
The 160-byte Idle test matches in `src/xbox360/swing_idle_window.c`.
Writing the threshold as 20.0f preserves operand order in the Xbox
compiler. The time-window helper remains link context only.

**Receiver setup (0x886A4978).** The point setup routine at 0x886A4AE0
calls this for each receiving role. State +0xFA5 takes the input byte
unchanged, and +0xFBA takes its logical inverse. Both writes precede the
range callback (0x8869FCF0), player update (0x8869D8D0) and timing update
(0x88661B60). All three run even with a nonzero input byte.

After the timing update at 0x886A49C0, the caller requires a zero input
byte, local X (state +0x8E0) above −800 and a value at +0xC6C strictly
outside [−200, 200]. The Idle test takes the frame delay at +0xCF0.
On success, for Left (0xDA554856), a positive crossing sets +0xFC0
and clears +0xFC1. A negative crossing reverses the pair. Other side
values reverse this mapping. The actor word +0x3BC becomes 40.
Failed gates leave these three fields alone. This does not identify the
downstream action or the units of +0xC6C.

Run `python3 tools/check_receiver_idle.py` with the Xbox compiler and
local Swing image to compare the linked receiver draft with the original.
The first replay supplies the three setup services, changes the contact delay
during the timing call, and executes the original Idle and layer routines
on both sides. It checks service arguments, call order, flags at each
call, Idle query arguments, and final actor and player state. A second replay
executes the timing update on synthetic ball predictions (see
[timing and fatigue](timing-and-fatigue.md)). The draft
still differs at four instructions starting at +0x150. Reproduce with
`python3 tools/fn_check_ltcg.py src/xbox360/drafts/receiver_idle_886A4978.c fn_886A4978=0x886A4978 --flags /Oc --context src/xbox360/pp1_pool_primer.c`.

Run `python3 tools/check_layer_selection.py` with the local Swing image.
It checks the selected index, weight, Idle test, cleared vectors and
order of calls to 0x886D4978. The harness records each visit without
executing the event generator. A separate replay starts at 0x886A49C4
with the upstream timing values supplied and checks both flags and
the actor word. It skips the walk when no layer is
selected, since the original walk assumes a valid index.

**Player motion before the grid query.** Swing 0x886D7D08 compares the
current frame (owner → +0x14 → +0x3FC) with the cached frame at +0x3C.
On a change it records the frame, gathers layer keys (0x886D5028),
samples motion (0x886CECE0) and builds endpoint bounds (0x886C9688).
The clip contact cache is separate.

The sampling step caps the layer index at the last available layer.
0x886CB970 intersects the key time range with the layer's sample times.
A single shared instant qualifies. Empty tracks or disjoint ranges
cause the last key to replace the rejected key, and the replacement is
tested at the same position. This can change the order of tied candidates.

For nonnegative sorted times, 0x886C6920 finds the first sample at or
after each endpoint and interpolates from its predecessor. XYZ uses point
indices offset by eight, capped at 62 and 63 respectively. W uses the
fractional sample index without that offset or cap. The caller adds the
player position to XYZ and the current frame to W. It maps the clipped
times back into the original key range before computing the grid bounds.

Run `python3 tools/check_motion_keys.py` with the local Swing image.
The harness supplies gathered keys and preallocated storage. It checks
unchanged-frame skips in the original code and compares the C function
`sc_motion_keys` on changed frames against the key records, both world
endpoints and all box coordinates. It covers layers with zero samples
but requires at least one layer. It does not test the layer gatherer.

**Spatial candidate collection.** Swing 0x886D9958 selects a 10-frame
horizon for mode 0x2994504E and 40 otherwise. At 0x886C9228 the clock is
signed. A key starting after the cutoff is skipped before applying any
margin. The remaining key boxes expand in X, Y, Z and time, with the
upper time bound capped at the cutoff. The grid at 0x886C4190 requires
overlap on all four axes, including touching boundaries.

The first 256 spatial hits per key consume the entire budget, even if
the transition gate rejects every one. Repeated IDs can consume multiple
positions. The output order is key, then channel ID list order, then
ascending slot within each half-open range. This matters because the
ranking step replaces equal scores with the later pair.

Run `python3 tools/check_clip_grid.py` with the local Swing image. It
compares ordered key/slot pairs from the horizon branch through the
original grid search, transition predicate and preallocated vector writes.
The portable routine takes ranges resolved from IDs and processes one key
at a time. The replay supplies the mode result and skips allocation growth.

**Transition gate before contact scoring.** Swing 0x886C9228 calls
0x886C5A08 for each spatial hit before appending the key and slot pair.
The entry bytes +0x14 and +0x15 select the actor and source event. With
actor→+0x6C byte +0x2C set, two source indices have special behavior.

* Event 0 with a +0x34 link takes both the matrix row (+0x22) and event
  count (+0x74) from the linked animation. The event becomes the larger
  of 1 and count minus one. Without the link it keeps the original pair.
* Event 1 uses the next actor's animation row and the halfword at mode
  +0x2A. Other events keep the original row and index.

A missing cell (−1) or a tag other than Allow (0x575896F4) rejects the
pair. Exact source and destination matches always qualify under Allow.
Rule source 5 additionally accepts 0→0 and 1→1, source 6 accepts 0→0
and 1→0, and source 7 accepts 2→0 and 3→0. These extra cases ignore
the rule destination byte. The requested destination is a full halfword.

Run `python3 tools/check_clip_transition.py` with the local Swing image.
It replays the entire gate with three distinct animation rows, only one
populated at a time, and checks the resolved C predicate. It does not
test which grid boxes intersect.

**Choosing the contact search.** In Swing 0x88267A48 and 0x88267F00 the
key and slot each reference a range table. A missing offset (-1) on
either side selects the untrimmed search. Otherwise the key byte at
+0x16 and slot halfword at +0x0A select 16-byte rows. The key's range
at +4 is mapped from its row's first pair into its second pair. The
mapped range and the slot's second pair must overlap (touching counts).
The slot's first value must also be at most the original key range end.
Failure rejects the candidate without falling back. Each segment is
cropped to its own normalized overlap before the timing test.

The W offset window starts at max(0, A.start − B.end) and ends at
min(offset duration, A.end − B.start). An inverted window rejects the
candidate. Durations below 0.1 skip offset interpolation. A nonzero byte
at owner+0x554 swaps and negates the Z limits only. The playback base
comes from the original offset start, before subtracting it from the end.

Run `python3 tools/check_clip_candidate.py` with the local Swing image.
It replays both callers including the range helpers, contact searches
and winner writes on synthetic tables. It compares the result record and
winning score lanes against `sc_fit_candidate` followed by `sc_rank_clips`.
The C entry point takes already resolved rows. The checker exercises the
original pointer lookups and uses the sweep interpreter described below.

**Contact search on trimmed segments.** Swing 0x88267A48 calls 0x886C5610
to minimize squared XYZ separation. Its counterpart 0x88267F00 calls
0x886C54C8 to maximize time on segment A. Both sample offsets from the
first offset through 15/16 of the range by repeated addition. At each
offset they solve for a shared segment fraction where A and shifted B
agree in W (time). Fractions 0 and 1 qualify. X and Z separation must
fall strictly inside every lane's limits. Y affects distance only.

Ties keep the later sample. The latest-time search starts at zero, so
negative times alone produce a hit with zero score, fraction and offset.
On a miss only the minimum-error search writes its score (FLT_MAX).
The caller uses the same fraction for both intervals and the W offset
for playback. The untrimmed path uses separate routines.

Run `python3 tools/check_clip_sweep.py` with Unicorn 2 and the local Swing
image. It compares the hit flag, scores, segment fraction and W offset
for 256 synthetic cases per mode. The interpreter supplies ones for the
zero-source unpack and models reciprocal estimates with division. Inputs
use power-of-two time differences. This checks behavior, not hardware
rounding or compiled byte identity.

**Untrimmed contact search.** Swing 0x886C8C68 (minimum error) and
0x886C8878 (latest time) also try 16 offsets. They align both segments
to the later start and earlier end, raising the end to the start if
necessary. A duration below 0.1 leaves that segment unchanged. Both
endpoints outside the same X or Z boundary reject the sample. Otherwise
the routines compute entry and exit fractions separately for each lane.
There is no additional rejection when entry exceeds exit.

* Minimum error uses the closest horizontal approach between the clipped
  endpoints. Y has no weight. Equal scores keep the last sample.
* Latest time requires a positive exit time and keeps the first tie.
  The score is the clipped exit time, but the saved contact point applies
  the exit fraction again between the clipped endpoints. For example,
  a time span of 0 to 8 clipped to 0 to 6 scores 6 and saves 4.5.
* The two blend fractions independently normalize the saved time against
  A and the offset-adjusted B. A zero duration uses a divisor of one.
  Misses leave all three returned quantities untouched.

The same sweep checker compares 512 additional untrimmed cases, including
the 4.5 example and offset ties. It skips the register save/restore helpers
and compares all score lanes and the W components consumed by each caller.
The C reference preserves separate multiply and add rounding for the
horizontal dot products even with compiler contraction enabled.

**Ranking after geometric evaluation.** At `0x886D9958` the search clears the
channel's valid byte and collects candidate pairs. Channel +0x20 selects the
comparator. Do not infer it from the immediate or automatic channel number.

| Mode | Initial four lanes | Replacement test |
|---|---|---|
| 0 | FLT_MAX | Every new lane is at most the saved lane (0x88267DE0) |
| 1 | -FLT_MAX | Every new lane is at least the saved lane (0x88268298) |
| Other | No evaluation | No winner |

Only accepted candidates compete. The tests use the all-true bit of CR6
after a vector compare. Ties replace the previous pair. If the lanes
disagree, the earlier pair survives even if the sum of the new scores
is better. The scalar positional cost in `as_fit_best` alone therefore
cannot reproduce this decision.

The winning record receives two 16-bit indices, two parameters, a playback
frame and a valid byte. When the two segment ranges were trimmed, each
parameter is clamped to [0,1] and interpolated within its own retained
interval. Otherwise the parameters pass through. The playback frame is
the sum of the W lanes of the key vector and the returned offset vector.

`python3 tools/check_clip_ranking.py` compares `sc_rank_clips` with the
final decision blocks of both evaluators. The harness uses Unicorn for
scalar instructions and the repository's VMX128 interpreter for vector
instructions. It covers all 81 combinations of lower, equal and higher
values in four lanes, both modes, acceptance of neither, either or both
candidates, and raw or trimmed parameters. It supplies the geometric
results and does not verify how those scores or intervals were computed.

**Event time versus playback frame.** The dispatch in `0x886DAA48`
first checks animation state +0x3B5. Only when enabled does it call
`0x886D9958`. It selects channel 0 for immediate play or 1 for autoswing
and rejects an invalid entry (entry +0x1C clear). For channel 1 the key
index (+0x0C) selects a 24-byte record. The code interpolates its +0x0C
and +0x10 floats with entry +0x10, then subtracts host +0x48. The window
comparison uses this **float**. The return on deferral uses the truncated
integer. Thus 5.2 frames against a five-frame window returns 5 without
starting. This sets the default due latch (5 < 8), making the next eligible
walk immediate. A separate suppression argument prevents selection even in
the window. The preference loop passes zero for that argument.

The standalone sampler at `0x886C5998` uses the same calculation for
either channel. It reads the key and first blend directly, without
checking the valid flag or clamping the fraction. It ignores the slot,
second blend, and playback frame. `sc_clip_event_delay` takes the resolved
key values. For example a key spanning 1 to 21 at blend 1.25 and base 6
gives a delay of 20, even though the key ends at 21.

Run `python3 tools/check_clip_delay.py` with the local Swing image and Xbox
compiler. The checker compares the raw single-precision result from the
original sampler, the separately compiled Xbox draft and the portable
function. On channel 1 it also executes the inline calculation through
the subtraction, stopping before integer conversion at 0x886DAB0C.
The Xbox draft still differs in six instructions. This check does not
grant matching credit.

On selection, `0x886CEA10` truncates entry +0x18 to a playback frame.
It subtracts one on equality with state +0x404, then tests the resulting
frame against +0x400 and subtracts one again on equality. This is ordered,
not a loop. For a truncated frame of 9, history (9, 8) publishes 7 while
(8, 9) publishes 8. The routine sets the host dirty byte and frame, maps
the +0x0E slot index through 12-byte records, writes state +0x448 and calls
the flag resolver. On return a nonnegative slot selects the +0x48/+0x4C
angle limits of a 140-byte clip record for state +0x44C/+0x450.

`sc_clip_decide` models these decisions and writes. Supply the selected
slot's qualifier row and the animation state's bindings to reproduce
`0x886CE700` before the angle writes. A binding's column picks a 32-bit
word. The least significant set bit indexes that column's key array.
A zero word writes zero. Skipping playback leaves the bindings untouched.

The resolver clears the validity byte at +0x440 before testing the mode
word. For a nonzero word, each mask must match in full. The first match
wins and sets validity. The mapping is not in sequential byte order.

| Mask in resolver owner | Set | Clear |
|---|---|---|
| +0x98 | +0x441 | +0x442, +0x443 |
| +0x9C | +0x443 | +0x441, +0x442 |
| +0xA0 | +0x442 | +0x441, +0x443 |

With a zero word or no matching mask, +0x441..+0x443 keep their previous
values. Read +0x440 before interpreting them.

Run `python3 tools/check_clip_decision.py` with Unicorn 2 and the local image.
It compares 4,608 dispatch cases plus 1,536 forced starts against the
original dispatch, publisher and flag resolver. The latter sweep crosses
three binding counts, 16 mode words and all 32 bit positions. Synthetic
bindings and rows stand in for data loaded at runtime. The checker
intercepts candidate search at 0x886D9958. It does not establish ranking,
physical fit or which gameplay field each shipped binding targets.

Every shipped Fatality row is row 0 with EasyAutoSwing = 1, so a held button always queries Fatality
immediately.

**Evaluations** (Expressions.bin, D; S+0xCF0 = frames from the opponent's launch to the ball reaching the
player, S+0xCF4 = depth cm, both filled at the opponent's launch by `fn_88661B60`, C):

| graph | output | formula |
|---|---|---|
| 179 AutoSwing | S+0x7B0 | [CF0 >= 60] x [min(#887fab7d at S+0xB34/0xB68) < 5] (second input I: reachable-segment speed) |
| 174 AutoVolleySwing | S+0x7B4 | [CF0 >= curve(Hand): 60 at <= 0.2, 40 at 0.8, 25 at 1] |
| 173 GoodVolleySwing | S+0x7B8 | lerp([t < 0.2], 1, curve5(curve3(CF0: 30..60 -> 0..1) + 0.8 Hand)) (IsGoodVolleyRelease) |
| 175 | S+0x7BC | [CF0 < 40] x [CF4 < lerp(175, 250, Hand)] |
| 176 | S+0x7C0 | [CF4 < lerp(150, 400, Hand)] |
| 177 | S+0x7C4 | [CF4 < lerp(200, 400, Return)] |
| 168 PerfectShot | S+0x7D4 | 1 when -0.1 <= ManualShotTiming < 0.1 |

So **AutoSwingGood** means a slow incoming ball (>= 1 s of flight for a groundstroke) that the player can
reach slowly; anything faster or a stretch uses **AutoSwingBad**.

**Fast-ball flags** (Planner_Reset `fn_886BA768`, C; cleared by `fn_8866C248` and `fn_886BDCC0`): from
the sample nearest the player (`fn_886600E0`), with sample y < 240: return of serve -> S+0x5DD when
frames < 65 (PT+0x110) and |dz| < 300 (PT+0x124); player nearer the net than |S+0xB00| -> S+0x5DE,
< 35 (PT+0x114) and < 200 (PT+0x128); otherwise S+0x5DF, < 50 (PT+0x118) and < 250 (PT+0x12C). An extra
exclusion involves the Volley candidate type.

**Synthesized auto swing** (state 93E5, C): with no button, the request still enters AFAF when ctrl+0x38 > 0
and (S+0x5DD and S+0x7C4 > 0.5) or (S+0x5DF and S+0x7C0 > 0.5) or (IsVolley and S+0x5DE and team mode != 2
and S+0x7BC > 0.5). It raises the Flat (`0xF578057A`) ShotTriggers entries; latched stays 0, so the charge
stays 0 and the shot is **Flat Finesse** or **FlatVolley**. *Settled (runtime-answers-b R20, C):* ctrl+0x38 is
the **frames-in-state counter** of the request state machine (record at ctrl+0x2C, frames at +0xC): the tick
`fn_886BF260` zeroes it on each transition (`0x886BF2F4`) and adds 1 on each later frame (`0x886BF308..0x886BF314`),
and stroke start `fn_886BCE88` zeroes it (`0x886BD46C`). So the `ctrl+0x38 > 0` gate at `0x886B4244` only means
"not on the first frame of the state", and it applies to the pressed request as well as the synthesized one.
The three no-press cases (fast return of serve, fast baseline ball, fast volley in non-team-mode-2) and their
thresholds are in runtime-answers-b R24.

**The 12-frame auto-commit** (C): when the button is **still held** at 12 frames before contact (PT+0x740;
serve PT+0x744 = 12) the swing is committed with the current TimingValue, which is the "perfect" timing
point; the charge stops there. When the button was **never pressed** there is no request unless the
synthesized auto swing above fires; the AI's own trigger `fn_88662510` uses the same 12 frames.

### 18.4 What each mode does to the shot (C + D)

The mode only chooses the rule list. The lists differ in which categories they offer (see
`swing_category_rules`), and the chosen category reaches the shot only through the **link ports** of the
analyser graphs, which read the playing clip's qualifier tag (`charge_table.yaml category_effects`,
median ratings, ground cross-court, PF / km/h / P(error) / aim efficiency / deep deviation):

| link | effect at timing 0 | effect when late (+0.45) |
|---|---|---|
| Fatality (graphs 17, 205, 206, 238, 239, 243, 244, 248, 249, 292) | FlatMedium PF 0.822 -> 0.85 (125.1 -> 126.6 km/h); FlatPower 0.761 -> 0.80 (128.5 -> 131.7); TopSpinPower 0.82 -> 0.90 | PF fixed at 0.85 / 0.80 / 0.90 (FlatMedium 115.1 -> 126.6 km/h); FlatPower aim 0.6 -> 0.8, deep deviation 105 -> 15 cm: **removes the late penalty** |
| FlatGoodReach #0698037d (44 graphs) | FlatPower PF 0.725, aim 0.8 | FlatPower PF 0.68, P(error) 0.359, aim 0.4, deviation 200 |
| VolleyReflex #f2885ba2 | VolleyStandard aim 0.8 -> 0.6 | VolleyPower PF 0.574, P(error) 0.297, aim 0.2 |
| SlowDown S+0x7CC | SlicePower PF 0.791 -> 0.822; Lob 0.188 -> 0.137 | aim +0.05 |
| MoveToNet #4daa7349 | none measured | none measured |

Timing value: Normal commits at the release; AutoSwing commits at the 12-frame point or release,
whichever is first. Power: the charge stops at the commit (18.6). Error and aim: only through the links
above and the timing value.

### 18.5 The AI (C + D)

The AI trigger vtbl +0x2C `fn_886AE0E8`: S+0x368/0x36C = None, reaction gate, then:

1. if aitrig+0xA8 (= S+0x3F0 > 0.5, set in vtbl +0x18 `fn_8867E838` from difficulty graph g50
   #6b696700: graph 139 const 1 at difficulty levels 3-5, graph 140 const 0 at levels 0-2, all 9 styles,
   D): S+0x360 = Fatality and an immediate query; a started clip is the release;
2. else probe with `fn_886AC928` and release when the minimum frames are in [0, PT+0x6F4 = 18)
   (+10 with S+0xBD2; 20 for fast balls): fast ball FlatReturn, SliceReturn; S+0x5DE VolleyStandard,
   VolleyReflex, VolleyPower; by the committed sample type: Smash -> Smash; Baseline `0x0F6FB110` ->
   Slice, FlatPower, FlatTooLate, FlatGoodReach, FlatBadReach; Volley `0x71198650` -> the volley set.

The held slot `ts4_mark_table_entries_88662648` raises Flat when S+0xBC8 != -1. When S+0x360 == Fatality,
`fn_88694030` zeroes the behaviour-list entries flagged #ee04af9f (2836a60f, 4bb34bbb PlayLob, 83642a90,
4b48ac3e and others), so an AI that is putting the ball away does not draw a lob.

### 18.6 The charge, press to launch (C + D)

* **Counting.** S+0xDFC += 1 per frame from the press while latched (AI always) in AFAF, F6EB and 658B,
  until the commit (release or the 12-frame auto-commit). S+0xE04 counts only while Risk is held.
* **Re-press.** Any face button while committed with ctrl+0x59D set and ctrl+0x59E clear calls
  `fn_88698538`, which zeroes FrameCount and Value: the charge restarts.
* **Power.** `fn_8869D720`: S+0xE00 = curve cfg+0x8FC (S+0xDFC / 60) = min(frames / 60, 1.25) / 1.25,
  full at 75 frames. Past 75 frames nothing more happens: no overcharge penalty in code.
* **InstantRocket** picks cfg+0x914 (same keys, no effect) and cfg+0x920 for the Risk value S+0xE08
  (unused). Its only live effect is graph 248 (FlatPower), which lerps two charge curves by
  skill[InstantRocket]: about +0.03..0.04 PF.
* **Tier.** < 0.15 Finesse (frames 0-11), < 0.7 Medium (12-52), Powerful (53+). If the ball arrives before
  the wanted tier, the 12-frame commit freezes the power where it is: a press later than about 65 frames
  before contact cannot reach Powerful, and later than about 24 frames cannot leave Finesse.
* **PowerfulFactor and speed.** The tier picks the template row; the class power graph (FlatFinesse 238,
  FlatMedium 243, FlatPower 248; `retune_baseline.CLASSES`) gives PF, which drives the template launch
  speed. Within Medium the PF does not depend on charge; within Powerful it rises with charge.
* **HUD** (`fn_886865D8`, C): per-player block GameplayInterface +0x104 + slot x 0x140 + 0x90: +0xA4 = raw
  charge S+0xE00 (shown continuously), +0xA8 = PF S+0x778, +0xAC IsRisk, +0xAD IsPowerful (set only at
  the planner), +0xA0 stroke id, +0x9C S+0xE60, +0xC8 S+0x674. Timing grade: v = curve(stroke and tier
  table at (ctx+0x6C)+0xB1C; serve +0xB10)(ManualShotTiming); |v| < 0.25 Excellent `0x20E63862`,
  < 0.75 Good, v < 0 `0x7A6A58AF` (too early, I), else TooLate `0x466A207E`. *Meter states (runtime-answers-d
  R23, C):* the HUD widget `fn_889097A8` uses the same tier edges as code constants (0.15 at `0x880D0934`, 0.7
  at `0x880D0938`). 0 < charge < 0.15 plays ControlShot_FadeIn/Loop; 0.15..0.7 shows no icon; >= 0.7 plays
  PowerShot_FadeIn and seeks PowerShotColoring to `ColorFrame = 41 - trunc((charge - 0.7) x -73.333)` (41 at
  0.7: red flash and RedDot at alpha 0.5; 63 at 1.0: dot almost opaque). I: that the widget's charge pointer
  is the +0xA4 value above.
* **Cost.** Per shot whose row S+0x70C is Flat/Slice/TopSpin Powerful, a serve Powerful or Advanced
  serve (not Lob Powerful), `fn_8865FA70` (from `fn_886B0490` at 0x886B09A0, controller mode 2) adds PF to
  SumPowerfulFactor S+0xF24. FatigueIngame (graph 10) charges 25 per unit of it (20 for a 0.8-PF shot) on
  top of 0.2 x SumAcceleration and animation costs; graph 12 capacity is lerp(40, 80, Stamina) at
  CurrentRecovery 0 to lerp(100, 200, Stamina) at 1. The fault graph adds about +0.18 error late on Flat
  Powerful between charge 0.85 and 1.0 (retune-baseline 4a).

Flat forehand, ground cross-court, from `charge_table.yaml` (P(error) is 0 everywhere at timing 0;
"late" = ManualShotTiming +0.5):

| hold frames | power | tier (row) | min PF / km/h | median PF / km/h | max PF / km/h | median late PF / km/h / P(err) |
|---|---|---|---|---|---|---|
| 0-11 | 0-0.147 | Finesse (2) | 0.704 / 110.5 | 0.758 / 112.5 | 0.920 / 122.6 | 0.536 / 103.5 / 0 |
| 12-52 | 0.16-0.693 | Medium (6) | 0.772 / 121.0 | 0.822 / 125.1 | 0.923 / 131.4 | 0.653 / 114.1 / 0 |
| 53 | 0.707 | Powerful (10) | 0.703 / 124.3 | 0.744 / 127.1 | 0.900 / 138.9 | 0.689 / 124.3 / 0 |
| 60 | 0.80 | Powerful (10) | 0.713 / 125.6 | 0.755 / 128.5 | 0.914 / 140.9 | 0.701 / 124.3 / 0 |
| 75+ | 1.0 | Powerful (10) | 0.747 / 127.1 | 0.791 / 130.1 | 0.959 / 145.2 | 0.737 / 127.1 / 0.222 |

### 18.7 The Fatality (put-away) and the other special swings (C + D)

**Trigger** (C): row 0 of FlatPower in all three modes, condition `0xC78C8F06`: not (AI with S+0x4E0),
not (sticky RB and `fn_8866B6E0` |world z| < PT+0x6F0 = 300: the central corridor, lateral, not the distance
to the net), and power S+0xE00 > 0.15 (`lbl_880D0934`, a code constant, not cfg+0x934). Plus a
Fatality clip must fit. AI: also first in its release at difficulty 3-5.

**Clips** (D, `special_swings.yaml`, Men; Women mirror): 37 per setup (74 total), group
`Swings_FH_Fatality` (subgroups Front, FrontRight, ...), all **FH** ("Shoulder" is only in the clip names: there is
no Height qualifier, runtime-answers-b R21), Power/Control
VeryGood, preference 5, PositionOnCourt Baseline, allow_speed_coef 0. Compared with the plain classes:

| category | clips | frames | contact frame | shortest entry -> contact | contact -> Out | root travel last 40 f before contact (cm) |
|---|---|---|---|---|---|---|
| Fatality | 37 | 178-254 (med 227) | 98-159 (137) | 8-11 | 30-58 (45) | 58-173 (128) |
| FlatPower | 186 | 95-174 (132) | 35-88 (47) | 2-22 | 16-66 (36) | 16-313 (154) |
| FlatFinesse | 76 | 105-174 | 40-74 (47) | 3-21 | 25-62 (37) | 16-297 (176) |
| FlatGoodReach | 28 | 101-176 | 35-58 (45) | 1-10 | 15-53 (32) | 192-345 (260) |
| FlatPerfect | 2 | 100-132 | 38-48 | 4-8 | 39-44 | 6-31 |
| FlatReturn | 117 | 109-218 | 36-95 (59) | 7-50 | 14-67 (36) | 4-168 (59) |
| VolleyReflex | 50 | 95-197 | 28-80 (38) | 2-47 | 17-82 (47) | 22-202 (55) |

A Fatality clip is long (a run-in of about 4 m from frame 0, median 394 cm) but has a late In window
(phase 0.14..0.55), so it can be entered 9 to 137 frames before contact. It ends with a short Out window
(about 45 frames after contact, versus 36 for FlatPower).

**Ball effect** (D): not only visual: the Fatality link pins PF (0.85 FlatMedium / 0.80 FlatPower / 0.90
TopSpinPower) and removes the late-timing aim penalty (18.4). Graph 17 (SwingSpeedCoef S+0x378) reads it
too (1.05-1.18 -> 1.2), but no swing group sets allow_speed_coef, so it does not change the clip's play rate
(I). The other special categories: FlatGoodReach / FlatBadReach and VolleyReflex make the shot worse
(18.4); FlatPerfect, FlatTooLate, FlatReturn, VolleySpectacular, VolleyForward and the FollowNet
categories have no measured ball effect (I: visual and movement only).

**How movement feeds it** (C + I): the query fits clips to the predicted ball within a horizon of now + 40
frames (`fn_886C9228`; 10 in mode `0x2994504E`), with the clip's tolerance box and facing clamp (Fatality: box [40, 40, 80, -50, 50, -80] cm, clamp right limit 30, 45 or 90 deg).
SlowDown (planner state 19, Reach) pushes the mode to AutoSwingGood and forces immediate queries, but does
not affect the Fatality condition. FlatGoodReach / FlatBadReach come from the line MinSpeed values
(S+0xA5C / 0xABC) of the planner.

**What stops a player who ran down a short ball in good time** (C for the gates, I for their weight):

1. **Power <= 0.15** at the walk: a press fewer than 12 frames before the first walk (a tap, or a
   press-and-release before the clip fit) puts the shot in FlatFinesse, where the Fatality row is dead.
2. **RB held** (sticky PC+0x3D) while in the central corridor |z| < 300 cm: GoToNet blocks it.
3. **Stroke**: Slice, DropShot, volley and smash use other lists; TopSpin and Lob use FlatPower and can
   put away.
4. **Clip fit**: only forehand Fatality clips exist, so a ball on the backhand has no Fatality clip.
   *Corrected (runtime-answers-b R21, C):* there is **no Height qualifier** on the Fatality clips; a low ball
   is not excluded outright, it only raises the fit cost (height is in the cost, not a gate; I: within
   the row-0 query a high-cost Fatality clip still starts if it passes the x/z gate). The fit also needs
   contact within the 40-frame horizon.
4b. **Entry gate (new, runtime-answers-b R21, C from data):** the transition matrix lets a Fatality clip
   start only from Idle_Baseline (sub-group 73), the forehand small steps Steps_FH Front / FrontRight /
   Stand (90/93/94), Backsteps Back (129), Sidesteps (130-135) or Backsteps_FH Left / FrontLeft
   (142/143). It never allows one from Jog, Jog_FH/BH, Rush, InPositioning or Volley_Repositioning.
   I: only the rule-0 entries (dest event 1) line up within the 40-frame horizon, so in practice the
   player must be taking small forehand steps, some sidesteps or forehand backsteps on the frame the
   clip starts. A player still jogging or rushing then gets a running-forehand or reach clip instead.
5. **First fit wins**: the walk runs every frame (autoswing) or once (Normal). If on that frame no
   Fatality clip fits but a FlatFollowNet / FlatPerfect / reach / FlatPower clip does, that clip starts and
   the request leaves the waiting state: the Fatality chance is gone for this shot. Arriving early and
   holding is therefore not enough; the ball must be on the forehand within the clip's x/z tolerance, and
   the player in an allowed entry move set (4b), on the first frame any clip fits.
6. **The AI** only gets it first at difficulty 3-5; below that it reaches Fatality only through the
   Normal list's row 0.

*Settled (runtime-answers-a R2, C):* the qualifier sources (`SwingSelection/Output/Power`, ...) do **not**
filter clips. They are outputs: when a clip starts, `fn_886CE700` writes its qualifier values back through the
pointers bound at init by `fn_886DC0A8`, so Power/Control are not a gate. I: if a Fatality clip starts before the
aim build, the shot then uses the VeryGood ShotSpecific rows and the factor 1.0.

## Late contact gate and frame-shot consumption

Swing_DLL, Xbox 360. Static trace and synthetic tests. The entry to this
slice is after the animation code has adjusted the contact position. The
reference takes the comparison point produced by `fn_886D6BD8` as an input.

* At `0x886D71D4` the code loads a default reference height of 500 cm
  (script constants +0x424). When the object at `r31+4` has byte +0x4C1 set,
  the float at `*(object+0x4A8)+0x28` replaces that default.
* At `0x886D722C` the animation state's +0x3B4 byte must be set. For finite
  inputs the reference must be below 250 cm and contact Y must exceed it by
  **more than** 13 cm. The executable tests the sign bits of the subtractions.
* A nonzero byte at `*(*(object+0x10)+0x48)+0x1F` branches to `0x886D733C`
  with that byte still in r10. Otherwise the clip bit lookup at `0x886D72BC`
  supplies the boolean. The bypass does not skip the height or distance tests.
  The meaning of the configuration byte is still unknown.
* The caller seeds the sample at stack +0x60 with the contact vector.
  `0x886D6BD8` returns without writing for bone -1 or an unknown track type.
  The caller ignores its scalar return, so those paths test zero separation.
  Track `0xA0B2A282` loads a pose from the clip array at +0x90, indexed by
  the frame base (+0x28C) plus the signed bone index. Track `0x2DB2D90F`
  delegates to `0x886D5140`. The reference uses NULL for the unchanged case.
* The vector insert before the dot product clears the Y difference. The
  squared XZ separation must be strictly below 225 cm². Success writes 1
  at animation state +0x431, subtracts 13 cm from contact Y and calls
  `fn_886D05D8`. A failed gate does not clear an earlier arm in this slice.
* At `0x886B0490` the planner consumes the arm only for manual timing at
  or beyond ±0.1. It clears +0x431, sets shot state +0x40A, and calls
  `ts4_shot_eval_refresh_flags_88662B60`. The reference returns whether
  the caller should refresh. It does not simulate the omitted calls.

Run from the repository root with the existing shot tree. The test holds
baseline powerful topspin fixed and checks rows 8 and 35. It also injects
both flags to verify that row 36 wins the tree's first decision. The hashes
are template row IDs, distinct from the optional shot-name override.

```sh
cc -std=c11 -Wall -Wextra -Werror -O2 ref/gameplay/test_shot_select.c ref/gameplay/shot_select.c -lm -o work/test_shot94
work/test_shot94 data/gameplay/shot_tree.tree
```
