# Launcher matching

The Xbox 360 launcher is `default.xex`. Its matching inventory, sources and
build output are separate from Loader and Swing. The expected SHA-256 is
`config/target.json`'s `executable_sha256` field. The 638,976-byte input has SHA-256
`2d72e84feab9a84ac0e1239785a9af1ed7b6e693cf39041f206a92ac9454ce28`.

For version 54540859, put the local XEX in `orig/54540859/default.xex`.
Use the patched Jeff 0.3.5, Xbox 360 MSVC 16.00.10224.00 and objdiff-cli
3.7.1 described in [the matching guide](matching-build.md). From the repo
root, with tool paths adjusted for your installation, run

```sh
T=$PWD/work/matching-tools
python3 tools/loader_matching.py --module default --fresh-analysis --record \
  --jeff work/jeff-current/target/release/jeff \
  --compiler-dir "$T/compilers/X360/16.00.10224.00" \
  --wrapper "$T/wibo" --objdiff "$T/objdiff-cli" --jobs 4
```

Use `TS4_MATCHING_DIR=$PWD/work/default` for focused checks. Pass
`--module default` to `tools/loader_integrate.py` when adding verified specs
whose sources live in `src/default/`. Run the fresh build again to update
`config/54540859/default/match.json`. Omitting the module argument on either
tool selects Loader.

Jeff identified 517 functions in the initial split. The historical Ghidra
count of 503 uses a different function discovery method. Use the module
report for the measured denominator. Splitting out functions can change
the number of bytes Jeff attributes to alignment.

The first 31 launcher bindings cover 3,964 bytes. They use shared C
implementations with launcher-specific relocation names. Each function
must pass the launcher's own build and comparison. A matching result for
one of the DLLs cannot establish a launcher match.

## Bootstrap routines

The second pass recovered 95 more launcher functions (7,076 bytes) using
`tools/asm2c/run.py` with the launcher split, the base and /O1 settings, and
a final compilation of each group. Together with the shared bindings, the
result is 126 functions and 11,040 of 104,596 measured code bytes. The
generated C models parameters as machine words. Instruction matching alone
does not establish high-level parameter types or a runnable launcher.

To check the function bodies against the [RC1 basefile](recomp-build.md),
put the flat launcher image at `orig/54540859/default.dll` or supply its
location with `--dll`. Its SHA-256 is
`efa8eff475d78da0a1202fd545ff16bb41301da6546e3355fba7e1bbda12e90f`.
The basefile stores sections at their virtual offsets. The Loader DLL uses
on-disk section offsets.

```sh
python3 tools/check_loader_shared.py --module default
```

The check verified all 126 functions, including effective relocation targets
and addends, and separately checked 62 trailing alignment words. Its scope
excludes a whole-image relink.

A further pass added seven routines, including a wait loop and cleanup
paths. At 133 functions the launcher report measures 11,892 code bytes.
The flat-image check covered all 133 bodies and 67 alignment words.
The one-time dispatcher at 0x82016970 uses the translator's explicit
PowerPC lightweight synchronization barrier because the target compiler
does not recognize `__lwsync` as an intrinsic.
