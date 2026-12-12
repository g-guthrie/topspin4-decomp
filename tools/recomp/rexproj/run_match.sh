#!/usr/bin/env bash
# RC3: run headless.sh with a watchdog and retries (boot -> menus -> match, docs/recomp-build.md s8).
#
#   TS4_ISO=... TS4_INPUT_SCRIPT=... TS4_WATCH=... tools/recomp/rexproj/run_match.sh OUTDIR SECS [TRIES]
#
# Two failure modes seen on this host are retried (OUTDIR.1, OUTDIR.2, ... hold the failed tries):
#   - the boot stalls on a blank S4StartScreen: file reads stop and the scene never changes
#     (runs m2, m4; nondeterministic, the same script passes on another try);
#   - the swap count stops for STALL_SECS (default 180) wall seconds: a GPU-side hang.
# A try is also abandoned when the scene is still S4StartScreen at swap BOOT_LIMIT (default 2600).
# headless.sh is copied first because bash reads a script lazily and the repo copy may be edited
# while a long run is in flight. All other variables are passed through to headless.sh.
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="$(realpath -m "$1")"; SECS="$2"; TRIES="${3:-3}"
export TS4_WORK="${TS4_WORK:-$(cd "$HERE/../../../work/recomp" && pwd)}"   # the copy below cannot find it
STALL_SECS="${STALL_SECS:-180}"; BOOT_LIMIT="${BOOT_LIMIT:-2600}"
for try in $(seq 1 "$TRIES"); do
  [ -d "$OUT" ] && [ "$(ls -A "$OUT" 2>/dev/null)" ] && mv "$OUT" "$OUT.$((try - 1))"
  mkdir -p "$OUT"
  cp "$HERE/headless.sh" "$OUT/headless.sh"
  [ -n "${REX_FILE_LOG_NAME:-}" ] && export REX_FILE_LOG="$OUT/$REX_FILE_LOG_NAME"
  [ -n "${TS4_SCRIPT_LOG_NAME:-}" ] && export TS4_SCRIPT_LOG="$OUT/$TS4_SCRIPT_LOG_NAME"
  bash "$OUT/headless.sh" "$OUT" "$SECS" "$@" > "$OUT/run.out" 2>&1 &
  hpid=$!
  mine() {  # only this run's ts4 (not other agents', not the timeout wrapper)
    for p in $(pgrep -x ts4); do tr '\0' ' ' < /proc/$p/cmdline 2>/dev/null | grep -q -- "--log_file=$OUT/ts4.log" && echo $p; done
  }
  sleep 5
  last=-1; since=$(date +%s); verdict=ok
  while kill -0 "$hpid" 2>/dev/null; do
    sleep 10
    mine > /dev/null || continue
    swap=$(tail -1 "$OUT/frames.csv" 2>/dev/null | cut -d, -f2); swap=${swap:-0}
    if [ "$swap" != "$last" ]; then last=$swap; since=$(date +%s); fi
    scene=$(tail -1 "$OUT/watch.csv" 2>/dev/null | grep -o 'S4StartScreen' || true)
    if [ "$(( $(date +%s) - since ))" -gt "$STALL_SECS" ]; then verdict="swap stalled at $swap"; fi
    if [ -n "$scene" ] && [ "$swap" -gt "$BOOT_LIMIT" ]; then verdict="S4StartScreen stall at $swap"; fi
    if [ "$verdict" != ok ]; then
      echo "try $try: $verdict" | tee -a "$OUT/run.out"
      [ -n "${STALL_BT:-}" ] && timeout 120 gdb -p "$(mine | head -1)" -batch -ex "thread apply all bt 20" > "$OUT/stall_bt.txt" 2>&1
      kill -9 $(mine) 2>/dev/null; wait "$hpid"; break
    fi
  done
  wait "$hpid" 2>/dev/null
  if [ "$verdict" = ok ]; then echo "try $try: finished"; exit 0; fi
  rm -f "$OUT"/frame_*.png "$OUT"/frame_*.ppm   # keep logs of a failed try, not its frames
done
echo "all $TRIES tries failed"; exit 1
