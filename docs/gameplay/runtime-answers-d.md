# Runtime checks R8, R11, R12, R16, R18, R23: static answers (agent RQ-D)

These answers come from the code and the shipped data. The game was not run. They answer the
runtime checks R8, R11, R12, R16, R18 and R23 of `OPEN.md` s11 as far as a static reading allows.
A runtime log can still confirm them.

Confidence tags: **C** = read from code or data, **I** = inferred.

## Inputs and tools

| item | value |
|---|---|
| Code | `orig/54540859/Swing_DLL.dll`, 13848064 bytes, sha256 `a7f28b29ef72fcc88c9b7c8208d27367b2e1bcfdafbeaddc49b9e8d32f952ba9`. Image base 0x88000000, `.text` at VA 0x88150000 (raw 0x14BA00). For `.rdata`, file offset = VA - 0x88000000 |
| Settings.bin | Core.arc member `0x334e7e0d` (`work/disc/core_all/334e7e0d.bin`), 286492 bytes, sha256 `55cb175dbaf64e30d75f6fe72ae71305a39a39cffca7a2fa3b2e5471431a0167` |
| State.bin | Core.arc member `0x623d0979`, 273746 bytes, sha256 `ff871577ad82545a26bca27d220e758734093d52b0f3b2f697337408aa1c4aeb`. Readable dump: `data/gameplay/tunables/State/04_PlayerInputConfigState.yaml` |
| UI scenes | `work/ui/probe3/scenes/S4InGameStaminaBars.json` (66717 bytes, sha256 `3527f0f04037717ba72ec4567d4c42dd7c49fd85e3aba26eed24ea9604454fec`; source scene sha256 `c3a4545c…ad645`), `work/ui/probe3/scenes/T4InGameShootIcon.json` (80801 bytes, sha256 `5d2c88d5189f627ec20bcc8123e8676487df76824657c5f22e10fa4b44106b95`) |
| Tools | `work/ppcdis` (commit 8c5d9ce, release build), Python 3.13.18 (standard library only) |

How the listing was made (scratch only, not in the repository):

```
python3 pe.py orig/54540859/Swing_DLL.dll > text.bin        # raw .text section
work/ppcdis/target/release/ppcdis 88150000 < text.bin > text.asm
awk '/^886DCFF8/{f=1} f{n++; print} n>400{exit}' text.asm   # one function
```

Constants are read with
`python3 -c "import struct;d=open('orig/54540859/Swing_DLL.dll','rb').read();print(struct.unpack('>f',d[VA-0x88000000:][:4]))"`.
The other scratch helpers are `fnstores2.py` (lists the functions that store a given set of field offsets
through one base register) and a script that walks the Settings.bin BehaviorSettings records.

---

## R8: the polar stick angle offset (+0.5)

**Question.** Does the polar stick mapping really add 0.5 turn to the angle, as the port's
`ts4_stick_polar` does (`u = angle / 2π + 0.5`)?

**Plain answer.**

* **The code has no +0.5 constant.** Any half-turn shift comes from the axis flips. Retail never
  adds 0.5 directly.
* With the shipped data, `Stick_MovePolar` comes out as `Angle = atan2(-x, -y)`. That equals the
  raw `atan2(x, y)` shifted by π, with the result kept in (-π, π].
* The port's `+0.5` gives the same result only after its own axis inversion. If the port feeds the
  stick unflipped, it is off by π from retail.
* The other polar items (the Serve, Advanced and PolarStick items, and `PolarStick_3`) use flags
  (1, 0). They get `angle = π - atan2(x, y)` with x negated, not a plain +0.5.

**Evidence.**

1. **The polar filter `fn_8890E358` (C).** `fn_88910F50` calls it at 0x8891136C when item byte -0x18
   is set. The steps are:
   * `angle = atan2(x, y)` through `fn_88564BF8`, and `mag = sqrt(x² + y²)`.
   * An optional N-sector snap (runtime +0x24), using 2π/N and 0.5 at 0x8814B910.
   * A radial dead zone.
   * An orientation step chosen by the runtime bytes +0x28 / +0x29:
     * (0,0): wrap only (add 2π while the angle is below 0).
     * (0,1): `angle = 2π - angle`, `y = -y`, then wrap negatives.
     * (1,0): `x = -x`, `angle = π - angle`, then wrap negatives.
     * (1,1): `angle += π`, `x = -x`, `y = -y`, and subtract 2π while above 2π.
   * Then `angle *= 1/(2π)`, the constant at 0x880D0F70+0x1B8 = 0.159155.

   There is no other additive constant.
2. **The caller `fn_88910F50` (C).** `out0 = lerp(range -0x28/-0x24, mag)` gives Power, and
   `out1 = lerp(range -0x20/-0x1C, u)` gives Angle (`fmadds`).
3. **The loader `fn_88910038` (C).** At 0x88910B80-0x88910C3C it builds the 0x60-byte runtime
   record:
   * runtime +0x28 = item byte +0x24 XOR arg r8
   * runtime +0x29 = item byte +0x25 XOR arg r9

   `fn_88910CF0` passes `r8 = entry+0xC` and `r9 = entry+0xD` (at 0x88910F20 / 0x88910F2C).
   The entry is a `PlayerInputConfigState` record (type 0x2F68067A, stride 0x10). Its fields are
   PlayerId +0, PaddleId +4, config index +8, **FlipX +0xC**, **FlipY +0xD** and IsActive +0xE.
4. **The data (C).**
   * State.bin, `04_PlayerInputConfigState.yaml` (e.g. file offsets 0x41D50 / 0x41D51): FlipX = FlipY
     = **true** in all 4 entries.
   * Settings.bin: `Stick_MovePolar` has flags at +0x24 = `0x01010000`, so bytes (1, 1). XOR with
     (1, 1) gives runtime (0, 0), so `u = wrap(atan2(x, y)) / 2π`.
   * The Angle range is (-π, π), so `Angle = -π + 2π·u`. That is `atan2(x, y) - π` for a raw angle
     ≥ 0, and `+ π` for a raw angle below 0, which is `atan2(-x, -y)`.
   * The other polar items carry bytes (0, 1), which become runtime (1, 0).
5. **Runtime changes (I).**
   * The FlipX / FlipY hashes (`0x6de842d0` / `0x1aef7246`) appear in code only in `fn_88628D48`, an
     engine config reader. No gameplay writer was found.
   * `InvertPaddle` (S+0x4E5) defaults to false. It is set by `fn_8866E448`
     (`(Match+0x44)+0x84 && player+0x10`), cleared by `fn_88696468`, and copied at 0x882696EC.
   * If both axes were inverted at runtime, atan2 would turn by π and cancel the shift.
   * The consumer `fn_886A3440` (at 0x886A3558) also adds π for the far-side tag 0xA2EDA1E7.

**Confidence.** C for the code path and the data values. I that no runtime code rewrites FlipX or
FlipY.

---

## R11: the rest multipliers at point, game and set end

**Question.** What are the rest multipliers at the end of a point, a game and a set, and what do they
change?

**Plain answer.**

* The rest multiplier is chosen at **every** recovered point end:
  * **1** for an ordinary point
  * **2** when the players change ends
  * **3** when a set ends
* "Rest 2" means a **change of ends**, not the end of a game.
* Game and set ends work through other values:
  * The accumulated fatigue total drops by **5** at a game end and by **10** at a set end.
  * `#cfd8dd5d` (F40) is set to 5.
* **In retail the multiplier has no effect.** The vigor formula multiplies it by `#09ff7c93` (F50).
  FatigueConst (graph 13) sets F50 to 1.0 at match start. With that value, the clamp makes vigor
  equal VigorMax whatever the rest value is.
* `timing-and-fatigue.md` s2 step 3 should use `#09ff7c93` (= 1.0), not the recovery term.

**Evidence (all C unless marked).**

1. The point-end handler `fn_886A6098` runs, in this order:
   * scoring OnPointEnd (vtable +0x18) at 0x886A618C
   * `fn_88669878`, which publishes the flags, at 0x886A6194
   * the per-player fatigue update `fn_886A5D38` at 0x886A6264
2. `fn_88669878` sets these bytes of R = B44+0x90:
   * R+0x44 on game over (B30+0x91)
   * R+0x45 on set over (0x92)
   * R+0x46 on match over (0x93)
   * R+0x4C on ends changed (0x94), when not in a tie-break (R+0x34)

   The flags are cleared by `fn_886AFC90` (I: at the next point start).
3. `fn_886A5D38`:
   * It skips the point-end recovery when B44+0x99, +0x98 or +0x9B is set.
   * On a set or game over, F40 (`#cfd8dd5d`) = F7C (5). Otherwise it runs graph 11.
   * Then it runs graph 12.
   * It picks `rest = PT+0x62C (3)` on a set over, else `PT+0x628 (2)` on ends changed, else
     `PT+0x624 (1)`. A stored 0 becomes 1.0.
   * Settings.bin holds [1, 2, 3] at file offsets 0x7C8 / 0x7CC / 0x7D0.
   * Then it calls `fn_8866EE48(comp, rest)`.
4. `fn_8866EE48`:
   * `total F48 += F44`
   * minus F78 (10) on a set over, or F74 (5) on a game over, clamped to ≥ 0
   * `F58 = max(1 - total / (2·F5C), 0)`
   * `v = min(F50·rest + F54, F64 VigorMax)` (`fmadds f8,f12,f1,f11`)
   * `F2C = (1 - v)·2·F60`
   * `F20 = F24 = 0`
5. `fn_886902E8` runs FatigueConst (graph 13), which sets F50 (`#09ff7c93`) = 1.0.

**Confidence.** C for the values and the order. The claim that the multiplier is inert holds while
F50 stays at 1.0. No other writer of F50 was found (I).

---

## R12: the sprint state while recovering and while chasing

**Question.** Which action hash does `fn_8866FB60` read at 0x8866FB94? Does the sprint flag apply while
the player recovers (repositions) and while he chases the ball?

**Plain answer.**

* **The sprint applies only to the repositioning behaviours:**
  * Repositioning
  * the Jog and Rush variants of the recovery and repositioning moves

  These behaviours carry ActionRepositioning, and their sprint flag comes from S+0xA2C.
* **The sprint is ignored while chasing.** The shot-preparation behaviours (steps, jog and volley jog
  to the forehand or backhand, the smash approach) carry ActionReceiver. That type gives a speed and
  a valid flag but always leaves sprint = 0.
* ReturnServe and a few others use type 0x77579282 (fixed speed from obj+0x34, no sprint). Idle,
  swing and end-of-point behaviours use type 0xA396BE25 (nothing is set).

**Evidence.**

1. **`fn_8866FB60(obj, float *speed, u8 *valid, u8 *sprint)` (C).**
   * It clears valid and sprint. The default speed is `(obj+0x18)->S+0x38`.
   * The action type is `[r8+8]`, where `r8 = selfrel((obj+0x20)+0x10)`. obj+0x20 is the current
     behaviour's AnimationBehavior node, whose +0x10 field is a self-relative pointer to its
     AmplitudeConfig record.
   * `0xA740FF84` ActionReceiver: speed = S+0xDE8, valid = S+0xDEC. Sprint stays 0.
   * `0x7653DEC8` ActionRepositioning: valid = 1, speed = S+0xA10 (RequiredAmplitude), sprint = S+0xA2C.
   * `0x77579282`: valid = 1, speed = obj+0x34.
   * `0xA396BE25`: nothing is set (valid = 0).
2. **The caller `fn_886BEEE8` (C).** At 0x886BEFA4 it calls `fn_88691B38` only when sprint == 0 and
   r28 < r27. For Repositioning it uses obj+0x2C instead of +0x28 when S+0xA2D is clear.
   **Queue dispatch.** The [matched caller](../../src/xbox360/animation_queue_refresh.c)
   at `0x886BF1C0` always refreshes the queue. A change to either S+0x38C or
   S+0x394 (baseline/volley) requests a paired write unless the **AnimationBehavior**
   ID is `0x13F624D9` (entry 0). Rush entries 10 and 13 use `0x550171D1` here.
   These are distinct from the outer behaviour IDs below. Both fields are
   sampled again after refresh to update the cached pair.

   With a valid table index, a paired request or a nonzero queue byte +5
   calls `0x886E4B70` once with adjacent slots, wrapping slot 19 to 0.
   Otherwise `0x886E08E8` runs twice. A rejected single write leaves the
   cursor unchanged, so the second attempt uses the same slot. Sprint skips
   the amplitude clamp but does not itself request a paired write.

   Run `python3 tools/check_animation_queue.py` with the local Swing image.
   The replay runs the gate, dispatch and speed selection with a synthetic
   ActionRepositioning configuration. It substitutes the clamp, clip writers
   and final trim. It checks dispatch and cursor movement, not which clip
   wins or how it plays.

   **Inside the writers.** A paired request can produce fewer than two
   records. With an empty layer stack, `0x886E4B70` clears both slots and
   delegates only the first to `0x886E08E8`. If the group lookup fails,
   neither slot is valid. The queue replay above supplies writer results,
   so its two accepted writes are a test input.

   Both writers can call the [matched fallback](../../src/xbox360/animation_layer_fallback.c)
   at `0x886E0328`. Starting at the top, it saves each layer's slot
   (+0x6C), releases the layer and shortens the list. It stops at the
   first time (+0x24) at or below the host limit (+0x18), or the first
   clip ID other than `0xFFFF`. Older layers below that boundary survive.
   The calls to `0x886DF020` and `0x886CD668` follow even if nothing was removed.

   `python3 tools/check_animation_layers.py` runs the empty-stack case through
   both original writers and the group lookup. It separately replays the
   fallback with synthetic stacks of up to four layers, intercepting its
   four outgoing calls to check arguments and order. This leaves successful
   clip assignment and playback unverified.

3. **Behaviour → AmplitudeConfig → type, decoded from Settings.bin (C).** Each AmplitudeConfig
   record starts with a 4-byte prefix: +4 Id, +8 ActionType, +0xC RushRatio, +0x10 bool.

   | behaviours (BehaviorSettings index, hash) | AmplitudeConfig | type |
   |---|---|---|
   | B8 Repositioning 0x96fe1e55, B9 Jog 0x87acc0c5, B10 Rush 0xd050129b, B11 0xaf34946c, B12 Jog 0x883d5e74, B13 Rush 0x6c39001f, B14 0xa5245486, B15 Jog 0x18cdff16 | 2758c672 / 2004cce8 / f5f7037a / 01ea4ef5 | ActionRepositioning |
   | B16 0x082d1779, B17 0x32a96001, B18 0x24d352b2, B19 Steps_FH, B20 Steps_BH, B21 Jog_FH, B22 Jog_BH, B23/B24 Jog_Volley_FH/BH, B25 0x5a7e1187, B27 Smash_FH, B28 Smash_BH | 3c6226ff, 7c9f730d, 5d915b07, 79f543fe, 6059cce5, b2f639fa, ab5ab6e1, 0281d7db, dcb9d687, … | ActionReceiver |
   | B4 ReturnServe, B51, B56-B58 | 1ceefd8b, … | 0x77579282 |
   | B0-B3, B5-B7, B26 InPositioning, B29 Swing, B30-B50, B52-B55, B59 | 2ce33943, 92d17359, 713131e3 | 0xA396BE25 |

   The names Default, ReturnServe, Repositioning, InPositioning and Swing are recovered by crc32.
   The other names come from the AnimationBehavior comments in `12_BehaviorSettings.yaml`.

**Confidence.** C for the mapping from code and data. I that the ActionReceiver behaviours are
exactly the "chase" phase (based on their animation names).

---

## R16: the source of the locomotion cross-fade duration

**Question.** Who writes the animation node's +0x2C, the cross-fade length that `fn_886D89E8` reads?

**Plain answer.**

* **The cross-fade is a fixed 30.0 in clip time.** It is the code constant at 0x880D139C
  (`0x880D0F70 + 0x42C`). Neither the TransitionEvent nor any rule parameter sets it.
* The animation player stores it as a normalised blend length `30 / (frames - 1)` in node+0x18. It
  turns that back into 30 in clip time in node+0x2C.
* The fade is used only when there is a previous node and the request byte +0x56 is set. Otherwise
  the new clip starts with no blend (+0x14 = +0x18 = 0, so the fade is 0).
* Units (I): clip+0x14 behaves as a frame count, so 30 is 30 animation frames. That is 0.5 s at
  60 Hz, or 1 s if the clips are authored at 30 fps.

**Evidence (C).**

1. **The reader.** `fn_886DA728` walks the node list (`fn_886C4A10`). It picks the node whose
   [+0x24 start, +0x28 end] contains the clock and calls `fn_886D89E8` at 0x886DA7F4.
   `fn_886D89E8` computes `t - start - [+0x2C]` (`lfs f6,0x2c(r31)` at 0x886D8A80). While that is
   negative and the previous node +0x34 exists, it blends with the previous node.
2. **The writer of +0x2C, `fn_886D1490`** (the same code is inlined at 0x886D6908-0x886D6958):
   * `k = clip+0x14 - 1.0`
   * `+0x40 = (+0x3C - +0x38)·k`
   * `+0x24 = prev ? fn_886D1408(prev, +0x0C) : 0`
   * `+0x28 = (+0x3C - +0x14)·k + start`
   * **`+0x2C = (+0x18 - +0x14)·k`** (0x886D1544 / 0x886D1548)
   * `prev+0x28 = start + fade`
   * `fn_886C4AF0` only copies +0x2C from one node to another.
3. **Where +0x14 / +0x18 come from: the node creator `fn_886DCFF8`.**
   * It allocates a 0x84-byte node and clears it.
   * If there is a previous node (r28 ≠ -1) and request byte +0x56 is set:
     * `f9 = [r25+0x42C]` with r25 = 0x880D0F70 (set at 0x886DD0EC)
     * `+0x14 = 0`
     * `+0x18 = f9 / (clip+0x14 - 1.0)` (0x886DD45C-0x886DD468)
   * So +0x2C = 30.0.
   * The constant at 0x880D139C is the float 30.0
     (`struct.unpack('>f', d[0xD139C:0xD13A0])`).
   * `fn_886DDED8` loads the same constant at 0x886DDF90.
   * +0x56 is cleared at 0x886DD038 when `(this+0x2C)+0x20` is 0, and again at 0x886DD4C8.

**Confidence.** C for the writer chain and the value. I for the unit and for the meaning of
request+0x56 ("blend requested").

---

## R18: input sampling order and latency within a frame

**Question.** Within one frame, does the pad → `Stick_Move` (S+0x448) update run before or after the
gameplay step that reads it (`fn_8869C010`)?

**Plain answer.**

* **Before it, in the same call.** The gameplay engine node's Update `fn_886C27F8` first calls the
  InputMapper's Update, then the per-instance gameplay step.
* So the stick → RequiredMove → locomotion request chain has **0 frames** of latency inside the
  gameplay module.
* The mapper reads the 0xC4-byte pad record that the Xenon pad driver (`fn_888854B0`) fills. That
  driver runs in another engine module. Whether it polls before `fn_886C27F8` in the same frame
  (0 frames end to end) or after it (1 frame) was not settled statically (I: probably before).

**Evidence (C).**

1. `fn_886C27F8`, after the record/replay bookkeeping:
   * 0x886C331C-0x886C332C: `lwz r3,0xD0(r31)` (InputMapper service), then vtable slot [2]
     (`lwz r10,8(r11)`, `bctrl`). Slot [2] is `fn_88910F50` (CInputMapper vtable 0x880D7608).
   * This call is skipped when the pointer at engine+0xC4 is set and points to a nonzero byte. Then
     `fn_8865F518` clears the per-player input floats instead (0x886C3334-0x886C3350).
   * 0x886C3354-0x886C3374: `fn_886C1ED8(inst)` for each instance (0x886C3368).
   * 0x886C3378-0x886C3398: `fn_8869EE60(inst)` for each instance.
   * 0x886C33C4-0x886C3400: the current 0xC4 pad record (`[0x88D45B1C]+0x234 → +0x3C`, stride
     0xC4) is copied for the recorder, after the step.
2. Inside the step, the chain is `fn_886C1ED8 → fn_886C1E80 → fn_886C1628 → fn_886C15A0`.
   `fn_886C15A0` calls `fn_8869C010` (RequiredMove from S+0x448) at 0x886C15E4, `fn_8866CDC8` at
   0x886C15F0 and `fn_886C0050` (the locomotion request) at 0x886C15FC.
3. A second path, at 0x886C2D84-0x886C2DDC, runs when the byte at engine+0xC0 is set. It calls
   `fn_8865F518` and `fn_88271E88` for each instance and skips both the mapper and the step.
4. The pad driver `fn_888854B0` is referenced only from the data table at 0x880DF460 (and the .pdata
   entry). The module that calls it, and that module's place in the data-driven scheduler order, were
   not traced.

**Confidence.** C for "mapper before step, same call". Open (I) for where the driver polls relative
to the gameplay node.

---

## R23: the HUD power meter states for charge 0.15 / 0.7 / 1.0

**Question.** How do the HUD shot-icon states map to the charge values 0.15, 0.7 and 1.0?

**Plain answer.**

* The HUD widget (`fn_889097A8`, a state machine on block +0x18) compares the raw charge against the
  same two tier thresholds the gameplay uses. They are code constants: 0.15 at 0x880D0934 and 0.7 at
  0x880D0938.
* **0 < charge < 0.15 (Finesse).** It sends `$Cpp_PS_ControlShot_FadeIn(player)`, which plays the
  ControlShotFadeIn timeline (13 frames) and then the looping ControlShotLoop. When the shot
  happens, `Cpp_PS_ControlShot_FadeOut` follows (TapShot alpha 1 → 0 over frames 30-60).
* **0.15 ≤ charge < 0.7 (Medium).** No icon. The widget drops back to state 0.
* **charge ≥ 0.7 (Powerful).** It sends `$Cpp_PS_PowerShot_FadeIn(player)`, which plays
  PowerShotLoop. Each update it also sends `$Cpp_PS_Charging(player, ColorFrame)` with
  `ColorFrame = 41 - trunc((charge - 0.7) · -73.333)`:

  | charge | ColorFrame |
  |---|---|
  | 0.7 | 41 |
  | 0.75 | 44 |
  | 0.85 | 52 |
  | 0.95 | 59 |
  | 1.0 | 63 |

  A frame counter can push it on to 64. `Cpp_PS_Charging` seeks the PowerShotColoring timeline,
  which is 64 frames long (1.0667 s):
  * 24 segment pips light up at frames 0-41.
  * At frame 41 the icon flashes red (R 0.85, G 0, B 0, back to white by frame 45), the "Light"
    layer goes out (alpha 1 → 0 over frames 39-41), and the RedDot appears at alpha 0.5.
  * The RedDot alpha ramps 0.5 → 1.0 from frame 41 to frame 64.

  So **0.7 = the red flash and the start of the dot**, and **1.0 = dot almost fully opaque**
  (frame 63 of 64). When the shot happens, `Cpp_PS_PowerShot_FadeOut` plays a 34-frame zoom-out.

**Evidence.**

1. **Strings (C).** 0x880D991C `Cpp_PS_PowerShot_FadeIn`, 0x880D9934 `Cpp_PS_ControlShot_FadeIn`,
   0x880D9950 `Cpp_PS_ControlShot_FadeOut`, 0x880D996C `Cpp_PS_PowerShot_FadeOut`, 0x880D9988
   `Cpp_PS_Charging`. The format at 0x880D97FC is `$%s(%d,%d)`. Floats: 0x880D0934 = 0.15,
   0x880D0938 = 0.7, 0x880D19C0 (0x880D0F70 + 0xA50) = -73.333328.
2. **Dispatcher `fn_889097A8` (C)**, a `bdzf` switch on +0x18:
   * 0: init (`fn_889085E8`, SupaDupaInit)
   * 1: `fn_88909578` (watch the charge)
   * 2: `fn_88909488`
   * 3 and 4: `fn_88909360` (charging)
   * 5: `fn_88908530` (fade out when the shot or reset gate fires)
   * 6: `fn_88909298`
3. **`fn_88909578` (C).**
   * It reads the charge through `*(block+0x44)`.
   * charge ≤ 0: nothing.
   * charge ≥ 0.7: PowerShot_FadeIn, state 3, then `fn_88909360` at once.
   * charge ≥ 0.15: state 0.
   * Otherwise, if +0x54 == 0: ControlShot_FadeIn, +0x34 = 1, state 5. Else state 2.
   * A second branch (0x88909678) handles the case after a press. It uses the same 0.15 test and
     sets the counter to 41 (`li r10,0x29`).
4. **`fn_88909360` (C).** `+0x4C = 0x29 - fctiwz((c - 0.7)·-73.333)`, then `$Cpp_PS_Charging(+0x10, +0x4C)`.
   In the other branch, while `+0x4C < 0x40` and `this+0x2B8` is set, it increments +0x4C and sends
   it again.
5. **UI data (C, D).**
   * In S4InGameStaminaBars, the action `Cpp_PS_Charging(PlayerIndex, ColorFrame)` runs
     `>T4InGameShootIcon.PowerShotColoring:F0-F@ColorFrame@|Icon@PlayerIndex@`.
   * The PowerShot and ControlShot FadeIn / FadeOut actions play the named timelines.
   * The T4InGameShootIcon timelines give the keys quoted above (frames = key time × 60).
   * Command:
     `python3 -c "import json; j=json.load(open('work/ui/probe3/scenes/T4InGameShootIcon.json')); ..."`
     The script walks every dict that has `curves` and prints the key times × 60.
6. **The charge source (I).** That block+0x44 points at the raw charge the HUD writer `fn_886865D8`
   stores at GameplayInterface +0x104 + slot×0x140 + 0x90 + 0xA4 is inferred from the binding. It was
   not traced.

**Confidence.**
* C: the thresholds, the ColorFrame formula and the timeline content.
* I: that block+0x44 is the +0xA4 charge.
* Open: the exact meaning of the side flags +0x54 (likely a "meter off" option), +0x2B8 and +0x240.

---

## Corrections to other documents

* `timing-and-fatigue.md` s2 step 3: the vigor term is `#09ff7c93 · rest + F54`, with #09ff7c93 =
  1.0 from FatigueConst. It is not the recovery F58. Rest 2 means a change of ends.
* `ref/gameplay/shot_select.c` `ts4_stick_polar`: retail has no explicit `+0.5`. With State.bin
  FlipX = FlipY = true, `Stick_MovePolar` equals `atan2(-x, -y)`. Check that the port's input
  inversion gives the same result. Otherwise the angle is off by π.
