# Independent full-object exact cross-check

`tools/verify_exact_objects.py` is a second checker for the matched Swing
functions. It is independent of `tools/matching.py` and objdiff, and it is
adapted from the StreamyUnkle fork (PR #11, git ref `pr11`, commit
`faf709ba838a2579e1a25881414a0378d6ea4cf9`). It never uses objdiff similarity.
For each function that main claims, it checks:

- the whole extent in the split target object and in the rebuilt object;
- the target bytes against the retail image;
- every relocation, resolved to a virtual address and addend;
- the function's `.pdata` entry.

It fails closed on anything it cannot model. This page gives the run against
build b324 and explains every function it rejects.

## Tools

| File | SHA-256 (as run) | Origin |
|---|---|---|
| `tools/verify_exact_objects.py` | `d374106a3b8c6d5af954d5749a5a81a7178792df636d7a7e214ab61c35877581` | fork file `01e850b4…`, inventory and layout rewritten for main |
| `tools/ppc_exact_coff.py` | `e76407e33b0a3304f2e349df4cf800138e0780e6b97eefc9ef701eaa5fbc6396` | fork file `3e6e3e4c…`, one regex fix (below) |
| `tools/flatten_pe.py` | `a5619bd43c32f6f2e037a911e89921b8d2b2d033d479ff8400a61a3dd1eb5c76` | fork file `fdb0e013…`, default input path only |

All three use only the standard library. They were run with Python 3.13.18.

**What changed from the fork:**

- **Inventory.** The fork read its own unit manifests and build receipts. The
  checker now reads:
  - `MATCHING_UNITS`, parsed from `tools/matching.py` as an AST literal and
    never executed;
  - `config/54540859/ltcg_units.json` and `config/54540859/objects.json`;
  - a finished `tools/matching.py` work directory: `analysis/symbols.txt`,
    `analysis/splits.txt`, `split/obj/`, `rebuilt/`,
    `objdiff-project/objdiff.json` and `report.json`.
- **Provenance checks.** The fork's receipt checks (`INPUTS.json`, the pinned
  tool hashes) have no counterpart in main and were dropped. The receipt
  records the SHA-256 of every input instead.
- **Verdicts.** Every function now gets its own verdict. The fork stopped a
  unit at its first failure. The fork's whole-object inventory condition (the
  external functions defined equal the claimed set) is reported per unit,
  separately from the function verdicts.
- **Extra bindings.** Two checks were added: a name's `_XXXXXXXX` suffix must
  equal its `symbols.txt` address, and the function must lie inside its unit's
  `splits.txt` `.text` range.
- **Duplicate definitions.** These are classified by COMDAT selection. With
  `/Gy` every function is a COMDAT, so only duplicates whose every copy is
  `IMAGE_COMDAT_SELECT_ANY` count as link-legal.
- **Regex fix.** `symbols_index` also accepts section names without a leading
  dot (`BINK`, `BINKCONS`, `BINKDATA`, `BINKBSS`, `RADCODE`, `RADDATA`). With
  the fork's regex these symbols were silently missing, and 140 functions in a
  b323 trial run failed as "unresolved relocation name `g_ts4_event_value`",
  `lbl_8814B45C`, `lbl_8814B910` or `fn_88B0xxxx`. This fixes the parser. It
  does not relax any check: each relocation must still resolve to the same
  address on both sides.

No check was loosened to clear a disagreement. The relocation normalization,
the extent rule, the alias rule and the pdata rule are the fork's.

## How to run

These steps use the inputs below.

- `orig/54540859/Swing_DLL.xex`: SHA-256
  `dfa71292f75a649773c280de7bc2688e6e47e473aba397c248fb4204c45fac44`.
- The decompressed PE Jeff extracts from it, at `orig/54540859/Swing_DLL.dll`:
  13,848,064 bytes, SHA-256
  `a7f28b29ef72fcc88c9b7c8208d27367b2e1bcfdafbeaddc49b9e8d32f952ba9`.
- A finished `tools/matching.py` work directory. The build used here was b324:
  `work/matching-latest -> matching-b324`, Xbox 360 `cl.exe` 16.00.10224.00,
  patched Jeff 0.3.5 and objdiff-cli 3.7.1. Its inventory is at commit
  `d24a4e2`.

The flat image and the receipt are game-derived or large. Keep them under the
ignored `work/` directory and never commit them.

```sh
mkdir -p work/exact-crosscheck
python3 tools/flatten_pe.py --output work/exact-crosscheck/Swing_DLL.flat.pe
# Mapped 16073728 private bytes; SHA-256 d78f393eb434b283040f002cd5346b0a70732df8b1fc0798c7a0be8546f27997
python3 tools/verify_exact_objects.py \
  --pe work/exact-crosscheck/Swing_DLL.flat.pe \
  --work-dir work/matching-latest --rev d24a4e2 \
  --out work/exact-crosscheck/receipt-b324.json
```

The run takes about 3 minutes 15 seconds. It exits with status 1 while any
function or unit is rejected; that is expected today. The receipt's
`inputs` block for this run recorded these hashes:

| Input | SHA-256 |
|---|---|
| flat PE | `d78f393eb434b283040f002cd5346b0a70732df8b1fc0798c7a0be8546f27997` |
| `analysis/symbols.txt` | `c00d1f7614f057ba16fb3cb0bf7787d5a293fa14dae954d6d9c1ee8aa8f5d386` |
| `analysis/splits.txt` | `ebb71d38e28186dd88ea8fb66ad0f5edd057dbae65c579ba51dddc31f66a5d26` |
| `tools/matching.py` @ `d24a4e2` | `3d67b7bd8b6dbfd61d8af41844c065cd751349f772ee8d9c0147ac29acf04dbc` |
| `ltcg_units.json` @ `d24a4e2` | `73a83ed242e63fb30cd3d8f75af3daa9f8750bf3601caa3f398897295de7f9af` |
| `objects.json` @ `d24a4e2` | `584c930e425f15e909d1b798acea34befafcd363277dc391e63458366a0e8f01` |
| `symbols.seed.txt` @ `d24a4e2` | `dd5747f9ad302bc3be974fdb2eb45c9cb90b26cb967773ec46eeb4091d7f09f8` |
| `objdiff.json` | `a9fa93fb888831c9aec4d3e2c3f3e7fd96747c05e7efa3ff60f04f9187cf95b4` |
| `report.json` | `ad2a5226758856cc6b3299a6be1a5df08e9845df4b412b1ded0547bbe724295e` |
| receipt (not committed) | `fa71691396290bc160961dca9709782c4f005515eed9f65033cc7e424c34ed67` |

Use `--only src/xbox360/<file>` (repeatable) to check single units.

## Results (b324)

| | Units | Functions | Code bytes |
|---|---|---|---|
| Claimed by main (`MATCHING_UNITS` + `ltcg_units.json`) | 5,100 | 35,549 | 3,917,128 |
| objdiff at 100% (`report.json`) | | 35,549 | 3,917,128 |
| **Verified exact by this checker** | | **33,857** | **3,469,220** |
| Rejected | | 1,692 | 447,908 |
| Units passing every function *and* the whole-object inventory | 3,653 | | |

| Route | Units | Functions claimed | Exact | Rejected |
|---|---|---|---|---|
| plain (`MATCHING_UNITS`) | 3,882 | 33,896 (3,572,692 B) | 33,662 (3,441,200 B) | 234 |
| LTCG (`ltcg_units.json`) | 1,218 | 1,653 (344,436 B) | 195 (28,020 B) | 1,458 |

**Agreement with objdiff.** objdiff and `tools/matching.py` accept all 35,549
functions. Every function this checker accepts, objdiff also scores at 100%.
It rejects 1,692 that objdiff accepts.

**No rejection is a code mismatch.** For each of the 1,692 rejected functions,
a triage pass (a scratch script, not part of the checker) masked the
relocation fields of both sides. With those fields masked, the rebuilt code is
byte-identical to the split target and to the retail image. Every rejection
comes from one of these:

- a split-object convention;
- a naming or linkage difference;
- a construct the fork's relocation model does not cover;
- the LTCG route's construction.

The exact functions carried 24,536 REL24, 19,683 REFHI/REFLO-pair and one
REL14 relocations. No other relocation kind appeared, and none was rejected as
unsupported.

The nine functions that the fork's `compiler_flag_exceptions` cover all pass.
See [matching-decomp.md](matching-decomp.md).

## Triage of every rejection

### Plain route: 234 functions

| Count | Checker reason | Cause | Verdict |
|---|---|---|---|
| 111 | target/flat retail full extent | **Jump tables.** Jeff zeroes the table words in the split `.text` and adds ADDR32 relocations against `$LN<addr>` labels (see `docs/matching-build.md`). In all 111 functions, the only words that differ from retail are those zeroed `$LN` ADDR32 slots. | Checker limitation: the split-object convention. The rebuilt side also uses function-local `$LN<n>` names, which no registry can resolve. |
| 68 | base alias registry/slot mismatch | **Float literals.** The rebuilt object references MSVC literal COMDATs `__real@XXXXXXXX`; the target references `lbl_` data. At all 216 such slots, the retail bytes at the target address equal the literal's value. | Checker limitation: names are resolved through `symbols.txt` only. |
| 5 | base alias registry/slot mismatch | **Local switch tables.** Compact switch tables `$T<n>` and `$LN<n>` labels (zlib `inflate`, `inflate_blocks`, `inflate_codes`, `ts4_sample_rate_lookup_884FF7F0`, `ts4_type_size_883EECF8`). | Checker limitation. |
| 6 | base alias registry/slot mismatch | **Unregistered names.** The rebuilt object calls a name missing from the build's `symbols.txt`, but its `_XXXXXXXX` suffix equals the target address. The functions are `ts4_dtor_wrapper_88152278`, `ts4_latch_swing_readiness_886B0380` and four `lib4_trio*` format and parse functions. Example pairs: `fn_889A3C20` and `ts4_tracker_shell_owner_dtor_889A3C20`, `ts4_swing_mode_category_select_886B0250` and `ts4_swing_category_select_886B0250`, `fn_8819E4F0` and `lib4_trio_TrioWriteDouble_8819E4F0`. | Registry gap, not a code difference. The fork's alias rule accepts only `fn_` or `lbl_` aliases. |
| 20 | external function definition count 0 | **Static functions.** Functions that zlib marks `local` are `static` in the rebuilt object (`ex3_zlib_trees.c` ×12, `png2_zlib_trees.c` ×7, `png2_zlib_inftrees.c` ×1). Jeff's split makes them external. | Linkage difference; the code is exact. |
| 6 | external function definition count 0 | **Different names.** The rebuilt object defines the code under another name. `tw1_881540C8.c` defines `ts4_flagged_object_create_extra_881540C8` for the claimed `ts4_create_lobby_message`. Five `.cpp` units define the C++-mangled name of a C-named claim: `ts4_lookup_hash_8866DF18`, `ts4_find_and_notify_88658968`, `ts4_rend_handle_value_width_88778DC8`, `ts4_rend_ref_holder_release_88778AD0` and `ts4_glue_pointer_kind_887EAD58`. Checked under the rebuilt object's own name, the code and effective relocations are exact. | Naming disagreement, not a code difference. objdiff pairs these despite the names. |
| 6 | relocation-masked code differs | **Missing target relocations.** These are `__imp_` import-pointer loads, plus calls in two of them. The split target has no relocation records at those slots. The rebuilt REFHI/REFLO and REL24 records resolve to exactly the addresses that the retail instructions encode: for example, `__imp_KeTimeStampBundle` at 0x880008D8 and `ObReferenceObjectByHandle` at 0x88AFFF90. The functions are `fk_014`, `fk_029`, `fk2_003`, `fk2_o1_002`, `d2c_asm2c_o1_88451E90` and `fam4_v1_o1_000`. | Checker limitation: Jeff omits these relocations. |
| 6 | REFHI lacks REFLO | **Several REFHI before their REFLOs.** The code issues several REFHI against one symbol before the matching REFLOs. The fork's `normalize` keeps only one pending REFHI per symbol name. Slots, names and masked code are identical on both sides. | Checker limitation. |
| 4 | code boundary/padding differs | **Alignment word.** The split target includes a 4-byte zero alignment word after the function, and retail has the same zero word. The functions are `ts4_netdb_value_at_most_eight`, `ts4_script_has_time_to_enter_lobby_before_season_end`, `ts4_script_set_player_body_visibility` and `ts4_script_pro_challenge_query_pro_player_list`. | Layout difference: the fork forbids padding. |
| 1 | retail pdata packed length differs | **SEH funclet.** `ts4_set_thread_name_88883DE0` is claimed at 148 bytes: its 108-byte retail `.pdata` range plus a 40-byte SEH funclet. `seh_labels` turns the funclet into a label. | Convention difference. |
| 1 | pdata targets nonfunction | **Undefined pdata targets.** The rebuilt `me_ts4_owner_dtor_886B14E0.obj` has `.pdata` entries for four `??_G…` scalar-deleting destructors that the object does not define. | Checker limitation: the fork requires every pdata target to be a local function. |

### LTCG route: 1,458 functions

| Count | Reason |
|---|---|
| 802 | REFLO PAIR convention |
| 608 | effective relocation target or addend differs |
| 46 | pdata relocation raw begin/addend |
| 2 | REFHI lacks REFLO (same cause as the plain-route rows) |

The cause is construction, not code. For LTCG units, `tools/ltcg_route.py`
does not let the compiler produce the rebuilt object. It copies the split
target object and patches in the bytes that `fn_check_ltcg.py` verified from
the `/LTCG`-linked image. The checker confirmed that the rebuilt `.text` is
byte-identical to the target in all 1,218 LTCG units. The relocation fields
therefore hold linked values, not compiler addends, and the fork's rebuilt-side
normalization correctly refuses them.

The 195 LTCG functions that "pass" have no relocations. That is still a
comparison of the target with itself.

**Verdict: checker limitation by construction.** An object-level checker cannot
independently confirm LTCG functions. That needs the linked output that
`fn_check_ltcg.py` already compares against retail, which is not kept in the
work directory.

### Whole-object inventory: 137 units

137 units (120 `.cpp`, 17 `.c`) fail the fork's whole-object condition on the
rebuilt side only. Every target inventory matches its claim.

**Extra external functions: 880 in rebuilt objects.**

| Kind | Count | `IMAGE_COMDAT_SELECT_ANY` | `NODUPLICATES` |
|---|---|---|---|
| C++ mangled (inline constructors and destructors, `operator new` and similar) | 845 | 840 | 5 |
| C names | 35 | 8 | 27 |

The C-name extras are helpers that a source defines but does not claim. Some
examples:

- the `lib4_trio*` writers;
- `w2a_e.c`, which defines `ts4_set_owner_ptrs_886C5160`, a function that
  `nm1_set_owner_ptrs.c` claims;
- `tw2_8816E830.c`, which defines four functions that `cx21_core_c.c` claims.

**Missing claims: 26.** These are the 26 "definition count 0" functions above.

### Duplicate definitions across the rebuilt tree

34 names are defined externally in more than one rebuilt object.

- **26 are link-legal.** Every copy is an `IMAGE_COMDAT_SELECT_ANY` inline
  helper.
- **8 would conflict in a full link.** They are `NODUPLICATES`, or mixed, in
  two objects:

| Symbol | Defined in |
|---|---|
| `ts4_handle_release_881506A0` | `cx21_core_c.obj`, `tw2_8816E830.obj` |
| `ts4_list_clear_881530A8` | `cx21_core_c.obj`, `tw2_8816E830.obj` |
| `ts4_list_destroy_88157B78` | `cx21_core_c.obj`, `tw2_8816E830.obj` |
| `ts4_wsa_error_code_88157928` | `cx21_core_c.obj`, `tw2_8816E830.obj` |
| `ts4_msg_pool_service_get_8864DFF0` | `fam3_msg_dtor.obj`, `w10a_c.obj` |
| `ts4_set_owner_ptrs_886C5160` | `nm1_set_owner_ptrs.obj`, `w2a_e.obj` |
| `ts4_string_fill_range_88178080` | `q5f1h_cont_textvec_fill_insert.obj` (ANY), `q5s_cont_r10_string_fill.obj` |
| `ts4_xml_do_ignore_section_888A4460` | `os2_xmlparse_ignore_section_proc_888A4598.obj`, `r3_xmlparse.obj` |

These conflicts do not affect any match. They matter for an eventual relink,
where each helper copy should become `static`, `__inline`, or a declaration
only.

## Summary

The independent checker and objdiff agree on 33,857 of 35,549 functions. None
of the 1,692 disagreements is a code mismatch.

| Disagreement | Functions | Kind |
|---|---|---|
| LTCG route | 1,458 | Not independently checkable at object level, by construction |
| Jump tables, literal pools, local labels, interleaved REFHI, missing target relocations, SEH and pdata conventions | 198 | Checker limitations |
| Static or renamed definitions | 26 | Linkage and naming differences; the code is exact |
| Registry gaps | 6 | Rebuilt-side names missing from `symbols.txt` |
| Alignment padding | 4 | Layout difference |

One real finding needs action, and it is about linking, not matching: eight
`NODUPLICATES` duplicate definitions across the rebuilt objects.

## Follow-up on the eight duplicate definitions

The table above describes the historical build. The 5,127-unit Swing build
has zero conflicting duplicate external function definitions. It removes
unrelated copies from `tw2_8816E830.c` and `w2a_e.c`, gives the XML and
string-fill helpers internal linkage, and builds the pooled allocator with
the singleton getter in `fam3_msg_dtor.cpp`. The latter keeps a single
service pointer while preserving the getter's register usage.

Reproduce after following `docs/matching-build.md` with `--jobs 5` and
creating the flat image as described above. Adjust the work directory to
the matching build and use a fresh receipt path.

```sh
python3 tools/verify_exact_objects.py --work-dir work/matching \
  --pe work/exact-crosscheck/Swing_DLL.flat.pe --out work/dup-check.json \
  --only src/xbox360/fam3_msg_dtor.cpp --only src/xbox360/tw2_8816E830.c \
  --only src/xbox360/w2a_e.c \
  --only src/xbox360/os2_xmlparse_ignore_section_proc_888A4598.c \
  --only src/xbox360/q5f1h_cont_textvec_fill_insert.c
```

The duplicate scan covers every rebuilt object even with `--only`. All
50 selected functions passed the function check. The command still exits
nonzero because the whole-object inventory includes extra definitions in
`w2a_e.c` and `fam3_msg_dtor.cpp`. This result does not establish a full
module relink.
