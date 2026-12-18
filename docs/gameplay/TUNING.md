# Tuning guide: what to edit for each thing a player feels

For each player-felt quantity this lists the data values that control it, their shipped values
(retail disc, `Settings.bin` sha256 `55cb175d...a0167`, `Expressions.bin` sha256
`fd3bc49b...dee9`) and how to change them. The mechanisms are in [GAMEPLAY.md](GAMEPLAY.md).
Values marked "code" are constants in `Swing_DLL.dll`. Data patches cannot change them.

## 0. Workflow

**Settings / State / other XBin files.** Every scalar is a row `[file offset, type, value, path]`
in `data/gameplay/tunables/<File>/NN_<member>.yaml`. Copy the YAML, edit the `value` column only,
then:

```sh
python3 tools/ts4data/patch_tunables.py my/Settings/02_PlayerSettings.yaml \
        --cache work/disc/cache --out work/patched --rebuild        # or --iso IMAGE.iso
python3 tools/ts4_iso_patch.py IMAGE.iso work/patched/game --arc Core.arc=work/patched/Core.arc
```

The tool checks the source sha256, each row's offset, type and path, and the byte diff. Use
`--dry-run` first. For the Title Update state, dump with `tools/ts4data/dump_tunables.py --tu`
(TU1 files replace the disc copies when TU1 is installed; title-update-balance.md).

**Analyser graphs (`Expressions.bin`).** Use `tools/ts4_analyser_patch.py EXPRESSIONS PATCH.json
OUT` with a JSON patch keyed by graph name or hash and node index. Curves are ramps; the game
recomputes each key's slope at load, so **edit `x0`, `x1`, `y0` and the end value, not the stored
slope** (graphs-decoded s2). Find graph and node numbers in `data/gameplay/graphs.yaml` and
`graphs-catalogue.md`. Evaluate before and after with `tools/ts4_shot_error.py` (shot error) or
`tools/ts4_analyser.py`. Only the first copy of a duplicated graph is live (graphs-decoded s5).

Paths below are relative to `data/gameplay/tunables/Settings/` unless noted.

## 1. Shot power and charge

| quantity | value(s) | where | notes |
|---|---|---|---|
| hold time to full charge | 1.25 s (75 frames) | code `g_ts4_script_constants+0x55C` = 1.25; divisor `EngineConfig/@Frequency` = 60 (`GameplayInterface`) | changing the frequency changes the whole clock; do not |
| tier thresholds | Finesse < 0.15, Medium < 0.70, Powerful >= 0.70 (12 / 53 frames) | graphs `Finesse`, `Medium`, `Powerful` (one curve each) | patch the curve's `x0`/`x1` |
| auto-commit lead | 12 frames before contact | `02_PlayerSettings.yaml` `0x8E4 /baaa713d` (PT+0x740) | also the moment the planner runs |
| speed of each row | template curves | `11_ShotPalette.yaml` (37 template rows, `/ShotDef[i]/ShotConfig/...`), readable in `data/gameplay/ball_templates.yaml` | ball-physics s1, s11 |
| shot power curves | 4 lists, x 0..1.25 | `16_a957f922.yaml` (cfg+0x8FC..0x920) | tunables-catalog s3 |
| AI charge | `min(PressAndHold, frames/75)` | AI `ShotComponents.PressAndHold` mix graphs | ai-inputs s5 |
| InstantRocket | curve cfg+0x914 = default keys (no effect); graph 248 skill lerp (+0.03..0.04 PF) | `16_a957f922.yaml`, graph 248 | G8, controls s18.6 |
| powerful-shot stamina cost | 25 x PF per Flat/Slice/TopSpin Powerful or powerful serve (not Lob) | graph 10 FatigueIngame (data); which rows count is code (`fn_8865FA70`) | timing-and-fatigue s2b |

### 1a. Swing modes and special swings (G8; data vs code)

| what | data | hard-coded |
|---|---|---|
| rule rows per mode x class (category, alt, condition, skill, EasyAutoSwing) | `02_PlayerSettings.yaml` SwingSelectionCategory, PT+0x4D8..0x5AF (`shot_tree.yaml swing_category_rules`) | which mode is used (human release vs held, AI always Normal), class keys (`fn_886872A0`) |
| condition thresholds | PT+0x1B0 / 0x1B4 reach speeds, PT+0x5BC..0x5C8 timing, PT+0x6F0 corridor 300 cm | Fatality power 0.15 (`lbl_880D0934`), VolleyForward 450 / 600 (script constants) |
| autoswing windows | PT+0x6D0..0x6E4 (5/8, 10/20, 15/20); PT+0x5C0 gate (-1 = 40 frames) | the gate's other terms (`fn_8866B5B8`) |
| auto-commit | PT+0x740 swing 12, PT+0x744 serve 12 | |
| AI release | PT+0x6F4 18 frames; Fatality-first by difficulty graphs 139/140 | +10 with S+0xBD2, 20 for fast balls |
| fast-ball flags | PT+0x110..0x12C (65/35/50 frames, 300/200/250 cm) | sample height < 240 cm (script constant) |
| evaluations | graphs 168, 173-177, 179 (Expressions) | |
| what a category does to the ball | graph link ports (Fatality, #0698037d, #f2885ba2, ...) | |
| Fatality clips | AnimationsDB (37 per setup; FH only; "Shoulder" is a name, not a Height qualifier); entry only from Idle_Baseline, Steps_FH, Backsteps, Sidesteps, Backsteps_FH in the transition matrix (runtime-answers-b R21; `animation_rules.yaml`) | |


## 2. Timing

| quantity | value(s) | where | notes |
|---|---|---|---|
| perfect release | 20 frames before arrival | `02_PlayerSettings.yaml` `/SwingTimingSelectionList/Baseline/5ae85f27/848c2a13/Range[k]` (0x2B420..) and `.../Volley/...` | shift every `InStart/InStop` to move the sweet spot |
| timing scale | ±0.25 per 5 frames (volley ±0.3) | same rows, `OutStart/OutStop` | larger outputs = harsher |
| timing ability | inert (worst = best) | `.../5ae85f27/BestAbility/Range[k]` | make it differ to let the TimingAbility graphs matter |
| contact reference | 50 cm | `0x790 /SwingTimingSelectionList/Baseline/6d669a99`, `0x7AC .../Volley/6d669a99` | |
| safe window | `|t| < 0.3` | fault graphs' timing curves (graph 292 FlatPower and siblings) | see s3 |
| GoodTiming window | 0.3 .. 0.8 with skill | graph `GoodTiming` | affects the swing rule outputs, not the fault roll |
| serve timing | per-animation curves | `/SwingTimingSelectionList/Serve/Animation[i]/Timing/Range[k]` | controls s9.3 |
| AI timing | per difficulty | `00_AI.yaml` TimingExpression graph key per `Difficulty[]` + that graph | |

## 3. Errors (in / out / net)

| quantity | value(s) | where |
|---|---|---|
| base control | 0.8 | each fault graph's CONST node (graphs-decoded s11.2) |
| late vs early | late about 2x | fault graphs' `easy/hard/easy2/hard2` timing curves |
| forgiveness of small errors | dead zone 0.15 | the `dz` curve (last two curves of each fault graph) |
| stat weight | hand stat halves the penalty | strong- vs weak-hand curve pairs |
| situation penalties | running 300..600 cm at 3..6 m/s to -0.5, full charge -0.15, fast ball -0.6 (input `#1407106c` S+0x770 = the incoming ball speed in km/h, written every non-serve shot by `fn_88695640`, so **live**; runtime-answers-a R1, OPEN 1.10), fatigue -0.3 | the penalty curves of the control sum |
| per-shot ceiling | `ErrorResolution` Min/Max, **Good row only** (0 / 1 for most shots) | `11_ShotPalette.yaml` `/ShotDef[i]/ShotResolution/ErrorResolution/Good/Min,Max`; the VeryGood/Normal/Bad/VeryBad rows are never selected in retail (OPEN 1.9). Power and aiming scales likewise use `PowerResolution/Good` and `AimingResolution/Good` |
| net vs out | low contact (< 90..100 cm) goes to the net | net graphs' height ramps |
| let chance | 0.02 fading to 0 | graph `LetProbability` |
| net / let aim heights | 80 / 90 cm | `01_ShotResolutionSettings.yaml` cfg+0x134/0x138 |
| out distance past the line | 3 cm | code (`fn_886807C0`) |

`python3 tools/ts4_shot_error.py ... --class FlatPower --set hit_y=90 ...` prints P(error) for a
scenario before and after a patch (graphs-decoded s11.3).

## 4. Aim precision

| quantity | value(s) | where | notes |
|---|---|---|---|
| target quads | 25 configs x 4 zones x 4 quads | `14_b50def25.yaml` `/AimingConfig[i]/<zone>/ZoneInput/QuadList/AimingQuad[q]/Coord[c]` (readable: `data/gameplay/aim_tables.yaml`, `aim_tables.txt`) | q2 = lines, q3 = 3 m out; move q2 inward for safer aim |
| zone blending | VolleyDistance 300, BaselineDistance 1300, SideDistance 350 / 550 | same file, `/AimingConfig[i]/VolleyDistance` etc. | |
| aim efficiency (human) | graph 196 `5c66a7c5` (FinalEfficiency) and each class's aiming graph | Expressions | 1 = reaches the lines |
| aim efficiency (AI) | difficulty graph `7bcf55ee` | `00_AI.yaml` key + graph | |
| depth scatter | DeepDeviation 0..310 cm | each class's aiming graph output | |
| doubles alley | 137 cm | code `g_ts4_script_constants+0x644` | |
| stick dead zone | 0.4 radial | `15_PaddleSettings.yaml` `/Paddle[0]/898866c8/Axe[k]/DeadZone` | |

Regenerate the readable dump after an edit with `python3 tools/ts4data/aim_tables.py --settings
<patched Settings.bin> --out ... --tables ...`; `ref/gameplay/aim.c` reproduces the target.

## 5. Ball speed, spin and bounce

| quantity | where |
|---|---|
| launch speed, flight time, apex, spin per row | `11_ShotPalette.yaml` template rows; meaning per field in ball-physics s1; readable `data/gameplay/ball_templates.yaml` |
| drag | template `T` (0.04..0.0525) over ball `a4` = 0.06 (`State` `MainBallState`) |
| bounce response | template bounce tables `row+0x58..` (ball-physics s6) |
| court bounds and lines | code and ball block (ball-physics s7) |
| net height | Settings `ShotResolutionSettings/NetLetSettings/NetCurve` (file 0x28B44; `01_ShotResolutionSettings.yaml`): 86.5 cm at the centre to 97 cm at \|z\| >= 600, sampled at the planned crossing (runtime-answers-c R5; ball-physics s2). Data only |

Surfaces do not change ball physics; a per-surface bounce needs a code hook (surfaces.md).

## 6. Movement and reach

| quantity | value(s) | where |
|---|---|---|
| Rush / Jog choice | validity tables, min distances 400 / 2000 / 175 cm | `02_PlayerSettings.yaml` `/HitPositionSelection/MovePattern/SelectionList/*` (PT+0x270/284/298) |
| run speed limit (human) | 10 m/s | `02_PlayerSettings.yaml` `0x3D4 /HitPositionSelection/6b347916/Rush/Reachability/MaxSpeed` (PT+0x230) |
| run speed limit (AI) | 4, 5, 6, 8, 9..10 m/s by level | `00_AI.yaml` `/AISettings/51b273d0/AIStyle[s]/Difficulty[d]/41d66350` |
| walk vs run override | table PT+0x34C | `02_PlayerSettings.yaml` |
| reach | `ReachBall` 8.0 / 300.0 (GE2: no code reader of DoubleSettings 0xC24..0xC54 found, repositioning.md s4; I: unused) | `08_DoubleSettings.yaml` |
| no-drift-wide rule | 40 frames, 100 cm off centre (x 1.0), sideways 60-120 deg | `04_RepositioningSettings.yaml` `/29eac4a0/35f11e7b` (0xAA4), `/29eac4a0/d446f64c` (0xAA8); TU1 adds `/29eac4a0/e26ae391` (latched form); angles are code constants (OPEN 6.5) |
| RB fast reposition zone | x > -500 cm, transition gap > 5 frames | `04_RepositioningSettings.yaml` `/RepositioningPointSettings/8154a27b` (0xA98), `/7440a9da` (0xA8C) |
| RB near-net speed scale | 1.15 | graph 37 `VolleySpeedCoef` (CONST; writes S+0x39C, whose State image starts at 1.0) |
| repositioning points (singles) | net (300, hit_z/6), baseline (1300, -hit_z/12); play mode 1: x from `/RepositioningPointSettings/00fb8872`, `/2c987b2e` | graph 116 `RepositioningPointSingle`; `04_RepositioningSettings.yaml` (file 0xA64/0xA68); `data/gameplay/repositioning.yaml` |
| human net-rush rule | baseline box x -1100..-700, z -400..400; stick within 40 deg; net point farther than 175 cm (AI: arrived within 175 cm); no event under 20 frames | `04_RepositioningSettings.yaml` `/bad7533a/*`, `/324f5246`, `/0081913b`, `/98294782` (file 0x9E4..0xAAC) |
| doubles wait points | net 300 cm and baseline 1200 cm from the net, z ±300 | **code constants** in `.rdata` 0x880FC9B0..0x880FCA20 (DLL patch; `DoubleSettings` has no reader) |
| replan check | 40 cm lateral, along-line windows (-30, 0) / (-20, 30), 10 frames | code constants (pool +0x404/+0x79C/+0x42C/+0x134) |
| state-15 volley choice | depth 700 cm, corridor 225, stick power 0.4, angle window table | code (pool +0x82C/+0x4EC/+0x118); table `02_PlayerSettings.yaml` PT+0x1EC (`InputNotation/e7c89177/Range`) |
| Steps max speed | data value is lost: code writes 3.0 back into PT+0x210 after each raised (6.0) search | code (pool +0x4C / +0x1D8); change the code constant, not the data |
| AI post-swing stand-still | `#6e33662f` frames (about 16-24) | the RepositioningComponents mix graphs (117..137) |
| swing clip fit | contact window 0..20 ticks (reach), -5..15 (miss); racket-point box 60 x 60 cm (reach), 60 x 80 (miss); nearest clip wins (no weights); prep clips widen to 60..100 cm with root displacement 150..600 cm | `02_PlayerSettings.yaml` PT+0x3CC..0x3E8; widening constants in code (stats-swing-clipfit s4) |
| serve position limits | `ServiceConstraint` MinZ 40 / MaxZ 375 cm | `05_MoveConstraintsSettings.yaml` |
| animation speed with vigor | RushSpeedCoef, SwingSpeedCoef graphs | Expressions |

### 6b. Movement responsiveness delays (G9; movement-and-ai E.7, movement-and-animation s7)

| delay | value | kind | where to change it |
|---|---|---|---|
| stick dead zone | 0.4 radial | data | input mapper (controls s3) |
| stick filter | off (EMA τ 0.6 × 10..30 frames if switched on) | data flag | Settings.bin input item byte +0x1E (file 0x2C514 record); weights 10 / 30 / 0.6 beside it |
| stick → RequiredMove → request | 0 frames (the InputMapper update runs before the per-instance step inside `fn_886C27F8`, runtime-answers-d R18, C; whether the pad driver `fn_888854B0` polls before it in the same frame is open) | hard-coded call order | `fn_886C15A0` |
| human reaction wait | 0 | hard-coded (zeroed record, AI-only writer) | `profile+0x1DC`, `fn_886A7AC8` / `fn_886B81E0` |
| AI reaction wait | 0-15 frames | graph output | positioning graphs 141-145, 147-150, 155 (4th output) |
| pre-hit freeze | 20 frames latched, release before 10 = stop | data | `04_RepositioningSettings.yaml` `#98294782` (cfg+0xA88), `#5f4a986d` (cfg+0xA8C); power test 0.1 is pool +0x2AC (code) |
| net-rush refusal near the opponent's hit | 20 frames, only when changing into mode 2 | data | same `#98294782` (shared with the freeze) |
| start acceleration | 2-21 frames to 5 cm, 24-62 to 1 m | clip property | AnimationsDB ExtractPosition track of the cycle clip and its TE[0] entry phase |
| stop | 41-72 frames, 22-153 cm | clip property | Tr_*_To_Stand_Std root tracks |
| reversal overshoot | 27-142 cm, back past the start after 39-96 frames | clip property | Tr_Jog_*/Tr_Sidesteps_* reversal clips |
| swing tail | Out window +36 (groundstroke), +38 (volley) frames after contact | clip property | TransitionEvent[1].Position per swing clip |
| pose cross-fade | linear, 30 clip frames (I: 0.5 s at 60 Hz) when the request asks for a blend, else none (runtime-answers-d R16, C) | hard-coded | constant `0x880D139C` (`0x880D0F70 + 0x42C`), read by `fn_886DCFF8` and `fn_886DDED8` |
| play-rate ramp on transitions | 10 / 15 frames on 4 rules | data | TransitionRuleList Allow Parameters BlendIn/BlendOut |
| speed override hysteresis | 0.4 | hard-coded | pool +0x118 |
| Turn hold / Stop wait (planner) | 10 / ≥ 4 frames | hard-coded | `fn_886B8468` P+0x128, state 8 |

## 7. Fatigue and vigor

| quantity | value(s) | where |
|---|---|---|
| swing effort cost per event | Effort Low 4, Medium 10, High 15, Recover -0.1; inside-out +1 | `02_PlayerSettings.yaml` `/Fatigue/AnimationFeedback/Qualifier[k]/RecoveryValue`, `/InsideOut` (0x2BC30..) |
| between-point rest | 1 (point), 2 (change of ends), 3 (set over) (C, runtime-answers-d R11). Inert in retail: FatigueConst sets the multiplied term `#09ff7c93` = 1.0, so every point end refills vigor to VigorMax; lower `#09ff7c93` first to make the rest values matter. Game and set ends also subtract 5 / 10 from the fatigue total | `/Fatigue/2aa60eef`, `/3cd7e708`, `/a15d9c95` (0x7C8..0x7D0) |
| capacity, recovery rate, VigorMax | graphs FatigueConst, `80ce1a10` (VigorMax = `lerp(lerp(0.5, 0.65, Stamina), 1, ...)`) | Expressions |
| this point's cost from the sums | graph FatigueIngame | Expressions |
| movement threshold | acceleration > 0.02 | code (`g_ts4_script_constants+0x408`) |
| sprint cut-off | vigor >= 0.1 to sprint | code (`fn_8865E430`, `g_ts4_script_constants+0x2AC`) |
| what vigor does | fault graph fatigue term, RushSpeedCoef, SwingSpeedCoef, Vivacity, IsTired, wood graph 280, serve window | the graphs that read CurrentVigor |

`ref/gameplay/fatigue.c` runs the integration for a given cost and capacity.

## 8. Serve

| quantity | value(s) | where |
|---|---|---|
| power tiers | Powerful > 0.8, Medium from 0.1 | serve tier graphs (controls s9) |
| toss wait, auto serve | 30 frames, 480 frames | `03_ServeSettings.yaml` `0x9CC /0e3c35a0`, `0x9D0 /f700452a` (cfg+0x9A8 / +0x9AC) |
| advanced-serve gestures | MinPower 0.9, angles 0 / pi / ±2.14 | `03_ServeSettings.yaml` `/fa763f68/MinPower` and siblings (file 0x980..) |
| fault | serve fault graphs 307-311 (gauge window about -0.4..+0.8) | Expressions; TU1 retunes four of them |

## 9. AI behaviour

| quantity | where |
|---|---|
| stroke mix, aim directions, risk, net rushes, charge | the component mix graphs of each `AIStyle[s]/Difficulty[d]` list in `00_AI.yaml` (ai-inputs s6) |
| timing, aim efficiency, reaction | the six graph keys of each difficulty record (stats-coaches-career s5) |
| ball-speed difficulty factors: Easy 1.0 / Normal 0.8 / Hard 0.6 / VeryHard 0.4 | `00_AI.yaml` `/AISettings/52945bdd/Conditions/BallSpeed/*` |

## 10. Skills and ratings

| quantity | where |
|---|---|
| rating to stat | graph 23 `DefaultAttributes` |
| skill effects | the link ports of the graphs listed per skill in `data/gameplay/traits_skills.yaml`; three skills are code tests (traits-and-skills s2) |
| skill gate constants | `10_SkillSettings.yaml` (30.0, 2.5) |

## 11. Crowd and rewards

Crowd gain step table, cap by shot count and crowd events: `Settings` cfg+0x824 / +0x830 /
+0x83C, inside `PlayerSettings` (`02_PlayerSettings.yaml`; readable in `data/gameplay/crowd.yaml`).
Reward rules and points: gp1 s4 (offsets there use gp1's base; check against the YAML paths
before editing). The excitement events reach the sound code through `fn_8888DD18` (OPEN 6.1).

## 12. Built but not switched on (inferred)

These mechanisms exist in the data or code, but the scans in OPEN.md found nothing that turns
them on in retail. Each entry is **I** until a runtime check (OPEN.md s11) confirms it.

| mechanism | what it would do | why it is off | what enabling it would take |
|---|---|---|---|
| ~~Fast-ball penalty and wood ramp on `#7e28dbc0.#1407106c` (S+0x770)~~ | **Removed: it is switched on.** `fn_88695640` (called by the aim builder at `0x886AE96C`) writes S+0x770 = \|incoming ball velocity\| x 3.6 (km/h) at `0x88695818` on every non-serve shot (runtime-answers-a R1, C); the earlier scan missed the stores because they use displacements 0xFC..0x16C off S+0x66C. The fault graphs' `ramp(40..60 km/h)` and the wood ramp (60..100) see the real speed; on serves the field keeps the previous shot's value (I) | | tune the ramps in the fault and wood graphs (data); TUNING s3 needs the real range of S+0x770 |
| Unused ShotResolution grades | `VeryGood/Normal/Bad/VeryBad` rows of `PowerResolution`, `AimingResolution`, `ErrorResolution` per shot, and grade factors 1 / 0.5 / 0.25 / 0 in S+0x798/0x79C, would scale power, aim and error by shot quality | the selecting keys S+0x3B4/0x3B8 are only ever set to Good (OPEN 1.9) | write a quality-dependent grade into S+0x3B4/0x3B8 (code), or, as a data-only workaround, copy the wanted values into the Good rows |
| Timing ability | `BestAbility` curves blended by the TimingAbility graphs | the worst and best curves are identical (timing-and-fatigue s1) | make `.../5ae85f27/BestAbility` differ from `848c2a13` (data only) |
| Clip Tolerancy X/Z arrays | per-clip XPos/XNeg/ZPos/ZNeg tolerances (cm) | copied into selector arrays but never read (C scan, I; OPEN 3.6). **Up/Down are live:** the swing candidate builder `fn_886C9AC0` admits a clip only when the ball is within `[contact - Down, contact + Up]` (runtime-answers-a R3, C), so they are a data lever for clip availability | X/Z: a code change in the candidate builder or the clip fit `fn_886D3AD8` |
| AimingConfig `#5ed23100` (+0x94) | a per-config flag, true on the serve configs | no reader: every access path to the records was traced (runtime-answers-a R4, C; OPEN 1.16). Serve-versus-rally config choice is made in code by `fn_88660F70` | code that reads it; meaning unknown |
| AI stop rule (`fn_886A3DF0`) | the AI stands still when `#2b4b4baa < 0.5` or StopMoving > 0.5 and its frames left are below `#2ac5965a` | every repositioning graph outputs `#2b4b4baa` = 1, StopMoving = 0, `#2ac5965a` = 0 (repositioning.md s3.2) | edit those graph outputs (data only) |
| PositioningComponents Volley / BaseLine / InsideOut | AI positioning weights | copied to the Final record, never read (repositioning.md s3.4) | code |
| `DoubleSettings`, `/AISettings/52945bdd/Double` | doubles positioning settings | no code reader; doubles points are code constants (repositioning.md s4) | code, or patch the `.rdata` points |
| ~~`#be5d458f`, `#aee2d90b`, `#693eedbe` (S+0x768/0x7D0/0x7D8)~~ | **Removed: written.** `fn_88695640` writes S+0x768 (`*(*(PC+0x4C)+0x24)+0x64`, I: meaning), S+0x7D8 (clip minus prediction tick, or 1000 if negative) on valid non-serve hits with active playback and S+0x7D0 (PoisonedSlices flag, 1.0 / 0.0) on every shot (runtime-answers-a R1, C) | | |
