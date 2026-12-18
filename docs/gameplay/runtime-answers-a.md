# Runtime checks R1, R2, R3, R4, R14, R19: static answers (agent RQ-A)

These answers come from the code and the shipped data. The game was not run. They answer the
runtime checks of `OPEN.md` s11 (R1, R2, R3, R4, R14 and R19) and, through them, the open items
1.10, 1.16, 2.2, 3.5 and 3.6. A runtime watch can still confirm them. Where an answer contradicts
an existing doc, the conflict is listed under "Corrections to other docs" at the end. Those docs
were not edited here.

Confidence tags: **C** means read from code or data. **I** means inferred.

## Summary

| item | answer | confidence |
|---|---|---|
| R1 (1.10) | **Written.** `fn_88695640` writes S+0x770 (incoming ball speed in km/h), S+0x768, S+0x76C on non-serve contact hits, S+0x7D8 only with an active clip, and S+0x7D0 on every evaluation. The fast-ball term is live. | C |
| R2 (3.5) | The clip query **does not filter** on Power/Control. Qualifier sources are outputs: a started clip writes its qualifier values back through bound pointers. The Fatality clips are gated by SwingCategory, the procedures and the fit, not by S+0x3B4/0x3B8. | C (code); I (the exact bound field) |
| R3 (3.6) | Tolerancy **Up/Down are read** by the swing candidate builder `fn_886C9AC0`, as the box around the clip contact point. XPos/XNeg/ZPos/ZNeg: no reader found. | C (Up/Down read); C scan, I conclusion (X/Z unread) |
| R4 (1.16) | AimingConfig `+0x94` (`5ed23100`) is **never read**. | C (all access paths enumerated); small residual I |
| R14 (2.2) | **Both are read** by `fn_886629C8` (ShotSpecific_Fill). `row+0x14` is the 0xA0-byte `ShotResolution` table plus its two ResolutionConfig keys. `row+0x10` (serve rows) supplies ServeSpecific `+0x00..+0x14` and the serve's ResolutionConfig key at `+0x14`. Serve sub-record `+0x18..+0x2F` (speed, factor, two curve20) is unread. | C |
| R19 | Humans read **0**. The only runtime writer of AI-record `+0x1DC` is the copy `fn_886B81E0`, and all three calls skip it for human contexts. | C (writers and guards); I (overall, see the residual) |

## Inputs and tools

| item | value |
|---|---|
| Code | `orig/54540859/Swing_DLL.dll`, 13,848,064 bytes, sha256 `a7f28b29ef72fcc88c9b7c8208d27367b2e1bcfdafbeaddc49b9e8d32f952ba9`, image base 0x88000000 |
| .text | file 0x14BA00, size 0x9B07B8, VA 0x88150000. Extracted to `text.bin` (sha256 `15387e6d...dab5`) |
| Disassembly | `work/ppcdis/target/release/ppcdis 88150000 < text.bin > text.s` (ppcdis 0.1.0, git `829deb0`, binary sha256 `515106ad...f963`). Output: 2,540,014 lines, sha256 `5657bae6...cd86` |
| Function bounds | `.pdata`: 33,887 entries. A few leaf functions have none and were read from `text.s` directly. |
| Data | `work/disc/core/334e7e0d.bin` (Settings.bin), 286,492 bytes, sha256 `55cb175dbaf64e30d75f6fe72ae71305a39a39cffca7a2fa3b2e5471431a0167`. Also `data/gameplay/{graphs,animation_rules,ball_templates,names}.yaml` |
| Python | 3.13.18, standard library only |

The scratch scripts are not in the repository. They live in the session scratchpad
`.../scratchpad/rqa/`.

* `fa.py ADDR` prints one function by its `.pdata` bounds.
* `direct.py ld|st OFFS [LO HI]` scans every load or store at a displacement, with any base. It is
  width-aware and also catches indexed forms that use a constant from `li`.
* `taint.py` is a derived-pointer scan over all of `.text`.
  * Seeding:
    * It seeds a register from each `addi rD,rS,K` with K in `--kmin..--kmax`.
    * `--seedreg OFF` also seeds every `lwz rD,OFF(any)`.
    * `--seedfn FN:reg:delta` seeds a function argument.
    * `--seedat ADDR:reg:delta` seeds a register after a call, for a returned pointer.
  * Propagation runs through `mr`, `addi`, `add` with a constant, stack spills and `bl` callees,
    up to `--depth`.
  * Output:
    * `HIT` lines for each load or store whose total offset falls in `--targets`.
    * `MEM` lines for memcpy, memset or ts4_memset called with a tainted argument.
    * `ESC=1` also lists stores of a tainted pointer into memory (escapes).
  * The scan over-approximates: it is path-insensitive.
  * Self-test: it finds every known writer and reader quoted below.
* `relscan.py K[,K] [LO HI]` lists every resolution of a self-relative pointer at displacement K:
  either `addi rA,rB,K` with `lwz rC,0(rA)` and `add rD,rC,rA`, or `lwz rC,K(rB)` with the same
  `addi`/`add`, within an 8-instruction window. It finds 193 sites for K = 0x10/0x14 module-wide.
* `r3scan.py` finds every `lwz rP,{0x40,0x4C,0x58,0x64,0x70,0x7C}(rB)` followed within 16
  instructions by an indexed float or vector load through rP.

To reproduce without the scripts, use any PPC disassembler on the addresses given. Every claim
below gives the instruction addresses.

---

## R1 (OPEN 1.10): writers of S+0x770 / 0x768 / 0x7D0 / 0x7D8

**Question.** Are `#1407106c` (S+0x770), `#be5d458f` (S+0x768), `#aee2d90b` (S+0x7D0) and
`#693eedbe` (S+0x7D8) ever written? If none is written, the fast-ball penalty and the wood ramp
are inert.

**Answer: yes, all four are written every planned shot by `fn_88695640` (C).** The fast-ball
term is live.

**Evidence.**

* `fn_88695640` is the shot evaluation. The aim builder `fn_886AE528` calls it unconditionally
  at `0x886AE96C`, with `r4` = S+0x66C. Inside the function `r31` = S+0x66C, so `stfs X(r31)`
  writes S+0x66C+X.
* Writes inside one guarded block. The block is skipped when IsServing (S+0x5D8) is set, when
  the ball prediction is empty, or when the record lookup
  `fn_8866FC18(*(arg5+0x24) = BallPrediction, contact tick)` returns 0.

  | address | instruction | field | value |
  |---|---|---|---|
  | `0x88695818` | `stfs f11,0x104(r31)` | S+0x770 `#1407106c` | \|record velocity (record+0x10)\| × 3.6 (constant at `0x880D1214`): the incoming ball speed in km/h |
  | `0x88695820` | `stfs f10,0xFC(r31)` | S+0x768 `#be5d458f` | `*(*(PC+0x4C)+0x24)+0x64` |
  | `0x88695828` | `stfs f9,0x100(r31)` | S+0x76C | record+0x20 |
  | `0x88695878` | `stfs f0,0x16C(r31)` | S+0x7D8 `#693eedbe` | 1000.0 when the signed tick difference is negative |
  | `0x88695894` | `stfs f12,0x16C(r31)` | S+0x7D8 | nonnegative clip tick minus the current prediction sample tick |

At 0x88695834 a clear clip-playing byte skips **both** stores. The
previous value survives. The tick comes from the secondary prediction
at player +0xB8 → +0x88, indexed by +0x5BC. The code does not establish
that the indexed sample always corresponds to a bounce.

* Writes outside that block, so they also run on serves:
  * `0x88695B60` `stfs f12,0x164(r31)` writes S+0x7D0 `#aee2d90b` = 1.0.
  * `0x88695B68` `stfs f31,0x164(r31)` writes S+0x7D0 = 0.0.
  * This is the PoisonedSlices flag.
* Why GE1 missed these: its store scan looked for displacements 0x768..0x7D8 off S. These stores
  use displacements 0xFC..0x16C off the S+0x66C base.
* The stores at 0x768/0x770 in `fn_88697890` and `fn_886ABAE8` shift a history array that
  belongs to another object (I, as in OPEN 1.10).
* No analyser graph outputs these fields.

**Consequence.**
* The fault graphs' fast-ball penalty and the wood-chance ramp on `#1407106c` see the real
  incoming speed in km/h.
* On a serve, the block is skipped, so the field keeps the previous shot's value (I).
* TUNING s3 needs the real range of these fields. Their State.bin defaults are only the values
  before the first shot.

**Residual.** None for the writes. The exact physical meaning of S+0x768 is not named (I).

---

## R2 (OPEN 3.5): does the clip query read Power/Control (S+0x3B4/0x3B8)?

**Question.** Does the swing clip query filter on the Power/Control keys? If it does, the 74
Fatality clips, which ask for VeryGood, can never be chosen, because code only ever sets Good.

**Answer: no (C).** The swing-animation `qualifier_sources` are **outputs**, not query filters.
The 74 Fatality clips are not blocked by Power/Control.

**Evidence.**

* `qualifier_sources` is the list at `root+0x34` of the swing-animation root. The root is the
  typed view 0x3A60FEE2 at engine+0x48, with engine vtable 0x880F37A8. XBin path:
  `61f46389/73873dec/8f3ecd03[i]/{QualifierType, XPath}`, 8-byte entries.
* It is consumed in exactly two places. I found them by tracing the root pointer stored at
  selector+0x18 by `fn_886E3A00`, with `taint.py --seedreg 0x18` over the animation window.
  Every other `+0x34` hit there is a different XBin `{rel,count}` list.
* **Consumer 1: `fn_886DC0A8`.** It runs once at init, from `fn_886E3A00` at `0x886E3B14`.
  * It loops over each InstanceState (count at root+0x1EC, stride 0x530, list at
    InstanceState+0x280) and over each source entry.
  * It resolves the XPath with `fn_8892E240` and the bound object's vtable+0x28, which returns a
    field pointer.
  * It stores `{qualifier-type index, pointer}` at `0x886DC244` / `0x886DC210`.
* **Consumer 2: `fn_886CE700(selector, clip, instance)`.**
  * Its only caller is `fn_886CEA10` (at `0x886CEAB0`), which is called from the clip start
    `fn_886DAB4C`.
  * For each source, it takes the started clip's qualifier mask for that type and finds the
    lowest set bit.
  * It **writes** that value's key through the bound pointer: `stw r9,0(r7)` at `0x886CE7B8`, or
    0 at `0x886CE7C0`.
  * It also sets the flags `instance+0x440..0x443` from `selector+0x94..0xA0`.
* No procedure `match_key` in `data/gameplay/animation_rules.yaml` uses a `SwingSelection/Output`
  path. The procedures key on `AnimationSelection/SwingSelection/{SwingType, BHType,
  ServeAndVolley, e241b13b, ...}`.

**Consequence.**
* Fatality clips are gated by SwingCategory (S+0x360 = 0xC78C8F06), the procedures and the
  clip fit only.
* When a Fatality clip starts, its qualifier values (Power/Control = VeryGood) are written back
  through the bound pointers. These are probably the SwingSelection/Output block S+0x3B0..0x3D0,
  which holds S+0x3B4/0x3B8 (I).
* `fn_886629C8` reads S+0x3B4/0x3B8 to pick the ShotSpecific grade rows and the 0.75 factors.
  So if a Fatality clip starts before the aim build, the shot would use the VeryGood rows and the
  factor 1.0. Whether it does depends on timing (I).

**Residual.**
* The bound target fields come from data XPaths resolved at init. Their PlayerState offsets were
  not computed statically (I).
* Which comes first in a frame, the clip start or `fn_886AE528` +0x430, was not settled.
  A runtime watch on S+0x3B4 writes would close both points.

---

## R3 (OPEN 3.6): are the selector's Tolerancy arrays read?

**Question.** Is anything read from the swing selector's per-clip arrays (selector +0x40..+0x88)?
If not, they are dead data.

**Answer.** **Up (+0x40) and Down (+0x4C) are read (C).** For XPos/XNeg/ZPos/ZNeg (+0x58,
+0x64, +0x70, +0x7C), **no reader was found** (C scan, I conclusion).

**Evidence (read).**

* The swing candidate builder is `fn_886C9AC0`. Its only caller is `fn_886D3A00` (at
  `0x886D3AA0`). `fn_886D3A00` is reached from `0x886A85D4`, `0x886A8604`, `0x886D997C` and the
  tail calls `0x886D3AD4` / `0x886D75B4`.
* It loads the instance's selector as `r10 = *(*(r3+4)+0x18)`. The selector pointer is stored at
  instance+0x18 and instance+0x3D0 by the ctor `fn_886E3328`.
* `0x886C9B24` `lwz r22,0x40(r10)` loads the Tolerancy Up vector.
* `0x886C9B2C` `lwz r20,0x4C(r10)` loads the Tolerancy Down vector.
* For each candidate clip, at `0x886C9C28` / `0x886C9C30`, it runs `lvlx128 v62,r10,r20` and
  `lvlx128 v60,r10,r22`, with `r10 = (clip - base) × 4`. That reads one float per clip from each
  array.
* It builds the box `[p - Down, p + Up]` around the scaled clip contact point. `p` is the
  position times the scale vector from `fn_886C37B0`.
* It queries the spatial index with `fn_8890D868` (32-byte hits).
* It then walks the clip's TransitionEventList (record+0x70, stride 0x28, flag +0x24) and pushes
  `{clip, event, idx}` candidates.

**Evidence (X/Z arrays, negative).**

* `taint.py`, seeds `addi` of the selector (K = 0x68 from the engine, targets 0x68 + 0x40..0x88),
  `--loads --depth 3`. It hits only three functions:
  * the copy `fn_886D3310`, which fills the arrays;
  * the clear `fn_886C5370`, reached from Exit `fn_886E11C8` → `fn_886DB398`;
  * the dtor `fn_886D36D8`.
* `--seedreg 0x18 --depth 2` over the animation window: only `fn_886C9AC0` touches the selector.
  The other hits are XBin lists reached through `(x+0x34)+0x18`.
* `--seedreg 0x3D0`: 0 hits.
* Escapes (`ESC=1`): the selector pointer is stored only at instance+0x18 and instance+0x3D0.
* `r3scan.py` over `0x886C0000..0x886F0000` finds no other indexed load through a +0x58/+0x64/
  +0x70/+0x7C vector. The remaining hits are clip-record +0x70 lists or 0x40-stride matrix arrays.

**Consequence.**
* Tolerancy Up/Down set how far above and below a clip's contact height a ball may be for the
  clip to enter the candidate list. They are a live tuning lever for clip availability.
* The four X/Z tolerances are copied, cleared and freed, but never consulted (I).

**Residual.** The X/Z negative relies on the selector pointer only escaping to instance+0x18 and
instance+0x3D0. A load through a pointer rebuilt by arithmetic outside the scanned window cannot
be excluded completely.

---

## R4 (OPEN 1.16): is AimingConfig `+0x94` read?

**Question.** Is the bool `5ed23100` at `+0x94` of the 25 AimingConfig records (0xA0 bytes each,
Settings file 0x204E4) ever read? It is true on the four serve configs.

**Answer: no reader (C).** The flag is unused.

**Evidence.** The records are reachable by only one path, and it was traced from end to end.

* **Lookup.** `fn_8826CC60` looks records up by key in the `cfg+0x108` list. It has exactly 3
  callers in the module (`grep -e "-> 0x8826cc60"`), all in `X.init` `fn_886707C8`
  (vtable 0x880F4808 slot 2). `X.init` takes `row+4/+8/+0xC` as keys and stores the three record
  pointers at `X+0x08`, `X+0x0C` and `X+0x10` (`0x88670804`, `0x88670820`, `0x88670840`).
  * No other code walks `cfg+0x108`.
  * I listed the functions that combine a `+0x108`/`+0x10C` access with a 0xA0 stride
    (26 functions in 0x88600000..0x88720000).
  * None reads `+0x94` off a record: their `0x94` accesses are stack slots or other objects.
  * No `mulli ..,0xA0` exists in the module.
* **Pointer slots.**
  * Only three functions touch `X+0x08..+0x10`:
    * `X.init` writes them.
    * `fn_8865A688` (slot 3) clears them.
    * `fn_88660F70` reads them. It returns `X+0x0C`, `X+0x10` or `X+0x08` from the serve and
      return state (match `+0x32A`, `+0xB8` and `+0x2C` tests).
  * Every slot of vtable 0x880F4808 was dumped: `88269D50`, `886063A0`, `886707C8`, `8865A688`,
    `886935A0`, `886A0850`, `88670CC8`, `886599B0`, `88693280`. None contains a `0x94(` access.
  * X is heap-allocated by the factories at `0x8826EB38` and `0x8826EBB0`, which only zero it.
* **Returned record.** `fn_88660F70` has 2 callers:
  * `0x886930B0`, in `fn_88693040`;
  * `0x886A096C`, in `fn_886A0850`.
* **Taint from the returned pointer.** Command:
  `ESC=1 python3 taint.py --targets 0x94,0x95,0x96,0x97 --kmax 0 --seedat '886930B0:r3:0;886A096C:r3:0' --depth 3 --loads`.
  Result:
  * 0 hits;
  * 0 escapes, so the pointer is never stored anywhere;
  * 0 memcpy/memset calls.
* **Byte loads at 0x94 in the gameplay window.** There are 8 `lbz rX,0x94(..)` in
  0x88640000..0x88720000. Each has a base loaded from an object field: `0x20(r3)`, `0x30(..)`,
  `0x28(r31)`, a stack copy, or the 0x274 AI record. Because the record pointer never escapes,
  none of these can be an AimingConfig record.
* **Reflection.** The field hash `5ed23100` occurs nowhere in the DLL: there is no `lis 0x5ed2`
  and no byte pattern in either endianness. So no code addresses the field by name.

**Consequence.**
* The serve configs carry the flag, but serve-versus-rally config selection is done in code by
  `fn_88660F70`, from the match state, not from the flag.
* Retuning `+0x94` has no effect.

**Residual (I, small).**
* A walk of `cfg+0x108` written in a form the stride heuristic does not recognise is not
  excluded with certainty.
* `Loader_DLL` was not searched. It does not load Settings.bin.

---

## R14 (OPEN 2.2): template `row+0x10` (serve sub-record) and `row+0x14` ("stroke ranges")

**Question.** Is anything read from the serve sub-record at `row+0x10` or the stroke ranges at
`row+0x14` of the 37 template rows (Settings file 0x137C + i × 0x8C)?

**Answer: both are read, by one consumer, `fn_886629C8` (ShotSpecific_Fill) (C).** The
G3b "no reader" result is wrong. That search seeded only `lwz ..,0xB0` and lost the entry pointer
when it was passed as an argument. OPEN 1.5 and 1.9 already describe this function, but nobody
had matched its tables to row+0x10 and row+0x14.

**Evidence: how the pointers flow.**

* `fn_886715A0` (the owner with vtable 0x880F4420) calls `fn_88662390(B, row, cfg)` once per row,
  at `0x88671680`. B is a 0x14-byte entry.
* At `0x88662424..0x8866244C`, `fn_88662390` resolves the self-relative `row+0x14`:
  * B+0x10 = row+0x14 + rel;
  * B+0x10 = 0 when the rel is -1.
* `row+0x10` is not resolved there. It stays reachable through B+4 = row.
* `fn_886629C8(SC, B)` takes `SC+4` = S and sets `r31` = S+0x66C. It has two callers:
  * `0x88662BF0`, with B = `*(PC+0xB0)`;
  * `0x886AE958`, from the aim builder `fn_886AE528`.

**Evidence: stroke rows (`row+0x14` set, `row+0x10` = -1).**

* `0x886629DC` `lwz r30,0x10(r4)` loads `T` = B+0x10. The table is read as follows:

  | address | call | source | destination |
  |---|---|---|---|
  | `0x88662A0C` | `fn_8826DD20(T+0x00, Power S+0x3B4)` | PowerResolution grade pair | S+0x6BC |
  | `0x88662A1C` | `fn_8826DDF8(T+0x28, Control S+0x3B8)` | AimingResolution 16-byte grade | S+0x6C4 |
  | `0x88662A2C` | `fn_8826DD20(T+0x78, Control)` | ErrorResolution pair | S+0x6D4 |
  | `0x88662A98..0x88662AA8` | (none) | `T+0xA4` on a return of serve, else `T+0xA0` | S+0x6DC (ResolutionConfig) |

* The "20 (lo,hi) pairs" of `ball-physics.md` s1 are therefore 5 Power pairs, 5 Aiming quads
  (10 pairs) and 5 Error pairs: 0xA0 bytes, one entry per grade from VeryGood to VeryBad. The
  first pairs `(0.2,1)(0.2,1)(0,0.9)(0,0.5)(0,0.3)` are the Power grades.
* `T+0xA0` and `T+0xA4` are two hash keys that follow the 20 pairs. They are crc32 names
  (`names.yaml`), checked on all 25 stroke rows. Examples:
  * TopSpinFinesse row: `8dc6b132` TopSpinFinesse / `bc0f931c` ReturnTopSpinFinesse.
  * Risk rows: `...Risk` / `d9347a7f` Risk.
  * Lob row: `c718daaa` Lob for both keys.
* The ResolutionConfig key then picks the EvaluateList entry `SC+0x100` (`0x88662B18..0x88662B54`,
  OPEN 1.5), whose graphs `fn_88659AA0` and `fn_88695C48` run.

**Evidence: serve rows 20..31 (`row+0x14` = -1, so B+0x10 = 0 and the branch at `0x886629EC` is
taken).**

* `0x88662AB0..0x88662B04` loads the row (B+4), resolves `row+0x10` and skips if the rel is -1.
  It then copies:
  * sub `+0x00, +0x04, +0x08, +0x0C, +0x10` (floats) → S+0x6A4..0x6B4;
  * sub `+0x14` (word) → S+0x6B8;
  * sub `+0x14` again → S+0x6DC (ResolutionConfig).
* Sub `+0x14` is **not garbage**. It is the serve's ResolutionConfig hash, which only decodes as
  a strange float:

  | rows | key | name |
  |---|---|---|
  | ServeNormal / ServeSlice spin rows | `b6a528dd` / `c44826ea` / `b26101ee` | ServeSpinMedium / ServeSpinPowerful / ServeSpinFinesse |
  | ServeNormal flat rows | `2d9d0b21` / `de266211` / `06f187fa` | ServeFlatMedium / ServeFlatPowerful / ServeFlatFinesse |
  | ServeAdvanced | `8c2438f6` | AdvancedServe |

  How these values were read:
  * The rows were decoded from Settings.bin with a short inline Python `struct` read (row =
    0x137C + i × 0x8C; sub = row + 0x10 + rel).
  * The names come from `data/gameplay/names.yaml`.
  * The same floats appear in `data/gameplay/ball_templates.yaml` `serve_params.floats[5]`.
* So the serve row chooses which serve resolution graphs run, through `SC+0x100`.
* Sub `+0x00` is 0.1 and `+0x04..+0x10` are 0 on all 12 serve rows.

**Evidence: what stays unread.**

* Readers of S+0x6A4..0x6B8. Two taint runs, both `--targets 0x6a4..0x6b8 --loads --depth 2`:
  * `--kmin 0x66c --kmax 0x66c` (6 seeds);
  * `--seedreg 0x74` (1,664 seeds).
* Both report only the six stores above. No analyser graph port binds S+0x6A4..0x6B8. The
  graph ports in `graphs.yaml` start at S+0x6BC.
* So the ServeSpecific block is written and never read (C scan, I conclusion).
* Sub `+0x18` (serve speed 150 / 140 / 190), `+0x1C` (0.3..0.5) and the two curve20 elements at
  `+0x20/+0x28` are not read by `fn_886629C8`.
* `relscan.py 0x10,0x14` finds no other resolution of `row+0x10` in the module.
* The curve fixup `fn_8867BB78` walks the rows but never touches `+0x10/+0x14`. So those curve20s
  keep their stored zero slopes, which is consistent with nothing evaluating them (I).
* The other B+4 (row) loads found by `taint.py --seedreg 0xB0 --targets 0x4,0x10 --loads` only
  read `row+0x88` (the id) or compute `row - cfg` for `ball+0x360`. They are at `0x8868F2D4`,
  `0x886A1FBC`, `0x886AD864`, `0x886ADA7C`, `0x886ADCA0`, `0x886ADDC8`, `0x886ADF4C`,
  `0x886AECB8`, `0x886B096C`, `0x886B21CC` and `0x886B3094`.
* The only load of B+0x10 is `0x886629DC`.

**Consequence.**
* `row+0x14` is the live per-shot ShotResolution table. Because the Power/Control keys stay at
  Good in retail (OPEN 1.9), only its Good entries matter, unless the R2 write-back sets
  VeryGood.
* `row+0x10` is live for serves, but only through its ResolutionConfig key.
* The serve speed and the curves in the sub-record are authoring leftovers (I).

---

## R19: does a human player read a non-zero reaction delay (`profile+0x1DC`)?

**Question.** For a human player, while planner state 0 runs, is `profile+0x1DC`
(`*(ctx+0x50)+0x28`) zero? A non-zero value would mean a writer was missed.

**Answer: 0 for humans (C for the writers and guards; I overall).**

**Evidence.**

* **Reader.** `fn_886B8468` at `0x886B8918..0x886B8938`:
  * `ctx = *(r31+0x154)`;
  * `lfs f0,0x1DC(*(*(ctx+0x50)+0x28))`.
  * The object is the 0x274-byte AI record (type D7C700B9, in the State root list at +0xE8C).
* **Writers of AI-record +0x1DC.**
  * The zeroing ctor `fn_886A7AC8` at `0x886A7BF4`.
  * The copy `fn_886B81E0` at `0x886B8324` (`stfs f11,0x1DC(r11)`). It does the following:
    * zeroes +0xCC..+0xD8;
    * runs the list evaluation `fn_88694030` and `fn_88693FA8`. `fn_88693FA8` writes Random1..3
      to +0x1C4..+0x1CC and runs a graph through `fn_8890E988`;
    * copies +0xCC..+0xD8 to the Final block +0x1D0..+0x1DC.
  * Taint command: `taint.py --targets 0x1dc --kmin 0x7000 --kmax 0x7001 --seedreg 0x28 --depth 2`
    (4,971 seeds). It finds exactly one store, `0x886B8324`.
  * The tainted memcpy destinations are unrelated: a ring buffer at `0x88304570`, and copies at
    offset 0x4B0 or above in `0x8826xxxx`.
  * The other `+0x1DC` stores in the module belong to other classes:
    * the heap statistics in `fn_8860C9A8`, `fn_8861F958` and `fn_8861F9B8`;
    * the planner `fn_886A3AC8`;
    * the PC ctor `fn_886A9050`;
    * `0x886B4E8C`;
    * engine modules.
* **Graphs cannot write +0x1DC directly.** `fn_886B6448` (`0x886B64A4..0x886B697C`) binds the
  analyser domain keys to the **raw** component blocks, not the Final ones:

  | domain key | block | binding |
  |---|---|---|
  | `0x8883D2E1` | ShotComponents | AI+0x138 |
  | `0x328A2512` | ServeComponents | AI+0xF8 |
  | `0xFCD367BC` | RepositioningComponents | AI+0xDC |
  | `0xB8C9A9FA` | PositioningComponents | AI+0xCC |
  | `0xE9CA839C` | the AI record | AI+0 |

  The type keys `d81ae1e1`, `32dabc21`, `814f083a` and `2d3c963a` are the `Data::*Components`
  types (`names.yaml`). So graphs write +0xCC..+0xD8, and only the copy moves those values to
  +0x1D0..+0x1DC.
* **The copy is AI-only.** All three calls of `fn_886B81E0` are skipped by `lbz 0x10(ctx); bne`
  when ctx+0x10 (human flag) is set:

  | call | guard | branch target |
  |---|---|---|
  | `0x886B8AF0` | `0x886B8A54` | `0x886B8AF4` |
  | `0x886BA950` | `0x886BA904` | `0x886BA954` |
  | `0x886BD184` | `0x886BD174` | (skip) |

* The `state_default` of the field in `graphs.yaml` is 0.0.

**Consequence.** For a human, state 0 sees a reaction delay of 0 and leaves at once. There is no
human reaction delay.

**Residual (I).**
* If a slot was AI-controlled earlier in the session and the AI record was not reset when a
  human took it over, a stale non-zero value could survive.
* In doubles the state exits immediately anyway.

---

## Corrections to other docs

The coordinator merges these. Nothing below was edited.

* **OPEN 1.10 and the "never written" claims in TUNING s12 / retune-baseline:** wrong. See R1.
* **OPEN 3.6 and TUNING line 217 ("Tolerancy arrays never read"):** wrong for Up/Down. See R3.
* **OPEN 3.5:** the clip query does not read the keys. The keys can be **written** by a started
  clip's qualifier values. See R2.
* **movement-and-animation s6.1:** "no writer" for the SwingSelection/Output fields (Timing,
  PositionOnCourt, SwingEffect, Power, Control) is wrong. `fn_886CE700` writes them through the
  bindings made at init by `fn_886DC0A8`.
* **OPEN 2.2, ball-physics s1 rows `row+0x10`/`row+0x14` and s1.1 "no reader":** wrong. Both are
  read by `fn_886629C8`. Suggested names:
  * `row+0x14` = `shot_resolution_rel`: the 0xA0-byte Power/Aiming/Error grade table, then
    ResolutionConfig at +0xA0 and the return-of-serve ResolutionConfig at +0xA4.
  * `row+0x10` = `serve_resolution_rel`: ServeSpecific +0x00..+0x10, then ResolutionConfig at
    +0x14 (not garbage), then unread speed, factor and curves.
* **gp8 s4.2** says "B+0x70 = word after" for the no-T path. The code copies the **same** word,
  sub+0x14, to both B+0x4C and B+0x70.
* **graphs-decoded s3.2 and `tools/ts4_analyser.py` `DOMAIN_BINDINGS`:** these map
  "AI.Final*Components" to AI+0x23C/0x1FC/0x1E0/0x1D0. The bindings are actually the raw blocks
  AI+0x138/0xF8/0xDC/0xCC (R19).
* **player-and-movement s(+0x658..):** this names S+0x6A4..0x6BC "crowd tables". In this
  PlayerState they are the ServeSpecific copy (S+0x6A4..0x6B8) and ShotSpecific (S+0x6BC..). The
  crowd tables belong to another object (I).
