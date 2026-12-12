# Racket attachment and hand (grip) pose

Status: partial. The racket frame and the source of the finger grip pose are settled from data and
code (labels below); the code path that selects which hand clip plays was **not** found, and the
string-bed (TAMIT) material was not investigated. Tags: **[C]** read from Swing_DLL code,
**[D]** measured in game data, **[I]** inference.

Measured on the retail disc `orig/54540859/disc_archive/Top Spin 4 (World) (En,Fr,De,Es,It).iso`,
Python 3.13.18. `Core.arc` entry `6932352f` decompressed packfile: 34,522,976 bytes, sha256
`38bc2155cb32553d863424757b2b1ddbe0dd4c0443a22718bb8bbd6e96bd7b71` (same as `docs/havok.md`).
Clip numbers are container indices (`hkaAnimationContainer.animations[i]`; checked equal to the
`tools/havok/skeleton.load` order for all 5,850). Addresses are Swing_DLL virtual addresses.

Commands (local only, nothing extracted is committed):

```
HAVOK_CLASSES=work/havok/classes.json python3 tools/havok/hkx.py --iso ISO --arc Core.arc --entry 6932352f \
    --save OUT/core.hkx --dump-skeleton            # bones, parents, reference pose
HAVOK_CLASSES=work/havok/classes.json python3 tools/havok/hkx.py OUT/core.hkx --list-clips
```
plus a short script over `skeleton.load()` grouping `binding.transformTrackToBoneIndices`, and
`work/port/assets/clip_map.json` (`tools/port/clip_map.py`, docs/port/clip-map.md) for record names.

## 1. Racket mesh frame -> B_Racket_Handle

* **[D]** `B_Racket_Handle` (bone 30, parent `B_RightHand` 29) has a reference local translation of
  (2.258, 134.680, -0.265) cm in skeleton 0 ((-3.509, 135.028, 13.101) in skeleton 1). Composed down
  the chain, its **reference-pose model matrix is a pure axis permutation at the origin** in both
  skeletons (row-vector convention, rows = images of the local axes):
  `x -> (-1,0,0)`, `y -> (0,0,1)`, `z -> (0,1,0)`, translation (0,0,0).
  `B_Prop1`/`B_Prop2` (69, 70; parent -1, roots) have reference rotation (-0.5,0.5,0.5,0.5), also at the
  origin.
* **[I]** So the racket is not a special case: like the body (docs/assets.md "Skinning"), the racket
  mesh is modelled in the T-pose model frame, and the usual skin matrix
  `boneModel(B_Racket_Handle) * inverse(refModel(B_Racket_Handle))` places it. Because the reference
  model matrix is a permutation at the origin, the mesh *looks* bone-local. The 1.35 m reference
  translation exists only to cancel the hand's T-pose height. The code that builds the skin palette
  was not read (open item), so this is inferred from the data.
* Combined with the mesh -> skeleton frame map `(x,y,z)_skel = (z, y, -x)_mesh` (docs/assets.md),
  a racket vertex `(c0,c1,c2)` in raw mesh coordinates is, in Havok `B_Racket_Handle` local space:

  `local = (-c2, -c0, c1)` (cm; a proper rotation, det +1)

  The shaft (raw -z, 0..71 cm) therefore runs along the handle bone's **+x**, which agrees with
  the hand-bone fit. In the glTF export (Havok frame z-negated, `M L M` with M = diag(1,1,-1)) the
  same vertex in the bone node's local frame is `(-c2, -c0, -c1)`. Relative to the exporter's stored
  `mirror_z` values `(s0,s1,s2) = (c0, c1, -c2)` that is `(s2, -s0, s1)`. The scratchpad "mode A"
  `(s2, s0, s1)` differs from this by a 180 degree turn about the shaft (y -> -y, z -> -z), which
  the fit cannot see because the racket is nearly symmetric about its shaft.
* **[C]** The game looks the bone up by name: `ts4_find_name_index_88645200` scans the skeleton bone
  names for `"B_Racket_Handle"` (0x880F35BC). Its caller `fn_886C73B8` reads the bone's model-space
  position (`ts4_call_seq_u32_off24_886459A8`) and compares it with stored positions (VMX
  compare-greater results, no use in the visible code: debug check [I]).
* **[C] B_Prop1 / B_Prop2.** `fn_88648998` (0x6B0 bytes, called from `fn_8864AC98` and `fn_886D2A08`)
  is the animation set-up for **mirroring** (left-handed players play right-handed clips mirrored):
  * `+0x10`: mirror map bone -> partner bone, built from the 71-row name-pair table at 0x880C88E0
    (`B_LeftHand <-> B_RightHand`, every finger and `*_Connect` bone to its partner; `B_Hips`,
    spine, neck, head, `B_Racket_Handle`, `B_Prop1`, `B_Prop2` to themselves), found with
    `hkaSkeletonUtils::findBoneWithName` (0x88403FD0).
  * `+0x28`: one quaternion sign mask per bone: default (-1,-1,1,1) (0x880FC830); `B_Hips` and `B_Spine`
    (1,-1,-1,1) (0x880FC820); `B_Left/RightHips_Connect`, `B_Left/RightShoulder_Connect`, `B_Spine1`,
    `B_Spine2`, `B_Neck`, `B_Head` (-1,1,-1,1) (0x880FC810).
  * `+0x30..+0x44`: indices of `B_Spine`, `B_Spine1`, `B_Spine2`, `B_LeftHand`, `B_RightHand`,
    `B_Racket_Handle`.
  * `+0x2C`: a 0xD50-byte buffer = 71 x 0x30 (one 3x4 float matrix per bone) [I: model-space scratch].
  * `+0x1C`: the bone list `{B_Hips, B_Racket_Handle, B_Prop1, B_Prop2}`: the bones handled
    separately by the mirror (roots and props, mirrored in model space rather than through the
    parent chain [I]).
  That is the only code reference to `B_Prop1`/`B_Prop2` (0x880F5AB0 / 0x880F5AA8). **[D]** 431
  spline clips (67 tracks) animate `B_Prop1`/`B_Prop2`; the 27-track swing clips do not. Props are
  root bones driven only by those clips (cut scenes / interactions [I]).

## 2. Finger grip pose

* **[D] Bindings.** Grouping the 5,850 bindings by bone set:

  | clips | codec / blend | tracks | bones |
  |---|---|---|---|
  | 2,936 | delta, ADDITIVE | 27 | body + `B_Racket_Handle` (no fingers, no `*_Connect`, no props) |
  | 2,475 | spline, NORMAL | 27 | same 27 |
  | 431 | spline, NORMAL | 67 | the 27 + all 38 finger/tendon bones (31..68) + `B_Prop1`, `B_Prop2` |
  | **8** | spline, NORMAL | **38** | **finger and tendon bones only (31..68)** |

  No clip binds the four `*_Connect` bones (1, 6, 16, 23): they keep their reference pose (they appear in
  the mirror tables of section 1, and no procedural driver was found).
* **[D] The 8 hand-only clips are the grip poses** (names from AnimationsDB `TakeList`; each is
  11 frames, 0.166 s; group/sub-group -1; `Element<Play>`):

  | record | name | setup tag | Core clip |
  |---|---|---|---|
  | 2848 | Hand_Default | Men 3583143C | **222** |
  | 2849 | Hand_Forehand | Men | **223** |
  | 2850 | Hand_Left_Swing_BH_2H | Men | **221** |
  | 2851 | Hand_Serve | Men (event `StartAnimation` at 0.889) | **220** |
  | 3097 | Hand_Default | Women DDDB885D | **4244** |
  | 3098 | Hand_Forehand | Women | **4243** |
  | 3099 | Hand_Left_Swing_BH_2H | Women | **4246** |
  | 3100 | Hand_Serve | Women | **4245** |

  Ids are crc32 of the names: Hand_Default 2FC8ADA5, Hand_Forehand AF5A8DB2,
  Hand_Left_Swing_BH_2H 008E3803, Hand_Serve 023C9F2B.
* **[D] Windows.** 642 swing clips carry an `AnimEventList` event **`Hand_FH_Pose`** (crc32 5198E79D)
  with a start phase and a duration (e.g. 0.245 + 0.663 of the clip), i.e. the window in which the
  forehand grip applies (see `data/gameplay/animation_rules.yaml`, `ev:`).
* **[C] Combination.** The player rig uses Havok's `hkaAnimatedSkeleton` (ctor 0x884060F0, created in
  `ts4_if_get_u32_off0_88647668`, which sets `m_referencePoseWeightThreshold` (+0x20) from
  `g_ts4_script_constants+0x48` = **0.05**). Controls are `hkaDefaultAnimationControl` (vtable
  0x8803BD08, ctor 0x88408908) added by `hkaAnimatedSkeleton::addAnimationControl` (0x88406060) in the
  engine node builder `fn_887F3D98`; the sampler is 0x88406238. With Havok's partial-binding rule a
  bone takes the weighted average of only the controls that bind it, so a finger-only control
  supplies the whole finger pose while its weight is at least 0.05; below that it is blended
  toward the reference pose. **[I]** So the grip is a layered partial clip, not finger IK and not a
  static pose: body clip (27 tracks) + one `Hand_*` clip (38 tracks) on the same animated skeleton.
* **[I] Rule for a viewer:** sample the body clip, then overwrite bones 31..68 with the hand clip
  (any frame: the 11 frames are near-static) for `Hand_Default` (222/4244) by default,
  `Hand_Forehand` (223/4243) inside `Hand_FH_Pose` windows, `Hand_Serve` (220/4245) for serve clips,
  `Hand_Left_Swing_BH_2H` (221/4246) for two-handed backhands (it poses the left hand on the handle).
  Leave `*_Connect` at the reference pose.
* **Open [C]:** neither the hand-clip ids, nor `Hand_FH_Pose`'s crc, nor the Core indices/record
  numbers appear as constants in Swing_DLL code or in any other data file (all 1,250 Core.arc entries,
  and every entry of Global.arc, GlobalMem.arc and CareerMain.arc, searched for the ids and the names). The ids exist only in AnimationsDB and its crc dictionary, and no `"Hand_"` string
  is in the DLL. The selector must reach the records another way (Lua: the script server exports
  `CalcCrc32` (0x880E369C), so a script can hash the names; or a record scan by another field).
  The weights and blend times of the hand layer are therefore not known from code.
  `fn_886CB670` and `fn_886E0780` are the TakeList lookups by (id, setup tag) with a Women -> Men
  fallback that a hand-layer request would use [I].

## 3. String bed (C_RAC_TAMIT_XXXXX_00)

Not investigated in this pass (the task was redirected to code matching). Open: its material node in
`C_RAC_XXXXX_XXXXX_00.xdt`, the strings texture name, and the alpha-test/blend state.

## 4. Functions

| Address | Size | Name / state | Role |
|---|---|---|---|
| 0x88645200 | 0x8C | `ts4_find_name_index_88645200` (matched) | bone index of `B_Racket_Handle` |
| 0x886C73B8 | 0x148 | near-miss, 30 off: `src/xbox360/drafts/rm2_886C73B8_nearmiss.c` | racket-handle model position check |
| 0x88648998 | 0x6B0 | open | mirror set-up: partner map, sign masks, special bones, prop list |
| 0x8864AC98 | 0x170 | `ts4_anim_component_init_mirror_8864AC98` (matched, `src/xbox360/rm2_racket_anim_init.c`) | animation component init: finds service 0x642C8847, resolves skeleton node 0x681BDB25 and runs mirror set-up 0x88648998, then the xdata node 0x5E725030 via 0x8864A848 |
| 0x88647668 | 0x9C | matched | creates `hkaAnimatedSkeleton`, threshold 0.05 |
| 0x886480B0 | 0x4DC | open | model-space bone adjust (hkaPose, IK-like) [I] |
| 0x886CB670 | 0x108 | near-miss, about 64 off (existing `src/xbox360/drafts/me_886CB670_nearmiss.cpp`) | TakeList find by (id, setup tag), Women -> Men fallback |
| 0x886E0780 | 0x168 | open | same lookup, then plays the record |
| 0x886C5230 | 0xC0 | near-miss, 44 off: `src/xbox360/drafts/rm2_886C5230_nearmiss.c` | animation record -> ExtractPositionList entry |
| 0x887F3D98 | 0x8FC | engine | builds `hkaAnimatedSkeleton` + controls for a node |

Matching was checked with `TS4_MATCHING_DIR=$PWD/work/matching-b324 python3 tools/fn_check.py <src> <sym>=<addr>`. Already matched by others and used here: 0x88645200, 0x88647668, 0x88647708, 0x886459A8, 0x88649C88, 0x88648590, 0x8864A848, 0x886C8438, 0x88644990.
