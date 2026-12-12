# Character mesh pipeline (Swing_DLL, Xbox 360)

Status: partial. Written from disassembly of `Swing_DLL.xex`
(sha256 `dfa71292...fac44`, flattened image `orig/54540859/Swing_DLL.dll`) and from data in
`Baked_Federer0.arc` and `Core.arc` (PlayerSetup.bin, key `798A36DD`, sha256 `4423ecf9...792d`).
Labels: **[code]** read from the instructions, **[data]** measured on disc files,
**[inf]** inferred.

No exporter changes were made (`tools/ts4_mesh.py`, `tools/ts4_assets.py` are untouched); the
fitted garment rotation post-process (scratchpad `fix_frames.py`) is still what the exporter
pipeline relies on. Section 6 says what the code-based replacement would be.

How the addresses were found: the whole `.text` (0x88150000, 0x9B07B8 bytes, file offset 0x14BA00)
was disassembled with `work/ppcdis` and a `lis`+`addi/ori/lwz` constant-xref index was built
(scratch tooling, not committed). Hashes are `zlib.crc32` of names, resolved with
`work/disc/names/strings.txt`.

## 1. Load path

| Address | Size | Role | Evidence |
|---|---|---|---|
| `fn_88758A00` | 0x210 | **CreateMeshFromRecord(this, rec, name)**: builds the vertex declaration, the groups, the bounding sphere, and the `<name>_MainVB` vertex buffer | [code] calls `fn_88749920`, `fn_887395A8`, `fn_88714790`, `fn_8871F490`, refs `"_MainVB"` (`0x880F12C0`) |
| `fn_88749920` | | vertex declaration from the ten element slots at rec+0x28..0x4C (already documented in `docs/assets.md` s4) | [code] |
| `fn_887395A8` | 0x7D4 | **BuildGroups(meshobj, rec, name)**: walks the 0x38-byte groups at rec+0x1C | [code] `mulli 0x38`, `"IndexedTriList"`/`"TriStrip"` compares |
| `fn_88714790` | 0x174 | **ReadBonePalette(meshobj, rec)**: copies the bone-name array at rec+0x20 into meshobj+0x00 (names) and fills meshobj+0x10 with 0..n-1 | [code] |
| `fn_8871F490` | 0x3DC | **ResolvePaletteToBoneList(meshobj)**: for every palette name looks up `PlayerSetup:/Setup/BoneList` (node hash `0xD5F638D8` = `BoneList`, children compared by `Name` `0xFE11D138` hash) and stores the BoneList index (or -1) into meshobj+0x10[i]; sets byte meshobj+0x70 if any name is missing | [code] |
| `fn_88739D80` | 0x92C | the same group build from an XML/XDT `Group` node (hashes `LOD` `0x80917BF5`, `0x48C34EA0`, `0xABCA359E`) | [code] |
| `fn_8896F348` | 0x4F0 | player cloth hookup: for a garment geometry forces the LOD digit (name char 0x15) to `'0'`, builds `Common\Cloth\CLTH_<part>`, `CLMT_<part>`, `<..>_Processor`, `<..>_LOD0_Updater` | [code] strings `0x880D4434..0x880D4478` |
| `fn_886E8448` | | registers `CClothProcessor`, `CClothCommandHandler`, `ClothUpdater` factories (`0x886E80E8`, `0x886E8228`, `0x886E7FC8`); ClothUpdater ctor `0x886E9BC8`, vtable `0x880F34E4` | [code] |

`fn_88758A00` flow [code]:

```c
int CreateMeshFromRecord(Mesh *self, const MeshRecord *rec, const char *name)
{
    VertexDecl decl;   /* local at sp+0x50 */
    MeshObj   obj;     /* local at sp+0x90 */
    int ok = BuildVertexDecl(&decl, rec) & 1;          /* fn_88749920 */
    ok &= BuildGroups(&obj, rec, name);                /* fn_887395A8 */
    if (rec->bounds != -1) {                           /* rec+0x24 -> {rel vec, f32 radius} */
        obj.sphere_center = *(vec4 *)rel(rec->bounds);
        obj.sphere_radius = rec->bounds->radius;
    } else { obj.sphere_center = 0; obj.sphere_radius = g_ts4_script_constants[8]; }
    if (ok) {
        if (obj.flags & 0x100) {                       /* skinned declaration */
            int a = ReadBonePalette(&obj, rec) & 1;    /* fn_88714790 */
            if (!(ResolvePaletteToBoneList(&obj) & a)) /* fn_8871F490 */
                obj.flags &= ~0x100;
        }
        strcat(name, "_MainVB");
        obj.vb = ResourceCreate(g_display->res + 0x34, &decl, hash(name));  /* fn_88222BE8 */
        ...
    }
}
```

## 2. Record and group layouts (code-confirmed fields)

Mesh record (start = file offset 0x14): as in `docs/assets.md` s4, plus:

* rec+0x1C groups `{rel, count, cap}` of 0x38-byte groups [code].
* rec+0x20 bone-name array, or -1 (no skinning) [code, `fn_88714790`].
* rec+0x24 bounding sphere: pointer to `{rel -> vec4 centre, f32 radius}` [code, `fn_88758A00`].
* **No transform matrix exists in the record** [code: `fn_88758A00` reads only +0x1C, +0x20, +0x24, the slots and +0x50].

Group (0x38 bytes), as read by `fn_887395A8` (r26 = group+0x20) [code]:

| Off | Field | Copied to draw-group object (0x40 bytes) |
|---|---|---|
| +0x00 | index array `{rel, count, cap}` u16 | IB data (memcpy count*2) |
| +0x18 | -> bounding sphere `{rel vec4, f32 r}` | +0x00 centre, +0x28 radius |
| +0x1C | **material id** (1-based sub-material; 0 = single material) | +0x1C |
| +0x20 | -> group name (`GRP_*` / `KeyNull`) | crc32 -> +0x14 |
| +0x24 | -> primitive name | `IndexedTriList` -> type 4, prims = +0x04 count / 3 path; `TriStrip` -> type 6, prims = count-2 (stored +0x30 type, +0x24 count) |
| +0x28 | **LOD level** (0 = highest) | +0x18 |
| +0x2C | u8: 1 = skip this group entirely | +0x2C |
| +0x30 / +0x34 | primitive count / index count | |

The index buffer resource is named from `name + material id + LOD + group name` (itoa via
`fn_8856BD18`), hashed (`fn_88608590`) and shared if it already exists. Each draw group is
registered with `fn_88223638(meshobj+0x40, groupNameHash, lod, matId, index)`.

## 3. Answers

### Q2 Group / LOD selection [code + data]

The rule is explicit, not a heuristic: group+0x28 is the LOD level and group+0x1C the material id.
Measured on Federer0 [data]:

* `M_HUM_BODYX` 33 groups = LOD 1 (groups 0-10), LOD 2 (11-21), **LOD 0 (22-32)**; material ids
  1 (first ARMSX_00, CHEST_00/01/02, PELVI_00), 2 (second ARMSX_00, ARMSX_01, a second CHEST_01,
  HANDS_00), 3 (LEGSX_00/01).
  So `GRP_PELVI_00` uses material 1 (CHEST), not LEGS as the exporter assumed, and `GRP_HANDS_00`
  uses material 2.
* `C_RAC_RACKT` 3 groups: LOD 0, 1, 2 over the same vertices.
* `M_TOP_PFEDX_000`: both groups LOD 0, material ids 1 and 2 (torso, sleeves) -> separate parts,
  both drawn. `_100` / `_200` files hold LODs 1/2 as separate Geometry nodes (all their groups have LOD 0).
* `M_HCX_BDANA`: 30 groups = 10 material ids x 3 LODs.

Draw selection: groups whose LOD field equals the current LOD of the geometry. The geometry's
LOD distances come from the Hierarchy `LODList/LOD{Level, Distance}` (hashes `0x88040E79`,
`0x80917BF5`, `0x5B2BE317`, `0xE5E4F8D7`; Federer: level 1 at 1000, level 2 at 1500 cm),
read by `fn_886FE710` [code ref]. For the export, LOD 0 = groups with field +0x28 == 0.

Body-part hiding [data, inf]: the body Geometry in `Hierarchy.xdt` carries a list (element hash
`0xEBD4A36E`, children `0xABCA359E {Name}`) of `GRP_LEGSX_00, GRP_LEGSX_01, GRP_CHEST_00,
GRP_CHEST_02, GRP_HANDS_00, GRP_ARMSX_01`. Read by `fn_886FDE58` / `fn_88727380` [code ref,
not decompiled]. The missing names (`GRP_ARMSX_00`, `GRP_CHEST_01`, `GRP_PELVI_00`) are the parts
covered by the shirt and shorts, so this is the **visible group list** [inf].

### Q1 Garment rotation [data + code, partly inf]

* The mesh record has no matrix [code], and Hierarchy.xdt Geometry nodes of the player have no SRP [data].
* `PlayerSetup.bin` `Setup/Pose` holds the bind pose: `MatrixList` (100 row-major matrices,
  [0] = identity, [i+1] = bone i world) and `FigMatrixList` (= the inverses; checked on bones 1, 14, 17,
  24, 29). Bone positions are in the mesh frame (left = +x, hands at (+-63.8, 118.5, 6.0) where the
  wristbands are). The body, head, shoes, socks, wristbands fit this frame with **no rotation** [data].
* Garment LOD0 files are the exception, LOD1/2 are not [data, `bindfit.py` median distance to
  weighted bone joints, cm]:

  | mesh | identity | raw = (z, y, -x) of bind frame |
  |---|---|---|
  | M_TOP_PFEDX `_000` | 21.5 | **14.3** |
  | M_TOP_PFEDX `_100` | **15.4** | 20.0 |
  | M_BTM_SHORT `_000` | 21.6 | **17.7** |
  | M_BTM_SHORT `_100` | **18.2** | 22.0 |
  | M_HUM_BODYX | **8.8** | 44.6 |

  So garment LOD0 vertices are stored in the **Havok skeleton frame** `(x,y,z)_havok = (z, y, -x)_mesh`,
  while every other mesh, including the garment's own `_100/_200`, is in the mesh/bind frame.
* `fn_8896F348` [code] ties exactly the LOD0 name (`..._00_000`, char 0x15 forced to `'0'`) of a
  garment to the cloth data `CLTH_<part>`/`CLMT_<part>` and a `<..>_LOD0_Updater` (class
  `ClothUpdater`, vtable `0x880F34E4`). The cloth simulation runs in Havok space and writes the
  LOD0 garment positions itself, so those files were exported in Havok space [inf: the updater's
  write loop is not decompiled yet]. Body parts are skinned on the GPU with the `FigMatrixList`
  palette (mesh frame), so they need no extra transform.
* Exporter rule to replace the fit: for a mesh that has a `CLTH_<part>` file in the archive and is
  the `_000` file, convert positions/normals with `(x,y,z)_mesh = (-z, y, x)_raw` before the usual
  mesh->skeleton mapping. [inf; matches the fit above]

### Q3 Palette and blend indices

* Palette slot -> `PlayerSetup BoneList` index (not the 71-bone Havok skeleton) [code, `fn_8871F490`].
  BoneList has 69 named bones + 30 empty slots (capacity 99) [data]; rows are
  `{Name, Parent, ParentIndex, HavokIndex}` (HavokIndex = -1 on disc, filled at run time) [data, layout `9E65549B`].
* Hair/bandana `Bone01..Bone19` are not in the disc BoneList; they must be appended at run time
  into the empty slots by the per-player hair physics (`Physics.hkx`, `Root_Bone01` referenced by
  `fn_8872EDA0`) [inf, not decompiled]. Unresolved names get index -1 and set the mesh's
  missing-bone flag (+0x70) [code].
* The 3-i weight/index pairing: not confirmed from code yet (it lives in the vertex shader).
  [data] the body fits at 8.8 cm with `3-i` and 54.6 cm with `i` against the bind pose.

### Q4 Coordinate frame [data]

Vertices are in the bind-pose frame of `PlayerSetup` (`MatrixList`), left = +x, Y up, cm. This is
the "mesh frame" of the exporter; the Havok skeleton frame is `(z, y, -x)` of it. Exception: cloth
LOD0 garments (Q1).

## 4. Draw-group object (0x40 bytes, built by `fn_887395A8`) [code]

```
+0x00 vec4 sphere centre   +0x10 u32 IB name hash   +0x14 u32 group-name hash
+0x18 u32 LOD              +0x1C u32 material id    +0x20 IB resource
+0x24 u32 primitive count  +0x28 f32 sphere radius  +0x2C u8 skip   +0x2D u8 has IB
+0x30 u32 D3D primitive type (4 list, 6 strip)
```

## 5. Unknown

* The draw-time LOD switch and visible-group filter code (`fn_88223638` consumers, `fn_886FDE58`).
* The cloth updater's vertex write (would prove Q1's frame change in code).
* Who fills `HavokIndex` and appends hair bones to BoneList.
* The skinning vertex shader (index byte order).
