#!/bin/bash
# make leaks-paths (and make check): no memory lost on the paths the region checks don't take.
#
# make leaks-quick measures heap growth over saving, dying and reviving, loading and switching
# art, so a leak that happens once or rarely stays under its limit. This plays the same script
# (tests/leaks-quick.txt) under `leaks --atExit`, which lists every block nothing points to when
# the game quits and the stack that allocated it, and judges the report as make leaks does
# (tests/leaks-report.sh): no leaked block allocated through the game's own code, and only root
# leak types listed in tests/leaks-baseline.txt. Headless and without waiting (FTA_FAST), in a
# fresh folder (assets/ and game/ linked in, so the script's save doesn't touch yours). About a
# minute and a quarter.
#
#   LEAKS_BIN=./fta    the game to run
#
# On a failure the run's folder is kept and named, with the report (leaks.txt) and the log.

set -u
cd "$(dirname "$0")/.." || exit 2
. tests/leaks-report.sh
repo=$(pwd)
bin=${LEAKS_BIN:-./fta}
[ -x "$bin" ] || { echo "leaks-paths: no game at $bin (make first)" >&2; exit 2; }
bin=$(cd "$(dirname "$bin")" && pwd)/$(basename "$bin")
script=$repo/tests/leaks-quick.txt
last=$(grep -v '^[[:space:]]*#' "$script" | awk 'NF { f = $1 } END { print f + 0 }')

run=$(mktemp -d "${TMPDIR:-/tmp}/fta-leaks-paths.XXXXXX")
mkdir -p "$run/logs"
ln -s "$repo/assets" "$run/assets"
ln -s "$repo/game" "$run/game"
start=$(date +%s)
(cd "$run" && env FTA_SCRIPT="$script" FTA_FAST=1 FTA_MAX_FRAMES=$((last + 600)) \
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy MallocStackLogging=1 \
    leaks --atExit -- "$bin" > leaks.txt 2> stderr.txt < /dev/null)
code=$?
secs=$(($(date +%s) - start))

# leaks exits 1 when it finds leaks, so its code says nothing about the game: the game's own
# end is in its log ("heap: grew", written only by the script's last steps)
fail=0
if ! grep -q 'heap: grew' "$run/logs/FTA-gamerun.log" 2> /dev/null; then
    echo "leaks-paths: FAIL, the game didn't reach the script's end (leaks exit code $code)"
    fail=1
fi
leaks_report "$run/leaks.txt" "$(basename "$bin")" | sed 's/^leaks:/leaks-paths:/'
[ "${PIPESTATUS[0]}" -ne 0 ] && fail=1

if [ "$fail" -eq 0 ]; then
    echo "leaks-paths: ok (${secs} s)"
    rm -r "$run"
    exit 0
fi
echo "leaks-paths: FAIL; the run is kept in $run (leaks.txt, logs/FTA-gamerun.log)"
exit 1
