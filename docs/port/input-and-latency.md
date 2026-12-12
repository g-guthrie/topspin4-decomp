# Input and latency (static recompilation, keyboard first)

Owner request: translate the controls to the keyboard first and remove all latency from input.
This note has four parts. Section 1 audits every stage between a key press and the game acting on
it. Section 2 describes the keyboard layer added to the native runtime. Section 3 lists what is
designed but not built. Section 4 gives the evidence: commands, hashes and tool versions.

Status (2026-12-12): the keyboard layer is **implemented and measured** in the native build. Run k4
gives **0 simulation ticks** from the poll that reads a key to the game state that reacts, for all
13 key changes. The other latency removals in section 3 are **designed only**.

Labels used below. **M** = measured in a native run (section 4). **C** = read from code. **D** = from
`docs/gameplay` (their own evidence labels apply). **E** = estimate, not measured.

## 1. Latency audit

### 1.1 The path of one key press

1. The OS delivers the key event. SDL hands it to the runtime's UI thread.
2. The UI thread runs `ts4::KeyboardDriver::OnKeyDown`, which records the key in `ts4kb::Mapper`.
   This is a key set, not a queue.
3. The game's simulation thread calls `XamInputGetState` once per tick for each of the four ports
   (C: callers of `sub_8857B170`; M: gdb, 4 calls per mapper call).
   - The pad driver is `fn_888854B0`, at slot +0x28 of vtable `0x880DF438`.
   - The runtime routes the call: `InputSystem::GetState` → `KeyboardDriver::GetDeviceState`.
   - That function builds the pad state **at that moment** from the key set.
4. The pad driver stores the raw state in the 0xC4-byte pad record at `[[engine 0x88D45B1C]+0x234]+0x3C`.
   It sets the button bytes at +0x78 and the axes at +0x9C. EngTrigs makes the press and release edges.
5. On the same thread, the InputMapper `fn_88910F50` turns the record into PlayerState fields:
   - `S+0x470..0x47C`: buttons and edges;
   - `S+0x448/0x44C`: Stick_Move;
   - `S+0x440`: polar power.
6. The gameplay step `fn_886C1ED8` runs next on the same thread. It covers:
   - movement `fn_8869C010` (RequiredMove `S+0x9D0/0x9D4`, position `S+0x8E0`);
   - the request machine `fn_886B3CF8`;
   - charge (`S+0xDFC`);
   - autoswing `fn_8866B5B8`;
   - auto-commit `fn_88662458`.
7. The render thread (`Main XThread`) calls `sub_8875EB68` and then the D3D swap `fn_88295D00`,
   which calls `VdSwap`.
   - The swap then blocks on the **previous** swap's fence (C: `fn_88295D00 +0x764`,
     `BlockOnFence(dev+0x3B30)`) and stores the current fence (`+0x7E8`).
   - So at most one frame is queued on the GPU.
8. The ReXGlue command processor runs the frame. The Vulkan presenter shows it on the host swap chain.
   It prefers IMMEDIATE, then MAILBOX, then FIFO_RELAXED, then FIFO (C:
   `rexglue-sdk/src/ui/vulkan/vulkan_presenter.cpp` 1384-1400 at 546a082).

Thread and order, from gdb on run k4 (400 breakpoint hits from swap 1980, `work/recomp/rc3k/run/k4/gdb_order.txt`):

| thread (comm) | calls each frame, in order |
|---|---|
| `Thread_0x6d4f45` (LWP 29088, simulation) | `sub_888854B0` pad driver ×4 → `XamInputGetState` ×4 → `sub_88910F50` mapper → `sub_886C1ED8` gameplay step |
| `Main XThread` (LWP 28955, render) | `sub_8875EB68` → `sub_88295D00` (D3D swap, `VdSwap`) |

The counts were 33 mapper calls, 33 gameplay steps, 33 swaps and 134 pad-driver calls. The poll,
the mapper and the step therefore run on one thread, in that order, once per frame.
- **The mapper has no queue and no second buffer:** it reads the record written by the pad driver
  a few microseconds earlier.
- Before the practice ground loads (front end, swaps below about 900), the pad is polled by
  `Main XThread`.

### 1.2 Table

The press-to-action delay is shown in **ticks** (1 tick = 1 frame = 16.7 ms at 60 Hz) or ms.
The first table holds **true latency**. The second holds **intentional design timing**. Those
entries are gameplay rules, not delay, and they are listed so the owner can decide on each one.

#### True latency

| # | stage | delay | evidence | removable? | how | gameplay change if removed |
|---|---|---|---|---|---|---|
| L1 | OS → UI thread → key set (keyboard) | 0.01-8.2 ms; median 0.53 ms (k2, n=30), 0.71 ms (k4, n=32) | M: `input.csv` `q` field (inject → handler, on a 4-core host also running lavapipe) | mostly no | already the minimum for an event-driven UI thread. The browser build gets the same from DOM `keydown` | none |
| L2 | wait for the game's poll (sample and hold) | 0-16.7 ms, mean 8.3 ms for a press at a random time | M: one poll per tick (`pollwatch.csv`: match_frame +1 on 3747 of 3748 consecutive polls); C: once per frame in the simulation loop | no, at 60 Hz | the game reads input once per tick. Only a higher tick rate would shorten this, and that changes all frame-counted tuning | — |
| L2a | the same for an **SDL gamepad** | adds up to 1 poll (0-16.7 ms) of stale state | C: `SDLInputDriver::GetDeviceState` queues `SDL_PumpEvents` on the UI thread (`QueueControllerUpdate`, sdl_input_driver.cpp 318-325, 843-852) and returns the cached state at once | **yes** (designed, section 3.1) | runtime patch: update the gamepad state on the polling thread before reading it | none |
| L2b | the same for ReXGlue's MnK driver | 0 (computed at poll) | C | — | replaced by the keyboard-first driver (bad defaults, no SOCD) | — |
| L3 | pad record → mapper → PlayerState | **0 ticks** | M: k4 `pollwatch.csv`, 13/13 changes at `@0` (table 1.3); C: same thread, mapper runs right after the pad driver | nothing to remove | — | — |
| L4 | stick processing | **0 ticks**. Radial dead zone 0.4 (`(m-0.4)/0.6`). There is no acceleration curve at the mapper. Stick_Move has a running-average filter (item word +0x20 = 10), but it is **not in effect**: its enable byte +0x1E = 0 (C) | D: input-to-shot.md §2.3, controls-and-shot-selection.md §3.2; M: Stick_Move goes 0 → -1 (full) and 0 → 0.500005 (walk) in one tick, where a 10-sample average would ramp over 10 ticks | dead zone: not latency | — | a dead zone only affects small deflections. The keyboard layer compensates (`walk_power` is what the game sees after the dead zone) |
| L5 | button edges and debounce | **0 ticks**. Press and release edges fire in the reading tick and last one poll. No debounce | D: input-to-shot.md §2.3; M: `s_btn_press@0`, `s_btn_rel@0` | — | — | — |
| L6 | stick → RequiredMove → locomotion request | **0 ticks** | M: `s_req_dir@0`, `s_req_power@0` | — | — | — |
| L7 | simulation → render thread hand-off | 0-1 frame, **not yet determined** | M (gdb): the render thread calls `sub_8875EB68` after the step of the same frame. Whether it draws tick N or a copy of tick N-1 is open | maybe | if a copy exists, render from the live state (function override) | none if done right |
| L8 | GPU queue | at most 1 frame in flight | C: `fn_88295D00` blocks on the previous swap's fence | yes (designed, section 3.3) | override `fn_88295D00` to block on the current fence, i.e. 0 frames in flight | none to gameplay; costs CPU/GPU overlap, so lower fps on slow GPUs |
| L9 | host present | IMMEDIATE: 0; MAILBOX: ≤1 refresh; FIFO: 1-2 frames | C: presenter mode order, cvars `vulkan_allow_present_mode_*` | already minimal by default | keep IMMEDIATE/MAILBOX allowed. Never force FIFO. Browser: `requestAnimationFrame` is FIFO-like (section 2.6) | tearing with IMMEDIATE |
| L10 | frame pacing | 60 Hz from the runtime's synthetic vblank (GPU VSync thread, cvar `vsync`) | C: `graphics_system.cpp` 150-170; M: median frame 16.7 ms | no | — | a faster vblank speeds up the whole game (frame-counted) |

#### Intentional design timing (not latency)

| # | rule | timing | evidence | removable? | how | what changes |
|---|---|---|---|---|---|---|
| G1 | start-from-rest acceleration (start clips) | RequiredMove at 0 ticks; position moves ≥1 cm after 3-5 ticks and 5 cm after 13-19 ticks (practice ground) | M: k4 `pollwatch.csv` `s_pos`; D: movement-and-animation.md (2-21 frames to 5 cm) | yes, but it is animation | data patch to the start-clip play rate / blend (cross-fade 30 clip frames, play-rate ramps 10/15) | snappier but less natural starts; foot sliding |
| G2 | charge (power) | `power = min(t, 1.25 s) / 1.25`: Finesse below 0.15 (about 11 ticks), Medium from 0.15, Powerful from 0.70 (52.5 ticks) | D: controls-and-shot-selection.md §5 | **must keep** | — | the charge window *is* the shot power |
| G3 | swing commit | on the **release** of the shot button (0 ticks, M: `s_btn_rel@0`), or automatically 12 ticks before contact if still held (`PT+0x740`, `fn_88662458`) | D: controls-and-shot-selection.md §4, §7; timing-and-fatigue.md | keep (design) | data `cfg+0x8C0` | the commit point sets timing quality (ideal = 20 ticks before contact) |
| G4 | request state `0x93E5…` needs `ctrl+0x38 > 0` | 1 tick in the state before the auto-swing synthesis | D: runtime-answers-b.md (R20); C: `fn_886B3CF8` | keep | — | only the synthesized auto swing waits; a human press latches in state AFAF at once |
| G5 | pre-hit movement freeze | 20 ticks latched; a release before 10 = stop (`fn_8866F740`, `cfg+0xA88/0xA8C`) | D: TUNING.md | **owner decision** | data patch `04_RepositioningSettings.yaml` `#98294782`, `#5f4a986d` | the player keeps steering during the swing set-up; positioning gets easier |
| G6 | autoswing deferred query windows | 5/8, 10/20, 15/20 ticks (`PT+0x6D0..0x6E4`); gate `PT+0x5C0` (40) | D: TUNING.md | keep | data | auto-swing reach and assist |
| G7 | serve | input lockout 30 ticks (`cfg+0x9A8`); auto serve 480; hit 12 before contact (`PT+0x744`); ideal release 20 before contact | D: controls-and-shot-selection.md §9 | lockout: **owner decision** | data `cfg+0x9A8` | a shorter lockout lets a held button from the previous point start the toss |
| G8 | sideways-push cancel | 40 ticks after the stamp | D: TUNING.md | keep | data | AI and repositioning behaviour |
| G9 | reaction delay | humans 0; AI 0-15 ticks | D: GAMEPLAY.md | — (human = 0) | — | — |

### 1.3 Measurement: scripted presses, run k4

A key script presses keys through the real UI-thread path (`InjectKey` → `CallInUIThread`) at known
swaps. In the practice ground it does: D 40, J 30, Shift+W 40, A then A+D (SOCD), J+Space 2, A 40, I 10.
The keyboard driver logs every poll (`input.csv`). `TS4_POLL_WATCH` reads the game state **on
the simulation thread inside each poll**, before that tick's mapper and step.
- A field that differs in poll row i+1 was changed by tick i (`@0` = the tick that read the key).
- Output of `python3 tools/recomp/latency_report.py work/recomp/rc3k/run/k4`, per-tick section:

```
swap  1330 buttons 0x0000->0x0000 lx 0->32767 | s_stick_move_x@0 s_stick_move_y@0 s_polar_power@0 s_req_power@0 s_req_dir@0 s_pos.x@0 s_pos.z@0
swap  1370 buttons 0x0000->0x0000 lx 32767->0 | s_stick_move_x@0 s_stick_move_y@0 s_polar_power@0 s_req_power@0 s_req_dir@0 s_pos.x@0 s_pos.z@0
swap  1430 buttons 0x0000->0x1000 lx 0->0 | s_btn_lvl@0 s_btn_press@0 s_risk_shot@0 s_pos.x@0 s_pos.z@0
swap  1460 buttons 0x1000->0x0000 lx 0->0 | s_btn_lvl@0 s_btn_rel@0 s_risk_shot@0 s_pos.x@0 s_pos.z@0
swap  1620 buttons 0x0000->0x0000 lx 0->-32767 | s_stick_move_x@0 s_stick_move_y@0 s_polar_power@0 s_req_dir@0 s_pos.x@0 s_pos.z@0
swap  1640 buttons 0x0000->0x0000 lx -32767->32767 | s_stick_move_x@0 s_req_dir@0 s_pos.x@0 s_pos.z@0
swap  1661 buttons 0x0000->0x0000 lx 32767->0 | s_stick_move_x@0 s_stick_move_y@0 s_polar_power@0 s_req_dir@0 s_pos.x@0 s_pos.z@0
swap  1720 buttons 0x0000->0x1000 lx 0->0 | s_btn_lvl@0 s_btn_press@0 s_btn_rel@2 s_trig@0 s_risk_shot@0 s_pos.x@0 s_pos.z@0
swap  1722 buttons 0x1000->0x0000 lx 0->0 | s_btn_lvl@0 s_btn_rel@0 s_trig@0 s_risk_shot@0 s_pos.x@0 s_pos.z@0
swap  1782 buttons 0x0000->0x0000 lx 0->-32767 | s_risk_shot@3 s_stick_move_x@0 s_stick_move_y@0 s_polar_power@0 s_req_power@2 s_req_dir@2 s_pos.x@0 s_pos.z@0
swap  1822 buttons 0x0000->0x0000 lx -32767->0 | s_stick_move_x@0 s_stick_move_y@0 s_polar_power@0 s_req_dir@0 s_pos.x@0 s_pos.z@0
swap  1882 buttons 0x0000->0x8000 lx 0->0 | s_btn_lvl@0 s_btn_press@0 s_btn_rel@10 s_risk_shot@0 s_pos.x@0 s_pos.z@0 s_charge_frames@0
swap  1892 buttons 0x8000->0x0000 lx 0->0 | s_btn_lvl@0 s_btn_rel@0 s_risk_shot@0 s_pos.x@0 s_pos.z@0 s_charge_frames@0
```

What the output shows:
- **Every key change reaches the game state in the tick that reads it.** Fields marked `@2`, `@3`
  or `@10` are later, separate changes (for example the release edge 10 ticks after the I press).
- **SOCD:** A then A+D gives `lx -32767 → 32767` (last wins).
- **Walk (Shift+W):** Stick_Move Y and polar power read **0.500005** from the first tick. This is
  `walk_power` 0.5 after the game's 0.4 dead zone, so the compensation is exact.
- **Charge:** for I (Y, lob) the charge counter `S+0xDFC` starts at once. For J (A, flat) it did
  not start in the practice ground, because the request machine was in another state there. This
  is a game state, not input.

**Per-swap aliasing.** The per-swap watch (`watch.csv`, read by a host thread right after each
`VdSwap`) showed match_frame steps of 0/1/2 per swap. In k2 the counts were 1:1405, 0:448, 2:436.
k2 also gave a 0/+1 latency for some events.
- That is aliasing: the host read races the simulation thread.
- The simulation is in lockstep with frames: 2,598 ticks over 2,598 swaps in k2, and +1 on 3747 of 3748 polls in k4.
- The early conclusion that the simulation ran on its own clock (an extra 0-1 frame) was wrong.
  The per-poll watch replaces it.

**Wall-clock waits.** Key-to-first-poll wall times are 0.3-17.6 ms in normal frames (k2). Some
k4 waits are about 0.7 s, because the frame after a drawn frame (`REX_DRAW_EVERY=10`) takes that
long on lavapipe. That is an artifact of software rendering, not of the input path.
Frame times: p50 16.6 ms, p90 35.1 ms, p99 880 ms (k4).

### 1.4 Totals

Press to game state (keyboard, today, M):
- Latency is L1 + L2 = **0.5 ms + 0-16.7 ms (mean 8.3 ms)**.
- There are 0 extra ticks inside the game.
- **The game adds no input latency on top of its own 60 Hz tick.**

Press to photon (E, not measured; needs a real GPU and display):
- Tick processing, then the render of the same frame: about 0.5-1 frame (L7 may add 1).
- GPU work, with at most 1 frame in flight: 0-1 frame (L8).
- Present: IMMEDIATE 0 (L9).
- Scanout: about 0.5 frame.
- Total: **about 2-3.5 frames (35-60 ms) today.**
- With the designed fixes L7/L8, and L2a for gamepads: **about 1.5-2.5 frames (25-40 ms).**
- The floor at a 60 Hz tick is about 1.5 frames.

The intentional rules (G1-G9) come on top of this. The visible ones:
- start-from-rest movement: 3-5 ticks to 1 cm, 13-19 ticks to 5 cm;
- swing commit: on release, 0 ticks;
- pre-hit freeze: 20/10;
- serve lockout: 30.

## 2. Keyboard-first input (implemented)

### 2.1 Pieces

| file | role |
|---|---|
| `tools/recomp/rexproj/src/ts4_keymap.h` | portable core (C++17, standard library only): action set, key names (Windows VK and DOM `event.code`), config parser, `Mapper` (keys → XInput pad), SOCD, walk, VK_PAD keystroke codes. No ReXGlue or SDL dependency, so it compiles unchanged for the browser |
| `tools/recomp/rexproj/src/ts4_kbd_driver.h` | ReXGlue `InputDriver` + window listeners. It builds the pad at poll time, queues keystrokes, handles focus loss, logs, and offers `InjectKey` for test scripts. `CreateKeyboardFirstInputSystem`: SDL pads, then the keyboard pad, then the Nop driver |
| `tools/recomp/rexproj/ts4_keys.txt` | default bindings (= built-in defaults, checked by the unit test) |
| `tools/recomp/rexproj/src/ts4_app.h` (changed) | the keyboard-first system is the default input. Adds `TS4_KEY_SCRIPT`, `TS4_SWAP_LOG`, `TS4_POLL_WATCH` |
| `tools/recomp/rexproj/src/ts4_script.h` (changed) | script tokens `k:<Key>` for key scripts |
| `tools/recomp/tests/test_keymap.cpp` | unit test for the core |
| `tools/recomp/rexproj/build_host.sh` | rebuilds only the host executable into `work/recomp/rc3k/rex` in about 10 s. It reuses rc2's generated code and DLL libraries and does not write to rc2 |
| `tools/recomp/rexproj/kbd_latency.txt`, `watch_input.txt` | latency key script and watch list |
| `tools/recomp/latency_report.py` | report from a run directory (standard library) |
| `tools/recomp/gdb_input_order.py` | gdb script: thread and call order of poll, mapper, step, render, swap |

ReXGlue itself is not patched. The keyboard driver plugs into the public `InputSystem` through
`AppConfig::input_factory`, so no patch was needed.

### 2.2 Behaviour

- **Polled as late as possible.** `GetDeviceState` computes the pad from the current key set
  inside the game's own `XamInputGetState` call, on the game thread. There is no host-side queue
  and no snapshot taken earlier in the frame.
- **No smoothing, no ramps.** Each direction is 0 or full.
- **Sticks.** 8-way, on the unit circle: a cardinal is ±32767 and a diagonal is ±23170 on each
  axis, so a diagonal gives game power 1.0, not 1.41. The game normalises to the circle anyway.
- **Walk/precise modifier (Shift).** Scales the raw magnitude to `dz + (1 - dz) * walk_power`, so
  the game sees exactly `walk_power` after its 0.4 radial dead zone (M: 0.500005).
- **SOCD.** `last` (default; the last-pressed opposite key wins), `neutral` or `first`. Re-pressing
  a key that is already held (OS auto-repeat) does not change its order.
- **Taps shorter than a tick.** A key pressed and released between two polls is ORed into the next
  poll once, for buttons and triggers. Without this a fast tap can be lost, which matters for the
  START taps in the front end.
- **Packet number.** It increments only when the state changes, as XInput does.
- **Keystrokes (`XamInputGetKeystroke`, menus).** Filled at key time (VK_PAD codes, triggers,
  thumb directions) into a 64-entry queue, so menu presses are not lost between polls.
- **Focus loss** releases every key.
- **Other devices.** SDL gamepads keep working. Slot assignment puts the keyboard pad on user 0
  when no pad claims it.
- **Switches.** `TS4_KBD=0` restores ReXGlue's default input. `TS4_INPUT_SCRIPT` still selects the
  scripted pad.

### 2.3 Default bindings

The action set comes from `data/gameplay/input_map.yaml` (see docs/gameplay/input-to-shot.md §2.4).

| pad control | game meaning | keys |
|---|---|---|
| left stick | move; aim while charging (depth = stick power) | W A S D |
| walk modifier | half deflection (precise aim, walk) | Shift |
| A | Flat shot; menu confirm | J, Enter |
| B | Topspin; menu back | K, Backspace |
| X | Slice (Risk + X = drop shot) | L |
| Y | Lob | I |
| RT | Risk shot | Space, O |
| LT | Risk + inside-out request | U |
| RB | Rush / net / fast reposition / serve and volley | E |
| LB | Speed swing / baseline reposition | Q |
| right stick | serve gestures | arrow keys |
| START / BACK | pause, Press START / Hawk-Eye challenge | Escape, P / Tab |
| D-pad, LS, RS | unbound | — |

The D-pad is left unbound because Title Update 1 reads the left-stick channel from "any" (stick or
D-pad). Binding the D-pad would also move the player.

### 2.4 Rebinding

Load order: `TS4_KEYS=file`, else `ts4_keys.txt` in the working directory, else built-in defaults.
The format is one line per control: `control = key, key`.
- `none` leaves a control unbound.
- Options: `walk_power`, `dead_zone`, `socd`.
- Key names: `A`-`Z`, `0`-`9`, `F1`-`F24`, `Space`, `Shift`, `Up`, and so on, or DOM codes
  (`KeyW`, `Digit1`, `ArrowUp`, `ShiftLeft`).
- Errors are reported with the line number, and the defaults stay in force.

### 2.5 Mouse

Mouse input is not implemented. The design: relative mouse motion on the right stick, decayed per
poll, for serve gestures. Buttons could be bound as keys `Mouse1`/`Mouse2`. It is optional and not
needed for play.

### 2.6 Browser port

`ts4_keymap.h` has no platform code. In the browser build:
1. DOM `keydown`/`keyup` → `VkFromName(event.code)` → `Mapper::KeyDown/KeyUp`.
2. Ignore `event.repeat`, and call `preventDefault` for bound keys.
3. `blur` → release all keys.
4. The `XamInputGetState` shim calls `Mapper::Compute()` when the game polls, as the native
   driver does.
5. Bindings are stored in `localStorage` as the same text format.
6. Latency: `requestAnimationFrame` presents in a FIFO-like way (about 1 extra frame compared with
   IMMEDIATE). Run the guest on a worker and keep the key set in a `SharedArrayBuffer`, so polling
   does not wait on the main thread.

## 3. Designed, not implemented

1. **SDL gamepad staleness (L2a).** ReXGlue patch `0007` (0006 is taken by the RC3 file-access log).
   In `SDLInputDriver::GetDeviceState`, call `SDL_UpdateGamepads()` under the driver lock on the
   polling thread instead of queueing `SDL_PumpEvents` on the UI thread, then read the axes and
   buttons with `SDL_GetGamepadAxis/Button`. SDL3 allows these calls off the main thread; check
   that on Windows. Removes 0-1 tick for pads; keyboard is unaffected.
2. **Render hand-off (L7).** First find out whether the render thread draws the live PlayerState
   or a copy:
   - Put a read watchpoint on a bone or position block that the render thread uses.
   - Or take one capture per frame while a key is held (D at a known poll), and compare the frame
     in which the player first moves with the tick in `pollwatch.csv`.
   If a copy exists, override the copy so that the render uses tick N.
3. **GPU queue (L8).** Override `fn_88295D00` (function override in the rexproj, as done for other
   `ts4_*` functions) to block on the current fence instead of the previous one, behind a cvar.
   Removes up to 1 frame. Costs CPU/GPU overlap.
4. **Present mode.** Expose `vulkan_allow_present_mode_immediate/mailbox` in the user config with
   IMMEDIATE as the default. Document that FIFO costs 1-2 frames.
5. **Intentional timings (G1, G5, G7).** Data patches through the existing gameplay value pipeline
   (`data/gameplay/`, docs/data-patching.md). Only if the owner asks (section 5).

## 4. Evidence

Tools:
- clang++ 18.1.3 (Ubuntu);
- cmake 3.28.3, ninja 1.11.1;
- gdb 15.1;
- Python 3.13.18;
- ReXGlue 546a082 with patches 0001-0005;
- repo HEAD 68b9556 plus the working-tree changes listed in section 2.1;
- lavapipe, 4 shared cores.

Commands:

```
# unit test (prints "ok")
clang++ -std=c++17 -O1 -Wall -Wextra -I tools/recomp/rexproj/src tools/recomp/tests/test_keymap.cpp -o /tmp/test_keymap
/tmp/test_keymap tools/recomp/rexproj/ts4_keys.txt

# host build (separate dir, reuses rc2's generated code and DLL libraries)
tools/recomp/rexproj/build_host.sh            # -> work/recomp/rc3k/rex/build/ts4

# run k4: own network namespace (two ts4 instances collide on the game's listen socket)
R=$PWD
TS4_WORK=$R/work/recomp/rc3k/w   # shim: rc2/rex/build -> rc3k build, rc2/rex/game -> real game dir
TS4_ISO=... TS4_KEY_SCRIPT=$R/tools/recomp/rexproj/kbd_latency.txt \
TS4_SCRIPT_LOG=OUT/script.csv TS4_INPUT_LOG=OUT/input.csv TS4_SWAP_LOG=OUT/swaps.csv \
TS4_WATCH=$R/tools/recomp/rexproj/watch_input.txt \
TS4_POLL_WATCH=$R/tools/recomp/rexproj/watch_input.txt TS4_POLL_WATCH_OUT=OUT/pollwatch.csv \
TS4_SHOT_EVERY=1000 TS4_SHOT_RETRY_MS=0 TS4_EXIT_AT_SWAP=5200 REX_DRAW_EVERY=10 \
unshare -n tools/recomp/rexproj/headless.sh OUT 900

# report
python3 tools/recomp/latency_report.py work/recomp/rc3k/run/k4

# thread order (attach after the tests; Python gdb script with 6 breakpoints, stops after 400 hits)
gdb -p <ts4 pid> -batch -x tools/recomp/gdb_input_order.py > work/recomp/rc3k/run/k4/gdb_order.txt
```

`tools/recomp/gdb_input_order.py` sets breakpoints on `sub_888854B0`, `sub_88910F50`, `sub_886C1ED8`, `sub_88295D00`,
`sub_8875EB68` and `sub_8857B170`. Each hit prints the time, the label and `gdb.selected_thread().ptid[1]`.

Evidence files (work/, not committed):

| file | bytes | sha256 |
|---|---|---|
| run/k4/input.csv | 193799 | `7534fdf1b05d250abc95199ef64128fc9b06fa3aa00c4909da69906d25103895` |
| run/k4/pollwatch.csv | 1007670 | `ddaeb789a936ce1ed2a9a5a9e55ff2ba11fc561bf90a6c7bf98668b9441690f5` |
| run/k4/watch.csv | 929407 | `005ead27e648db0761341f0c26df48aaf2f72d8e88b673056a7903868cb6ab94` |
| run/k4/swaps.csv | 67003 | `52f20fb53e360e7f2c3b9c65910cd70e0fa8e19ba68e831eb51eb36729b86e26` |
| run/k4/script.csv | 52 | `021b9bb4fb480b14fe7945e9c2c85551b2ba327e56b2ed5eda555ab52e52ee3f` |
| run/k4/frames.csv | 4281 | `7f9f7ee307037f6bbbf595913f59fb56eda6c7112fbd5e97cceacc4f01d84f9c` |
| run/k2/input.csv | 146440 | `c38501726dc590a0f9f6516fc7764fb96b25765264b12e71f73fea81701a1b80` |
| run/k2/watch.csv | 663981 | `6360b73ef121c1e21e0ba308bb0695695dc342fc3e9e191c82f6362d4983d208` |
| run/k2/swaps.csv | 48818 | `a962803b80f41c56274531e3de95de9307f6cd79cf7d3c49b71d940254007703` |
| run/k2/script.csv | 52 | `e16a0ddae81f133336522a9a0dcf93fa4882f0824fc8235b3087240755adb0fc` |
| run/k4/gdb_order.txt | 14552 | `09874501e15c42f97165a02e10d77ac2d87cfbc523c007a20587e28dbda8ff0f` |
| host ts4 (rc3k build) | — | `ca89cec1279959e128819b9f8630309a8e6e90039dff88c9f47ae89a7deb5ba6` |
| libts4_Swing_DLL.so (rc2, unchanged) | — | `4728bb6e6dacf1db4ba38dcb3e8e9987bced1df6dbaf4fae42d0fe3de664f053` |

All paths above are under `work/recomp/rc3k/`, except the two binaries. Run k4 was stopped at swap 4800, after the tests (swaps 1330-1892) and the gdb capture (from swap 1980), and the k4 files were hashed after the stop.

Runs that failed:
- **k1** stopped at the blue front-end background. Two causes:
  - The START taps came before the game's first keystroke poll. Taps are now latched, and
    keystrokes are queued at key time.
  - A second ts4 was holding the game's listen port (`NetDll_bind` failed). Runs now use
    `unshare -n`.
- **k3** stopped at the same screen. The first poll came at swap 345 instead of 297, so no START
  tap was left for the press-start screen, which is polled after a loading gap: swap 535 in k2,
  597 in k3. `kbd_latency.txt` now sends one more START tap at swap 450, which is latched until
  that poll. k4 reached the practice ground at swap 1180.

## 5. Open questions for the owner

1. **Pre-hit freeze (G5, 20/10 ticks).** Keep it, shorten it, or remove it? It is the largest
   "the player ignores my stick" effect.
2. **12-tick auto-commit (G3).** Keep it? It defines late timing for a held button.
3. **Serve lockout (G7, 30 ticks).** Keep it?
4. **Start-clip acceleration and cross-fades (G1).** Keep the retail feel, or make it snappier
   with a data patch?
5. **GPU queue override (L8)** and **SDL pad patch (L2a)**: build them? Both are invisible to gameplay.
6. **Defaults.** Are the key bindings, SOCD = last and walk = 0.5 the ones wanted? Should
   sub-tick taps be latched (current behaviour)?
