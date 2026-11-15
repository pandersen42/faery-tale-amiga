#!/bin/bash
# make e2e: play the game from the scripts in tests/e2e/ and compare its state with the recorded
# state in tests/e2e/golden/.
#
#   tests/e2e.sh                  every script
#   tests/e2e.sh walk menus       those scripts
#   tests/e2e.sh --record walk    run them and keep their dumps as the new golden state
#
# Each script runs in a fresh folder (assets/ and game/ linked in, an empty logs/), headless and
# without waiting (FTA_FAST), with the 1987 art: the driver's "art original" step is put first.
# A run passes if the game exits with 0 and every dump matches its golden copy exactly; the
# dumps are the saved state as text (dump_state, fmain2.c), so they don't change with the art.
# On a failure the run's folder is kept and named, with the log and the differences.
#
# A "picture FILE.png" step also writes FILE.png.sum, a checksum of the picture's colours and
# pixels. With the 1987 art each one must match its golden copy too; the golden PNG is kept
# beside it to look at, and the run's own is in its folder. With the painted art the pictures
# aren't compared: painted figures are drawn over the 1987 bitmaps, not into them. A "ground
# FILE.txt" step instead pins the painted map itself (script ground): its checksum is a .txt, so
# it is recorded and compared as a dump is, with either art.
#
# A script can go on in a second run of the game in the same folder: tests/e2e/<name>.2.txt (then
# .3.txt...), started once the one before has quit, so it finds the files that one left, such as
# a saved game. A comment line "# same A B except V..." in the first part checks that dumps A and
# B, which may come from different parts, agree line by line, apart from the lines for the
# variables named (the few that move on in the frame between a save or load and the dump).
#
# A comment line "# args A..." gives the game those arguments, in every part (for example
# "# args -ending"). A run that ends by itself, before any quit step, passes if it exits with 0.
#
# Settings, all optional:
#   E2E_BIN=./fta        the game to run, for example build/asan/fta
#   E2E_ART=painted      run with the painted art instead (slower; the same golden state must
#                        come out, since the art mustn't change the play)
#   E2E_MAX_FRAMES=n     the watchdog (default: 600 frames past the script's last step)
#   E2E_JOBS=n           how many scripts run at once (default: half the cores; 1, one at a time).
#                        Each runs in its own folder; the seconds shown are its own, which grow
#                        when the machine is busy
#   E2E_SHOTS=dir        also take a screenshot of the window at every picture step and keep them
#                        in dir/<script>/ (part-frame.png). Nothing compares them: they pin what
#                        the window shows across a change to the drawing that mustn't change it,
#                        such as splitting a function. Run with the painted art before and after,
#                        into two folders, and "diff -r" them: the painted pictures aren't golden,
#                        since the paintings change from day to day.
#
# The scripts' steps are described in testdrive.c.

set -u
cd "$(dirname "$0")/.." || exit 2
repo=$(pwd)

record=0
if [ "${1:-}" = "--record" ]; then
    record=1
    shift
fi
bin=${E2E_BIN:-./fta}
art=${E2E_ART:-original}
case "$art" in original | painted) ;; *) echo "E2E_ART is original or painted" >&2; exit 2 ;; esac
[ -x "$bin" ] || { echo "e2e: no game at $bin (make first)" >&2; exit 2; }
bin=$(cd "$(dirname "$bin")" && pwd)/$(basename "$bin")

if [ $# -gt 0 ]; then
    names=("$@")
else
    names=()
    for s in tests/e2e/*.txt; do
        n=$(basename "$s" .txt)
        case "$n" in *.[0-9]) continue ;; esac # a later part of another script
        names+=("$n")
    done
fi

# one script, in its own folder: its result line, and 1 if it failed
run_one() {
    local name=$1 failed=0
    script=tests/e2e/$name.txt
    golden=tests/e2e/golden/$name
    [ -f "$script" ] || { echo "e2e: no script $script" >&2; return 1; }

    run=$(mktemp -d "${TMPDIR:-/tmp}/fta-e2e-$name.XXXXXX")
    mkdir -p "$run/logs"
    ln -s "$repo/assets" "$run/assets"
    ln -s "$repo/game" "$run/game"
    start=$(date +%s)
    code=0
    part=1
    part_script=$script
    read -r -a game_args < <(grep -E '^#[[:space:]]+args[[:space:]]' "$script" | head -1 |
        sed -E 's/^#[[:space:]]+args[[:space:]]+//')
    while [ -f "$part_script" ]; do
        suffix=""; [ $part -gt 1 ] && suffix=".$part"
        if [ -n "${E2E_SHOTS:-}" ]; then
            { echo "0 art $art"; awk '{ print } $2 == "picture" { print $1 " shot" }' "$part_script"; } > "$run/script$suffix.txt"
        else
            { echo "0 art $art"; cat "$part_script"; } > "$run/script$suffix.txt"
        fi
        last=$(grep -v '^[[:space:]]*#' "$part_script" | awk 'NF { f = $1 } END { print f + 0 }')
        max=${E2E_MAX_FRAMES:-$((last + 600))}
        (cd "$run" && env FTA_SCRIPT="script$suffix.txt" FTA_FAST=1 FTA_MAX_FRAMES="$max" \
            SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$bin" ${game_args[@]+"${game_args[@]}"} \
            > "stdout$suffix.txt" 2> "stderr$suffix.txt" < /dev/null)
        code=$?
        if [ -n "${E2E_SHOTS:-}" ]; then
            mkdir -p "$E2E_SHOTS/$name"
            for f in "$run"/logs/fta-screenshot-f*.png; do
                [ -f "$f" ] || continue
                b=$(basename "$f" .png)
                mv "$f" "$E2E_SHOTS/$name/$part-${b#fta-screenshot-f}.png"
            done
        fi
        [ $code -ne 0 ] && break
        part=$((part + 1))
        part_script=tests/e2e/$name.$part.txt
    done
    secs=$(($(date +%s) - start))

    problem=""
    if [ $code -ne 0 ]; then
        problem="exit code $code in part $part"
    elif [ $record -eq 1 ]; then
        mkdir -p "$golden"
        for d in "$run"/*.txt "$run"/*.png "$run"/*.png.sum; do
            [ -f "$d" ] || continue
            case "$(basename "$d")" in script*.txt | stdout*.txt | stderr*.txt) continue ;; esac
            # pictures are golden only from the 1987 art
            case "$d" in *.png | *.png.sum) [ "$art" = original ] || continue ;; esac
            cp "$d" "$golden/"
        done
    else
        [ -d "$golden" ] || problem="no golden state in $golden (run with --record)"
        sums=""
        [ "$art" = original ] && sums=$(ls "$golden"/*.png.sum 2> /dev/null)
        for g in "$golden"/*.txt $sums; do
            [ -f "$g" ] || continue
            d=$run/$(basename "$g")
            if [ ! -f "$d" ]; then
                problem="$problem${problem:+; }$(basename "$g") not written"
            elif ! cmp -s "$g" "$d"; then
                problem="$problem${problem:+; }$(basename "$g") differs"
                diff "$g" "$d" > "$d.diff"
            fi
        done
    fi

    # the "# same A B except V..." checks
    if [ $code -eq 0 ]; then
        while read -r _ a b _ except; do
            if [ ! -f "$run/$a" ] || [ ! -f "$run/$b" ]; then
                problem="$problem${problem:+; }same $a $b: not both written"
                continue
            fi
            pattern='^$'
            for v in $except; do pattern="$pattern|^$v "; done
            if ! diff <(grep -Ev "$pattern" "$run/$a") <(grep -Ev "$pattern" "$run/$b") \
                > "$run/$a-$b.diff"; then
                problem="$problem${problem:+; }$a and $b differ"
            fi
        done < <(grep -E '^#[[:space:]]+same[[:space:]]+[^[:space:]]+\.txt[[:space:]]+[^[:space:]]+\.txt' "$script" | sed 's/^#[[:space:]]*//')
    fi

    if [ -n "$problem" ]; then
        echo "FAIL e2e $name ($art art, ${secs}s): $problem; see $run"
        failed=1
    else
        if [ $record -eq 1 ]; then
            echo "e2e $name: recorded $(ls "$golden" | wc -l | tr -d ' ') dumps (${secs}s)"
        else
            echo "e2e $name: matches its golden state ($art art, ${secs}s)"
        fi
        case "$run" in "${TMPDIR:-/tmp}"/fta-e2e-*) rm -rf "$run" ;; esac
    fi
    return $failed
}

# the scripts run side by side, E2E_JOBS at a time (half the cores unless given; 1 runs them one
# after another), and their results are shown in order as they come in
jobs_max=${E2E_JOBS:-$(($(sysctl -n hw.ncpu 2> /dev/null || echo 2) / 2))}
[ "$jobs_max" -ge 1 ] 2> /dev/null || jobs_max=1
results=$(mktemp -d "${TMPDIR:-/tmp}/fta-e2e-results.XXXXXX")
trap 'kill $(jobs -p) 2> /dev/null; rm -rf "$results"' EXIT
n=${#names[@]}
started=0
shown=0
failed=0
while [ $shown -lt $n ]; do
    while [ $shown -lt $n ] && [ -f "$results/$shown.code" ]; do
        cat "$results/$shown.out"
        [ "$(cat "$results/$shown.code")" = 0 ] || failed=1
        shown=$((shown + 1))
    done
    while [ $started -lt $n ] && [ "$(jobs -rp | wc -l)" -lt "$jobs_max" ]; do
        (
            run_one "${names[$started]}" > "$results/$started.out" 2>&1
            echo $? > "$results/$started.part"
            mv "$results/$started.part" "$results/$started.code"
        ) &
        started=$((started + 1))
    done
    [ $shown -lt $n ] && sleep 0.2
done
wait
exit $failed
