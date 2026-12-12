# Cloth, face and draw-time look of the players (Swing_DLL)

Analysis agent RM3, 2026-12-12. Question: how does Top Spin 4 simulate shirt and shorts cloth, animate faces, and
change a player's look at draw time? The aim is for a viewer to reproduce what the game shows.

The work was cut short by a change of direction to byte-matching (section 6). The cloth CPU solver is decoded
end to end. Face and draw-time effects are mapped as far as strings, shader sources and entry points go.

**Sources and tools**
- Code: `orig/54540859/Swing_DLL.dll`, sha256 `a7f28b29…952ba9`, base 0x88000000.
- Disassembly: `work/ppcdis/target/release/ppcdis` (VMX128) and capstone 5.0.7.
- Interpreter: Python 3.13.18.
- Data: `Baked_Federer0.arc`, read with `tools/ts4_assets.py` `Archive`, from the retail ISO.

| File | Size (B) | sha256 |
|---|---:|---|
| `CLTH_TOP.bin` | 611,732 | `58a7be61c7404d2c654ba21b323ab8767e514c396f49ea15650f6140bd505c5f` |
| `CLMT_TOP.bin` | 209,088 | `06772f54b97558d38bcf911f0f0c1c2d36a88d0b2d5cfe3bb4aadf837d9af615` |
| `CLTH_BTM.bin` | 212,756 | `3dea3fbf3143e93266058f750f259ed2466df5dd22ccc258a687e08506422341` |
| `CLMT_BTM.bin` | 74,816 | `474d64d99a439817bced66b53031b8500bd62138f930d2949c2e35a816bdf23a` |
| `Physics.bin` | 893 | `af5cb4b94db16905aa54a1be89bd34b2acdffb2c408df878030ab0ff9476db7b` |

Nothing extracted is committed. HLSL sources were read from `Core.arc` in a scratch directory, and only
paraphrases and short identifiers are quoted here.

**Tags**
- **[code]**: read from the disassembly.
- **[data]**: measured on the files above.
- **[inf]**: inferred.

## 1. Cloth: the short answer

The game runs cloth on the **CPU, with VMX128**, not as a GPU memexport pass. Each frame it runs a position-based
Verlet solver with two substeps over one particle per vertex of the shirt or shorts mesh. Per substep it:
1. pulls every particle towards its skinned anchor;
2. solves stretch and bend distance constraints;
3. collides against up to 39 bone-attached ellipsoids.

It then recomputes normals and tangents and writes position, normal and tangent into a CPU copy of the mesh vertex
buffer. Every cloth parameter is baked into `CLTH_*.bin`; the only constants in code are gravity and damping.

### 1.1 Files

`CLTH_<TOP|BTM|DRS>.bin` and `CLMT_*.bin` are XBin images (docs/disc-data.md §3) with the header
`929c8457 <type>`. CLTH has type `a2dce375` and CLMT has type `9d94a9a5`, version 0x10.
- **Paths.** Built in `fn_8896A2D8` (`MEDIA\CLOTH\CLTH_`, `MEDIA\CLOTH\CLMT_`) and `fn_88958A90` (part names
  `CLTH_TOP/BTM/DRS`).
- **Binding.** `fn_888E7DE0` binds them to the data-spool mounts `ClothTop00:/Cloth`, `CmptTop00:/ClothMorphTarget`,
  `ClothBottom00:/Cloth` and `ClmtBottom00:/ClothMorphTarget`. The cloth resource has handle type `0x01E22D37` and
  the morph resource `0x0F7236DD` (both passed to `ts4_glue_handle_resolve_88923530`). [code]

### 1.2 CLTH layout [code + data]

The root at 0x14 is an array descriptor `{rel, count = 3}`. It holds one **LOD struct of 0x74 bytes** per mesh LOD
(`_000/_100/_200`); for Federer's shirt they sit at 0x20, 0x94 and 0x108. Every field below is a self-relative
descriptor `{rel, count, cap}`.

| LOD +off | Name | Stride | Federer TOP L0/L1/L2 | Meaning (evidence) |
|---|---|---:|---|---|
| +0x00 | Bodies | 0xD0 | 39/39/39 | Collision ellipsoids, see below. |
| +0x0C | BodyExtra | 8 | 39 | Two floats (0.75, 0.05), (0.625, 0.625)… Not read by the solver or by the processor set-up `fn_886E96C0`. **Unknown.** |
| +0x18 | BodyLists | 16 | 345 | `u32 body, 0, 0, 0`. Lists of candidate body indices, each ended by `body == nBodies` (39). A particle's list starts at `Particle.+0x34`. [code `fn_886E6470`, `fn_886E6BE8`] |
| +0x24 | Anchors | 0x40 | 1367/988/556 | +0x00 skinned anchor position (recomputed every substep); +0x10 bind position in the palette frame; +0x20 `(w0 f32, i0 u32, w1 f32, i1 u32)`; +0x30 `(w2, i2, w3, i3)`. 4-bone skinning; indices are palette or skeleton bone numbers. [code `fn_886E6D88`] |
| +0x30 | Welds | 16 | 115/93/79 | `u32 src, u32 dst, 0, 0`. After the solve, `particle[dst].pos = particle[src].pos` (UV-seam duplicates). [code `fn_886E6420`] |
| +0x3C | Particles | 0x40 | = vertex count | +0x00 position; +0x10 previous position; +0x20 contact point in the body's unit space; +0x30 u32 current contact body (39 = none); +0x34 u32 start of the BodyLists entry; +0x38 f32 anchor pull factor; +0x3C f32 solver weight `w`. |
| +0x48 | (G) | 8 | = vertex count | Two equal floats, the same values as `Particle.+0x38`. Not read by the solver. **Unknown.** |
| +0x54 | Stretch | 16 | 2562/1780/1001 | `u32 i0, u32 i1, f32 k, f32 kL`. |
| +0x60 | Bend | 16 | 2512/1734/973 | Same record as Stretch, with smaller `k`. |
| +0x6C | u32 | | 28 | Copied to processor +0x88, as a count of 16-byte units. Meaning unknown. |
| +0x70 | u32 | | 0 | |

- **Particle count.** It equals the vertex count of the mesh LOD, so particle *i* is vertex *i*.
- **Bottoms.** `CLTH_BTM` has 12 bodies and 532/340/184 particles.
- **Body record (0xD0).**
  - +0x00: local 4×4 matrix in the bone's space, a T·R·S that maps the unit sphere onto the ellipsoid. Radii are about
    10-21 cm on the shirt.
  - +0x40: world matrix.
  - +0x80: inverse world matrix. +0x40 and +0x80 are recomputed every substep; the file holds a baked rest state.
  - +0xC0 f32 `slide`: 0.75, 0.625, 0.5 or 0.25.
  - +0xC4 u32 skeleton bone index (Federer top: 24, 17, 13, 12, 11, 6, 7, 2, 25, 18).
  - +0xC8 f32 `r2`, the squared contact radius in unit space: 0.8649, 1.0, 1.0816, 1.3456, 1.44, 1.5876, 1.6384 or
    0.9025.
  - +0xCC f32 `cosLimit`. 0, or -0.5 on two bodies; it is used only when negative (§1.4 step 3).
- **Stretch and bend records.** The solver uses `s = kL / |d| - k`, so `kL` is `k` times the rest length; the
  morph rebuild `fn_886E8AF0` writes it as `k · |p1 - p0| · scale`.
  - Federer stretch `k` values: 1, 1/3, 1/5, 1/7, 1/9, 1/11…
  - Bend `k` values are about 0.02-0.04.
- **Solver weight `Particle.+0x3C`.** On Federer's top it is 0 for 407 particles (pinned to the skin), -1 for 115
  (the weld duplicates; they are overwritten afterwards) and 1…n for the rest. [inf] It is a distance-from-pin level
  that acts as an inverse mass, with `k` about 1/(2n+1) on the edge.
- **Pull factor `Particle.+0x38`.** 1.0 for 475 particles (snapped to the anchor every substep); 0.004 to 0.2 for
  the others.

### 1.3 CLMT (cloth morph targets) [code + data]

- **Layout.** The root holds 12 elements of 0x18 bytes: 4 morphs for each of the 3 LODs, in LOD order. Each element
  has two descriptors:
  - one array of `nBodies` records of 0x30 bytes: quaternion (x, y, z, w), translation (xyz, 0) and scale/radii
    (xyz, 0);
  - one array of `nParticles` vec4 records (positions).
- **Rebuild.** `fn_886E8AF0` (cloth command `0x3E27A012`) rebuilds the rest state from up to **8 weighted morph
  slots** (command +0x00..+0x3C = {element*, weight}, count at +0x40) and a uniform `scale` at command +0x168
  (script `ScaleClothes`, default 1.0):
  - `Anchor.+0x00` = `Anchor.+0x10` = `Particle.pos` = `Particle.prev` = Σ wₖ·morphₖ.pos[i];
  - every Stretch and Bend `kL` = `k · |p1 - p0| · scale`;
  - `Body.local` = compose(T = Σ wₖ tₖ, R = quaternion blend (`fn_881A4940`), S = Σ wₖ sₖ) via `fn_88701F28`;
  - `Body.world` and `Body.inv` are reset to identity.
- **Defaults and weights.** By default one slot is used with weight 1.0 (`fn_888E7DE0`). The player creator sets
  the slots and weights from morphology data in `fn_8894B8F8`, using `ga6_slot_ptr_886E6388`. [code]

So a viewer can take the CLMT positions of morph 0 of the LOD it renders as the rest shape (or blend 4 morphs).

### 1.4 The step (`fn_886E75E8`, called through `ts4_call_if_field1c_886E7780`) [code]

`this` is the processor plus 0x20. The processor set-up `fn_886E96C0` caches the LOD struct pointers; the fields
of `this` are:

| Offset | Field |
|---|---|
| +0x00 | Displacement per substep: `(0, -0.062784, 0, 0)` from 0x880FC770, which is 981 cm/s² · (1/125 s)² |
| +0x10 | Damping `(0.96, 0.96, 0.96, 0)` from 0x880FC760 (initialiser 0x886E7738) |
| +0x20/+0x24 | Bodies |
| +0x28/+0x2C | BodyLists |
| +0x30/+0x34 | Anchors |
| +0x38/+0x3C | Welds |
| +0x40/+0x44 | Particles |
| +0x48/+0x4C | Stretch |
| +0x50/+0x54 | Bend |
| +0x58, +0x60 | Two bone-matrix arrays for the bodies (glue handles 0x5113D883, 0x10B35007) |
| +0x5C, +0x64 | Two palette arrays for the anchors (0x146F5B7A, 0x705A77C3) |
| +0x6C | Freeze flag (handle 0x413DF12C; script `SetFreezeClothes`) |

The step is skipped when a global mode equals 0x165BBDE9.

**Frozen case.** If the freeze flag is set, or key 0xE33044BA is missing from the engine list at
`*(0x88D45B1C)+0x2C0`, the step only does:
- `skin(anchors, palette B)`;
- `ts4_init_elems_886E6FA0`: pos = prev = anchor, contact = none;
- `welds`.

**Running case.** Otherwise it runs two substeps. Substep 1 uses arrays A (+0x58/+0x5C) and substep 2 uses arrays B
(+0x60/+0x64). [inf] A is the half-way pose between the previous and the current frame, and B is the current pose.

```
substep(bodyMats, palette):
  verlet:  for each particle: v = pos - prev; prev = pos; pos = pos + damping*v + gravity      (0x886E6F30)
  skin:    anchor.pos = (Σ_k w_k M_palette[i_k]) * anchor.bind                                     (0x886E6D88)
  bodies:  body.world = body.local * M_bodyMats[body.bone]; body.inv = inverse(body.world)        (0x886E6728)
  pull:    for each particle: f = pullFactor
           b = BodyLists[p.listStart].body; if bodies[b].cosLimit < 0:
               a = normalize(inv_b * anchor.pos), q = normalize(inv_b * p.pos)
               if dot(a, q) < cosLimit: f = 1.0
           p.pos += (anchor.pos - p.pos) * f                                                       (0x886E6BE8)
  stretch; bend; stretch   (Gauss-Seidel, in file order):                                          (0x886E6898)
           d = p1 - p0; r = rsqrte(|d|²)      (hardware estimate, not refined)
           s = kL*r - k
           p0 += d * (-w0*s);  p1 += (p1 - p0_new) * (w1*s)
  collide: for each particle                                                                       (0x886E6470)
           if contact body b:  L = inv_b*pos; q = contact
               if dot(q, L-q) < 0 and |q|² - dot²/|L-q|² < r2_b:
                   q += (L-q)*slide_b;  if |q|² < r2_b: rescale q.xz so that |q|² = r2_b (y kept)
                   contact = q; pos = world_b * q
               else contact body = none
           if no contact: for b in BodyLists from p.listStart until b == nBodies:
               L = inv_b*pos; if |L|² < r2_b: contact body = b; rescale L.xz to |L|² = r2_b (y kept);
                   contact = L; pos = world_b * L; break
welds: particle[dst].pos = particle[src].pos                                                       (0x886E6420)
```

- **Timestep.** There is no dt; the step is frame-locked. One call means two substeps of 1/125 s each, which is
  0.016 s, about one 60 Hz frame.

### 1.5 Back into the mesh [code]

The render-side object (vtable at 0x880F34E4; update `ts4_if_call_seq_u32_off20_886E80A8`, sub-structure at +0xB0)
copies the mesh's D3D vertex buffer into CPU memory (`fn_886EA110`: lock, memcpy, element offsets). Each frame it
then runs:
1. `fn_886E7270`: face normals from the triangle-strip indices (u16, alternating winding, degenerates skipped),
   accumulated per vertex, weld pairs summed, then normalised.
2. `fn_886E7798`: tangents from the positions and the Float16_2 UVs.
3. `ts4_swan_write_packed_vertices_886E7110`: writes `pos.xyz` as float3, and the normal and tangent as Dec3N (×511,
   w = 1).

**Simulated positions replace skinned ones: there is no blend.** The particle positions are already in the mesh
frame, because the anchors are skinned by the palette. Pinned particles (pull factor 1.0) sit exactly on their
skinned anchor. [inf] The cloth mesh is drawn without GPU skinning.

`fn_886E7A28` also computes a normalised direction between two data-spool nodes, rotated by three Euler angles, and
stores it at +0xA0 (pointer at sub-structure +0x44). The CPU solver does not use it. [inf] It may feed a shader
(sweat gravity or wind); unknown.

### 1.6 Command queue (`GameDB:/GameDB/Cloth/CommandQueue`)

`fn_886EABC0` dispatches 0x170-byte commands (id at +0x44, target processor found from +0x4C):

| Command id | Effect |
|---|---|
| 0x3E27A012 | Morph rebuild (`fn_886E8AF0`) |
| 0x2D870A80 | `fn_886E8640` |
| 0x6A5C5E2C | `fn_886E8838` |
| 0x54BA0583 | Set the four matrix-array pointers |
| 0x553E3392 | Enable (`ts4_swan_set_enabled_886E7CC8`) |
| 0x79961388 | `ts4_bind_source_886E7578` |
| 0xA557224B | `ts4_bind_blob_886E7010` |
| 0xA5F9911D | Bind (`fn_886EA830`) |
| Several others | Run the step `+0x16C` times through vtable slot 2 (pre-roll), or set flags |

Class-name keys registered at `ts4_call_seq_lbl_880F345C_886E8448`: `CClothProcessor`, `CClothCommandHandler`,
`ClothUpdater` (whose tick is `ts4_tick_entries_886EB080`).

### 1.7 How to reproduce cloth in a viewer

1. Load the CLTH LOD that matches the mesh LOD, and CLMT morph 0 of that LOD (or blend all 4 with the player's
   morphology weights).
2. Rebuild `kL = k·|p1 - p0|` from the morph positions (scale 1).
3. Each 60 Hz frame:
   - build palette matrices that map `Anchor.+0x10` (bind position in the palette frame) into mesh space, and bone
     matrices for `Body.+0xC4`;
   - for the two substeps use (previous+current)/2 and then current, and run §1.4 exactly, with gravity
     (0, -0.062784, 0) cm per substep² and damping 0.96;
   - apply the welds.
4. Write the positions into the vertex buffer and recompute smooth normals over the strip triangles, merging welded
   normals.

Unverified points:
- the exact frame of the palette matrices (`Anchor.+0x10` is the mesh position rotated, (x, y, z)mesh →
  (-z, y, x));
- whether A is the half-way pose or the previous pose;
- the frame rate (60 Hz is assumed).

## 2. Face [code + data, partial]

- **Morph targets on the GPU ("DMorph").**
  - `DMorph_VS.hlsl` (in `Core.arc`) adds `DMorphWeight.xyzw` (and `DMorphWeight2` when `__MorphTargetCount8` is
    set) times per-vertex delta streams `DMorph0..7` (POSITION1..8) to the position. It does the same with
    `DNormal0..7` for the normal, then normalises.
  - Up to 8 targets. The tangent morph is commented out.
  - The CPU side is `CDisplayInterfaceMorph` (name key at `ts4_call_seq_lbl_880EFA80_88771440`), the
    `/DMorphList/DMorph` data list (`fn_88774018`), `CMorphXBIN` and `Morphs\GeometryPack.xbin` (`fn_8875C758`).
    [inf] Player-creator body morphs use the same path.
- **Facial animation.**
  - `CFacialManager` and `CFacialAnimSync` are engine names.
  - Script calls `FacialSetNumPlayers`, `FacialSetUpdate`, `FacialStartAnim`, `FacialStopAnim` and
    `FacialResumeAnim` are registered in `fn_887AF990`.
  - Callbacks `StartFacialAnimation`, `UpdateFacialAnimation` and `StopFacialAnimation` are registered in
    `ts4_register_three_callbacks_889C5DF0`.
  - The data is in `Core.arc`:
    - `Media\FacialAnimation\facialdata.bin`: XBin `dbd774f1 68765c59`, 1,154,426 B unpacked, root array of 821
      records; loaded by `fn_888CE028`.
    - `Media\FacialAnimation\FacialAnimGroup.bin`: XBin `d2c1f1f6 a44ae067`, 28,248 B, 877 records; loaded by
      `fn_888E7928` together with `FrameSynchro/Frame[2]/FacialAnimEventList`.
    - Per-head morph files `Media\FacialAnimation\FacialMorph\%s%sFA_%s.bin` (`fn_888F7160`, `fn_8886A998`), keyed by
      the head parts `?_HUM_HEADX/MOUTH/EYESI/EYESE/ELASH`.
  - The swing AnimationDB carries 1,934 `FacialEvents` (docs/disc-data.md §4).
  - [inf] Faces are driven by DMorph weights from timed facial events, not by face bones. That is consistent with
    the 5,850 Havok clips not animating face bones. No lip-sync or phoneme strings exist.
  - Formats not decoded.
- **Wrinkle maps (look, per frame).**
  - `WrinkleTechnique.hlsl` blends two compressed wrinkle normals (`WrinkleMap` RG and BA) into the tangent-space
    normal. The weights come from `WrinkleMaskMap` (four channels × two ranges) dotted with the
    `WrinkleMaskWeights1/2` vectors, with `WrinkleScale`.
  - `fn_888F69A0` writes those three parameters into the head material (`%c_HUM_HEADX_XXXXX_00_Player0%d`,
    sub-material `BackLight_00`), with textures `WrinkleMap_Player0%d` and
    `Media\Display\Scenes\PlayerCreator\Wrinkles\`.
  - [inf] The weights follow the facial animation.
- **FaceGen.**
  - `PlayerCreatorSpool:/…/FaceGen/FaceGenData[@FaceGenMesh="%s"]` (`fn_8817BE78`, `fn_8817C0D0`) generates
    created-player heads (`FacialGeneration`, `ts4_init_slot_callbacks_888FB838`).
  - Retail heads such as Federer are baked.
- **Bandana and hair bones `Bone01..`.**
  - `Physics.bin` (in each `Baked_*.arc`, type `2d547a13`) names the `B_Hips…B_Neck…B_Head` hierarchy path,
    `Ragdoll_Root_Bone01`, `Capsule03`, `B_Neck` and `Ragdoll_B_Head01..03`.
  - The sibling `Physics.hkx` holds an hkpPhysicsData plus an hkaRagdollInstance (docs/havok.md).
  - [inf] The bandana tail bones are a Havok rigid-body chain attached to `B_Head` (`CPhysicResourceLoader`,
    `Common\Physics\`), simulated by Havok and mapped back onto the `Bone01..` palette bones.
  - The mapping code was not traced.

## 3. Other draw-time changes to the look [code + shader source]

- **Sweat.** This is a GPU fluid simulation in texture space.
  - `SweatGravityPass` (`vs_SweatGravity`) renders the world gravity vector (0, -1, 0) into tangent space per texel.
  - `SweatSimulationPass_Player0` advances a 128×128 `FluidMap`. Rate parameters such as `ProductionRateEvaporation`
    come from `DisplayResources:/…/Material[@Name="SweatSecondPass"]`, and `PasttimeSweat` drives it.
  - The pixel shader `ComputeSweatNormalAndGloss` (`SweatVisualization.hlsl`) turns fluid alpha into drop and trail
    normals using `DropMap` and `TweakDropBrightnessSpecular`. It adds specular, times the length of the base colour,
    times the reflection cube.
  - This is the likeliest user of the memexport path in docs/renderer-map.md row 6. [inf]
- **Dirt, grass and sweat stains.**
  - Outfit packs `*_DST` (dust or clay), `*_GRA` (grass) and `*_SWE` (sweat) sit next to the clean textures.
  - `TextureBlending_PS.hlsl` with `PamTextureBlending_BlendFactor` blends overlays into render-target textures.
  - The strings `SWEAT` and `DIRTY` (0x880D4600/08) select the material variant.
  - [inf] Per-match dirt and sweat levels blend those overlays into the outfit diffuse.
- **Skinning.** `Skin.hlsl` uses 4-bone matrix-palette skinning (3×4 `SkinMatrix[]`).

## 4. Unknowns

- `BodyExtra` (+0x0C), `G` (+0x48) and the LOD tail word (28).
- The matrix-array sources (half-way or previous pose).
- The facial file formats.
- The Physics.bin record layout and the Havok-to-`Bone01` mapping.
- The sweat simulation shader itself (only compiled `.vso`/`.pso`).
- The meaning of the 0xA0 direction vector.

## 5. Function index (cloth module 0x886E6000-0x886EB130)

| Address | Proposed role | Status at writing |
|---|---|---|
| 0x886E75E8 | `Cloth_Step` (two substeps) | matched, `rm3_cloth_step_886E75E8` (§6) |
| 0x886E6F30 | Verlet integrate | matched earlier (`me_ts4_verlet_integrate_886E6F30.c`) |
| 0x886E6D88 | Skin anchors | near-miss, 88 off (§6) |
| 0x886E6728 | Update body world and inverse matrices | near-miss, 36 off (§6) |
| 0x886E6BE8 | Anchor pull | earlier near-miss draft (`drafts/me_886E6BE8_nearmiss.c`, 97 off) |
| 0x886E6898 | Distance-constraint pass (4× unrolled) | near-miss, 67 off (§6) |
| 0x886E6470 | Ellipsoid collision | earlier near-miss draft (`drafts/me_886E6470_nearmiss.c`, 165 off) |
| 0x886E6420 | Welds | matched earlier |
| 0x886E6FA0 | Reset particles to anchors | matched earlier |
| 0x886E7270 / 0x886E7798 / 0x886E7110 | Normals / tangents / VB write | 7798 and 7110 matched earlier |
| 0x886E96C0 | Processor resource bind | open |
| 0x886E8AF0 | Morph rebuild | open |
| 0x886EABC0 | Command dispatch | open |
| 0x888E7DE0 | Bind cloth resources to mounts | earlier near-miss draft |

## 6. Matching results

Byte-exact matches (single-function checker, MSVC 16.00.10224, `/Oc`; `TS4_MATCHING_DIR=work/matching-latest`).
Specs are `work/specs/Q5K/rm3_*.json`; each spec's context/include list is the command that matched.

| Address | Size | Symbol | Source | Route |
|---|---|---|---|---|
| 0x886E75E8 | 0x150 | `rm3_cloth_step_886E75E8` (Cloth_Step) | `src/xbox360/rm3_cloth_step.c` | LTCG, stand-ins for the 4 unmatched solvers (`rm3_ctx_cloth_step.c`, `flags(/Ob1)`) |
| 0x886EAB58 | 0x68 | `rm3_cloth_unbind_all_886EAB58` | `src/xbox360/rm3_cloth_unbind_all.c` | plain (also matches LTCG) |
| 0x886E9DC8 | 0x94 | `rm3_xdata_strings_ctor_886E9DC8` | `src/xbox360/rm3_xdata_strings_ctor.c` | LTCG |
| 0x886E9A38 | 0x12C | `rm3_xdata_services_ctor_886E9A38` | `src/xbox360/rm3_xdata_services_ctor.c` | LTCG |

Cloth_Step notes: the callers' register use is what the link sees, so the step matches once its callees keep
r3 (the four leaf solvers) and the body update clobbers it (it calls memcpy and the inverse). The key search
`ts4_find_u32_88165170` must be linked without its body: with `q5s_nm_find_keyword.c` in the link the caller keeps
the list end in r8 instead of r30 (2 instructions off). Replace the stand-ins with the real sources once the
solvers match.

Near misses (best source in `src/xbox360/drafts/`, entries in `docs/agents/q5/escalate.json`):

| Address | Size | Proposed name | Draft | Off | Blocker |
|---|---|---|---|---|---|
| 0x886E6D88 | 0x1A4 | skin anchors | `rm3_cloth_skin_anchors_nearmiss.c` | 88 | VMX load order and v32-v63 allocation |
| 0x886E6728 | 0x170 | update body world/inverse | `rm3_cloth_bodies_nearmiss.c` | 36 | loop-head schedule |
| 0x886E6898 | 0x34C | distance-constraint pass | `rm3_cloth_constraints_nearmiss.c` | 67 | schedule of unrolled copies 3-4 |
| 0x886E9BC8 | 0x128 | cloth instance constructor | `rm3_cloth_ctor_nearmiss.c` | 45 | table count load hoisted over field stores (alias info) |
| 0x886E9EE0 | 0x230 | join part strips into one u16 index buffer | `rm3_strip_index_build_nearmiss.c` | 131 | global load hoisted out of loop (alias info) |

The constraint layout from the draft: link = `{u32 a, u32 b, float bias, float rest}` (16 bytes), particle =
`pos` at +0x00, inverse mass at +0x3C, 64 bytes; `f = rest*rsqrte(|d|^2) - bias`. The strip builder adds 2
stitch indices before a strip when the running count is even and 1 when odd (repeat of the previous index),
which keeps the winding of the next strip; the buffer is rounded up to 16 indices.

Not attempted: 0x886E96C0 (processor bind, 0x374), 0x886E8AF0 (morph rebuild, 0x8B4), 0x886EABC0 (command
dispatch, 0x4BC), 0x886E7270 (normals, 0x308), 0x886E94E0 (release, inline vector erase), 0x886EA110,
0x886EA398, 0x886E8640, 0x886E8838, 0x886E7A28, and the face-side code.
