#!/bin/bash
# make leaks: run the game under MallocStackLogging and check that it gives memory back.
#
#   1. Growth. Run the game in a window (the dummy video driver has no cursors, so it would
#      hide a cursor leak) with FTA_LEAK_TEST set, which reloads sprite sheets every 25 frames.
#      Take `heap -s` twice in steady play. Pass: the heap grows by no more than LIMIT_KB, and
#      the count of live NSCursor objects doesn't grow at all.
#      With LEAKS_SCRIPT, the game plays that test script instead (testdrive.c), with no sheet
#      reloading: `make leaks-regions` gives tests/leaks-regions.txt, which crosses region
#      borders every 12 frames, so the growth is over hundreds of region loads.
#   2. Leaks. Run `leaks` on the live game. Pass: no leaked block whose stack passes through the
#      game's own code, and every root leak is of a type listed in tests/leaks-baseline.txt
#      (macOS's own, which come and go with system updates).
#
# The game window opens for about two and a half minutes; leave it alone while it runs.
# Settings, all optional:
#   LEAKS_HEADLESS=1   no window (dummy video driver): quicker to watch, but no cursor check
#   LEAKS_FIRST=90     seconds before the first heap sample (caches must have filled by then)
#   LEAKS_SECOND=150   seconds before the second
#   LEAKS_LIMIT_KB=256 heap growth allowed between the samples
#   LEAKS_BIN=./fta    the game to run
#   LEAKS_SCRIPT=file  play this test script (FTA_SCRIPT) instead of reloading sheets
# Output, with the full heap and leaks reports, goes to logs/leaks/.

set -u
cd "$(dirname "$0")/.." || exit 2

first=${LEAKS_FIRST:-90}
second=${LEAKS_SECOND:-150}
limit_kb=${LEAKS_LIMIT_KB:-256}
bin=${LEAKS_BIN:-./fta}
name=$(basename "$bin")
out=logs/leaks
baseline=tests/leaks-baseline.txt
mkdir -p "$out" logs

video=${SDL_VIDEODRIVER:-}
if [ -n "${LEAKS_HEADLESS:-}" ]; then
    video=dummy
fi

# what the game does meanwhile: reload sprite sheets, or play a script (with no watchdog: it is
# stopped below)
if [ -n "${LEAKS_SCRIPT:-}" ]; then
    [ -f "$LEAKS_SCRIPT" ] || { echo "leaks: no script $LEAKS_SCRIPT" >&2; exit 2; }
    activity=(FTA_SCRIPT="$(cd "$(dirname "$LEAKS_SCRIPT")" && pwd)/$(basename "$LEAKS_SCRIPT")"
        FTA_MAX_FRAMES=0)
else
    activity=(FTA_LEAK_TEST=1)
fi

# the settings go to the game alone: MallocStackLogging would make every sleep and grep log too
env ${video:+SDL_VIDEODRIVER=$video} SDL_AUDIODRIVER=dummy MallocStackLogging=1 "${activity[@]}" \
    "$bin" > "$out/stdout.txt" 2> "$out/stderr.txt" < /dev/null &
pid=$!
stop() {
    kill -TERM "$pid" 2> /dev/null
    sleep 2
    kill -9 "$pid" 2> /dev/null
    wait "$pid" 2> /dev/null
}
trap stop EXIT
echo "leaks: running $bin (pid $pid) for ${second} s; heap samples at ${first} s and ${second} s"

# sample <seconds>: wait until then, take `heap -s`, set heap_bytes and cursors
sample() {
    while [ "$SECONDS" -lt "$1" ]; do
        if ! kill -0 "$pid" 2> /dev/null; then
            echo "leaks: FAIL, the game exited before ${1} s (see $out/stderr.txt)"
            exit 1
        fi
        sleep 1
    done
    heap -s "$pid" > "$out/heap-$1.txt" 2>&1
    heap_bytes=$(grep -m1 -oE 'All zones: [0-9]+ nodes \([0-9]+ bytes\)' "$out/heap-$1.txt" |
        sed -E 's/.*\(([0-9]+) bytes\)/\1/')
    cursors=$(awk '$4 == "NSCursor" { print $1; exit }' "$out/heap-$1.txt")
    cursors=${cursors:-0}
    if [ -z "$heap_bytes" ]; then
        echo "leaks: FAIL, couldn't read heap -s at ${1} s (see $out/heap-$1.txt)"
        exit 1
    fi
    echo "leaks: at ${1} s, heap $((heap_bytes / 1024)) KB, $cursors cursors"
}

fail=0

sample "$first"
bytes1=$heap_bytes cursors1=$cursors
sample "$second"
bytes2=$heap_bytes cursors2=$cursors

growth_kb=$(((bytes2 - bytes1) / 1024))
if [ "$growth_kb" -gt "$limit_kb" ]; then
    echo "leaks: FAIL, the heap grew ${growth_kb} KB in steady play (limit ${limit_kb} KB)"
    fail=1
else
    echo "leaks: ok, heap growth ${growth_kb} KB (limit ${limit_kb} KB)"
fi
if [ -z "${LEAKS_HEADLESS:-}" ]; then
    if [ "$cursors2" -gt "$cursors1" ]; then
        echo "leaks: FAIL, live cursors went from $cursors1 to $cursors2"
        fail=1
    else
        echo "leaks: ok, live cursors $cursors1 then $cursors2"
    fi
fi

leaks "$pid" > "$out/leaks.txt" 2>&1
summary=$(grep -m1 -E 'leaks for [0-9]+ total leaked bytes' "$out/leaks.txt")
if [ -z "$summary" ]; then
    echo "leaks: FAIL, couldn't read the leaks report (see $out/leaks.txt)"
    exit 1
fi
echo "leaks: ${summary#Process *: }"

# a stack frame in the game itself: "  7   fta   0x1020b4f2c read_shapes + 120  fmain2.c:1088"
own=$(grep -cE "^[[:space:]]*[0-9]+[[:space:]]+${name}[[:space:]]+0x" "$out/leaks.txt")
if [ "$own" -gt 0 ]; then
    echo "leaks: FAIL, $own stack frames of leaked blocks are in the game's own code"
    fail=1
fi

# root leak types, from "STACK OF 3 INSTANCES OF 'ROOT CYCLE: <NSXPCConnection>':"
known=$(grep -vE '^[[:space:]]*(#|$)' "$baseline")
while read -r type; do
    [ -z "$type" ] && continue
    if ! grep -qxF "$type" <<< "$known"; then
        echo "leaks: FAIL, a root leak of a type not in $baseline: $type"
        fail=1
    fi
done < <(grep -E "^STACK OF .*'ROOT [A-Z]+: <" "$out/leaks.txt" |
    sed -E "s/.*'ROOT [A-Z]+: <([^ >]+).*/\1/" | sort -u)

if [ "$fail" -ne 0 ]; then
    echo "leaks: FAILED; reports in $out/"
    exit 1
fi
echo "leaks: passed"
