# Loader analysis

The tracked Jeff patch also fixes the complete `Loader_DLL.xex` split. No
Loader executable or generated object is committed.

Jeff originally promoted a relative jump-table label at `0x830CF884` to a new
function even though the address is strictly inside the pdata-bounded function
`0x830CF868-0x830CF8F0`. The shared 64-byte table begins at `.rdata`
`0x830847F8`; byte index `0x23` resolves to the internal label. The patch now
rejects function references that fall inside an existing bounded function in
both CFA insertion paths.

The remaining non-code `.text` trailer must be supplied as a reviewed Loader
seed:

```text
text_metadata_83517E14 = .text:0x83517E14; // type:object size:0x2C scope:local data:byte
```

With that seed, a fresh split produces 17,215 Jeff functions, eight generated
units, 4,685,376 code bytes, and 815,617 data bytes. A reviewed run took 7.15
seconds; the quick rerun took 0.99 seconds. The emitted raw `.text` payload was
byte-identical between them. The remaining diagnostics are warnings for five
unhandled XEX header IDs and unknown `xam.xex` ordinal `0000`, not split
failures.

These counters describe successful binary analysis only. They do not add to
the decomp.dev matching percentage until reconstructed Loader source is
compiled and compared with objdiff.

## Matching target

Loader_DLL.xex is the second matching target. Its pipeline is
`tools/loader_matching.py`, kept separate from Swing's `tools/matching.py`:

```sh
T=$PWD/work/matching-tools
python3 tools/loader_matching.py --fresh-analysis --record \
  --jeff work/jeff/target/release/jeff --compiler-dir $T/compilers/X360/16.00.10224.00 \
  --wrapper $T/work_wibo --objdiff $T/objdiff-cli
```

- Config: `config/54540859/loader/` holds `symbols.seed.txt` (with the
  `.text` trailer seed above), `splits.txt`, `units.json` (source, flags,
  symbol sizes) and the summary `match.json` written by `--record`.
- Sources: `src/loader/`. Use the `ts4l_` name prefix and end names in the
  address.
- Measurement: objdiff over all Jeff split units. The baseline is 4,650,436
  code bytes in 17,215 functions; the first unit matches 3 functions.
- The work directory `work/loader/` has the same layout as `work/matching`,
  so the Swing helpers work unchanged:
  `TS4_MATCHING_DIR=work/loader python3 tools/fn_asm.py fn_830A02A8` and
  `TS4_MATCHING_DIR=work/loader python3 tools/fn_check.py src/loader/x.c name=0x...`.
- To add units: write the source, check it with `fn_check.py`, write a spec
  (`{"source", "flags", "functions": {name: "0x83..."}}`, the same shape as
  Swing specs), then run `python3 tools/loader_integrate.py <specs>` after a
  fresh analysis. It appends seed names, split blocks (with `.pdata` entries)
  and `units.json` entries, and refuses duplicates or overlapping ranges.
  Finish with the command above with `--record`, which refuses to record
  unless every listed symbol is a 100% match.

## Shared implementations

The `src/loader/shared_*` units bind Loader addresses and names before including
the corresponding Swing source. Both modules compile their own objects with
their own flags. After editing either side, check both builds.

The first 130 shared units added 164 functions and 37,868 matched code bytes.
The Loader total reached 9,868 functions and 606,032 of 4,650,084 measured
code bytes (13.03271081%). This measurement used the command above with
patched Jeff 0.3.5, Xbox 360 MSVC 16.00.10224.00 and objdiff-cli 3.7.1.
The 2,580,480-byte XEX has SHA-256
`8f9ed530c9cf32cf2ae33534ba1ca99e3abdcf2f5859bc8f68658e23187fd092`.

After the build, run `python3 tools/check_loader_shared.py` with the original
decompressed Loader DLL available locally. This checks the shared functions'
instruction bytes and effective relocation targets and addends. The strict
extent comparison accepted 79 functions directly. For the other 85, the split
contains a trailing alignment word. The Loader check verifies that the extra
word is zero in both the split and the retail image, ends at an eight-byte
boundary, and has no relocations. It excludes that word from the byte count.
This check covers function bodies. It does not validate a complete linked DLL.

### Partial sharing and verification

When only part of a Swing file belongs in a Loader unit, define
`TS4_LOADER_SHARED` in the Loader wrapper. Keep the Swing-only definitions
under `#ifndef TS4_LOADER_SHARED` and declare any callees provided by a
different Loader unit. Keep the JPEG coefficient controller and its row
initializer together so that the compiler can inline the initializer.

Avoid `__imp` in names for new .text functions. The Jeff 0.3.5 code tracker
filters names containing that substring. For example, the original proposed
name for 0x830DD268 suppressed all 24 relocation records in its split object.
Using `ts4l_register_monitor_callbacks_830DD268` restored them.

The same build command with `--jobs 5` compiled 733 units and measured 9,932
matched functions and 628,080 of 4,650,084 Loader code bytes (13.50685278%).
This pass added 64 functions and 22,048 bytes. The shared-body check covered
231 functions and 60,372 bytes, including three existing JPEG functions moved
into a shared unit. It verified 119 trailing alignment words separately.
The default is one compiler job.

## Generated Loader routines

The `scan11` batch adds 342 functions (29,320 bytes) in five units. It was
compiled with the matching command above using `--jobs 5`. The resulting
report measures 10,274 of 17,222 functions and 657,400 of 4,650,076 bytes.
These are low-level C translations. Their machine-word parameters still
need semantic type recovery.

To compare just these units against the original image, run

```sh
python3 tools/check_loader_shared.py \
  --only src/loader/scan11_000.c \
  --only src/loader/scan11_o1_000.c \
  --only src/loader/scan11_o1_001.c \
  --only src/loader/scan11_o1_002.c \
  --only src/loader/scan11_o1_003.c
```

The check verified all 342 function bodies and 148 trailing alignment words.
The MSVC output had no warnings for the new units after correcting two
vector scratch slots and excluding three functions that read uninitialized
locals. Thirteen candidates with inconsistent return signatures are also
excluded.
