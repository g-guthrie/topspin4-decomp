#!/usr/bin/env bash
# Rebuild only the host executable (ts4: host app + default.xex code) into a separate project
# directory, reusing the Loader/Swing module libraries of an existing full build (build.sh).
# Use it to try host-side changes (input, logging) without touching the reference build.
#
#   tools/recomp/rexproj/build_host.sh [OUT_PROJ] [JOBS]      (default OUT_PROJ = WORK/rc3k/rex)
#
# Reads (never writes) WORK/rc2/rex: generated/default (copied), the module .so files and the
# game/ hard links (symlinked). The codegen step and the module targets are left out of the copy,
# so nothing here can regenerate or relink the reference build. About 10 MB of disk.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO="$(cd "$HERE/../../.." && pwd)"
WORK="${TS4_WORK:-$REPO/work/recomp}"
SRC="${TS4_SRC_PROJ:-$WORK/rc2/rex}"
OUT="${1:-$WORK/rc3k/rex}"
JOBS="${2:-2}"
mkdir -p "$OUT/src" "$OUT/generated"
cp "$HERE/CMakeLists.txt" "$HERE/ts4_manifest.toml" "$OUT/"
cp "$HERE"/src/*.h "$HERE/src/main.cpp" "$OUT/src/"
rm -rf "$OUT/generated/default"
cp -r "$SRC/generated/default" "$OUT/generated/default"
rm -f "$OUT/generated/default/dll_targets.cmake"
# rexglue.cmake without the codegen command (its outputs would be the source tree) and without
# the dependency on it.
python3 - "$SRC/generated/rexglue.cmake" "$OUT/generated/rexglue.cmake" <<'EOF'
import re, sys
s = open(sys.argv[1]).read()
s = re.sub(r'add_custom_command\(\s*OUTPUT "\$\{CMAKE_CURRENT_SOURCE_DIR\}/generated/default/codegen\.build\.stamp".*?\n\)\n', '', s, flags=re.S)
s = re.sub(r'add_custom_target\(ts4_codegen.*?\)\n', 'add_custom_target(ts4_codegen)\n', s, flags=re.S)
assert 'rexglue codegen' not in s and '$<TARGET_FILE:rex::rexglue>' not in s
open(sys.argv[2], 'w').write(s)
EOF
ln -sfn "$SRC/game" "$OUT/game"
cd "$OUT"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS=-march=x86-64-v2 \
  -DCMAKE_CXX_FLAGS_RELEASE="-O1 -DNDEBUG" -DCMAKE_PREFIX_PATH="$WORK/rexsdk" \
  -DREXGLUE_RECOMP_DEBUG_INFO=none > cmake.log
nice -n 5 ninja -C build -j"$JOBS" ts4
ln -sf "$SRC/build/libts4_Loader_DLL.so" build/ts4_Loader_DLL
ln -sf "$SRC/build/libts4_Swing_DLL.so" build/ts4_Swing_DLL
ln -sf "$WORK/rexsdk/lib/librexgpu-xenos.so" build/librexgpu-xenos.so
echo "built $OUT/build/ts4"
