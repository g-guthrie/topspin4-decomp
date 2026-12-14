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
