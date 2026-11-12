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
# Settings, all optional:
#   E2E_BIN=./fta        the game to run, for example build/asan/fta
#   E2E_ART=painted      run with the painted art instead (slower; the same golden state must
#                        come out, since the art mustn't change the play)
#   E2E_MAX_FRAMES=n     the watchdog (default: 600 frames past the script's last step)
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
        names+=("$n")
    done
fi

failed=0
for name in "${names[@]}"; do
    script=tests/e2e/$name.txt
    golden=tests/e2e/golden/$name
    [ -f "$script" ] || { echo "e2e: no script $script" >&2; failed=1; continue; }

    run=$(mktemp -d "${TMPDIR:-/tmp}/fta-e2e-$name.XXXXXX")
    mkdir -p "$run/logs"
    ln -s "$repo/assets" "$run/assets"
    ln -s "$repo/game" "$run/game"
    { echo "0 art $art"; cat "$script"; } > "$run/script.txt"
    last=$(grep -v '^[[:space:]]*#' "$script" | awk 'NF { f = $1 } END { print f + 0 }')
    max=${E2E_MAX_FRAMES:-$((last + 600))}

    start=$(date +%s)
    (cd "$run" && env FTA_SCRIPT=script.txt FTA_FAST=1 FTA_MAX_FRAMES="$max" \
        SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$bin" > stdout.txt 2> stderr.txt < /dev/null)
    code=$?
    secs=$(($(date +%s) - start))

    problem=""
    if [ $code -ne 0 ]; then
        problem="exit code $code"
    elif [ $record -eq 1 ]; then
        mkdir -p "$golden"
        for d in "$run"/*.txt; do
            case "$(basename "$d")" in script.txt | stdout.txt | stderr.txt) continue ;; esac
            cp "$d" "$golden/"
        done
    else
        [ -d "$golden" ] || problem="no golden state in $golden (run with --record)"
        for g in "$golden"/*.txt; do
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
done
exit $failed
