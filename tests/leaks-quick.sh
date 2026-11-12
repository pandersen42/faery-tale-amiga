#!/bin/bash
# make leaks-quick (and the end of make test): the heap mustn't grow over a round of play.
#
# Plays tests/leaks-quick.txt headless and without waiting (FTA_FAST), in a fresh folder
# (assets/ and game/ linked in, so the script's saved game doesn't touch yours). The script plays
# one round to fill the caches, marks the heap (testdrive.c's "heap mark"), plays the round again
# and checks the heap hasn't grown by more than its limit ("heap check"): the game exits with 5 if
# it has. A round saves, dies to the witch and is revived, loads, crosses regions 2 to 5 again and
# again, and switches to the painted art and back. About a minute and a half.
#
#   LEAKS_BIN=./fta    the game to run
#
# On a failure the run's folder is kept and named, with the log.

set -u
cd "$(dirname "$0")/.." || exit 2
repo=$(pwd)
bin=${LEAKS_BIN:-./fta}
[ -x "$bin" ] || { echo "leaks-quick: no game at $bin (make first)" >&2; exit 2; }
bin=$(cd "$(dirname "$bin")" && pwd)/$(basename "$bin")
script=$repo/tests/leaks-quick.txt
last=$(grep -v '^[[:space:]]*#' "$script" | awk 'NF { f = $1 } END { print f + 0 }')

run=$(mktemp -d "${TMPDIR:-/tmp}/fta-leaks-quick.XXXXXX")
mkdir -p "$run/logs"
ln -s "$repo/assets" "$run/assets"
ln -s "$repo/game" "$run/game"
start=$(date +%s)
(cd "$run" && env FTA_SCRIPT="$script" FTA_FAST=1 FTA_MAX_FRAMES=$((last + 600)) \
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$bin" > stdout.txt 2> stderr.txt < /dev/null)
code=$?
secs=$(($(date +%s) - start))
grown=$(grep -m1 -oE 'heap: grew -?[0-9]+ KB since the mark \(limit [0-9]+ KB\)' "$run/logs/FTA-gamerun.log")

if [ $code -eq 0 ] && [ -n "$grown" ]; then
    echo "leaks-quick: ok, heap ${grown#heap: } (${secs} s)"
    rm -r "$run"
    exit 0
fi
case $code in
    0) why="no heap check in the log" ;;
    5) why="heap ${grown#heap: }" ;;
    3) why="the watchdog stopped it" ;;
    *) why="exit code $code" ;;
esac
echo "leaks-quick: FAIL, $why; the run is kept in $run (logs/FTA-gamerun.log)"
exit 1
