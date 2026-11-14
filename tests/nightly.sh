#!/bin/bash
# nightly.sh - the full checks, overnight: make check-full on modernization, then on appletv
# make check-full, the Simulator scripts (appletv/build.sh test) and the Siri Remote UI tests
# (appletv/build.sh uitest). Every step runs, whatever the one before did.
#
# Each branch is checked from its own worktree in $NIGHTLY_DIR (default
# ~/work/git/faery-tale-nightly/<branch>), moved to origin's tip each night, so only what has been
# pushed is checked and the sessions' checkouts, and their uncommitted work, are left alone. The
# builds there are kept from night to night (build/ and appletv/build/ are ignored by git), and
# appletv/deps (not in git) is copied once from the Apple TV checkout.
#
# The logs are in ~/Library/Logs/faery-tale-nightly/<date>/: nightly.log, one log a step, and
# summary.txt. At the end one silent message goes to the iPhone (~/.claude/scripts/announce,
# as in quiet hours: nothing on the speaker). Logs older than 14 days are removed.
#
# Run at 23:00 by ~/Library/LaunchAgents/net.pjandersen.faerytale.nightly.plist (see
# tests/nightly.plist); by hand: tests/nightly.sh. NIGHTLY_ONLY=modernization or appletv checks
# one branch; NIGHTLY_LIMIT is each step's limit in minutes (default 240); NIGHTLY_SMOKE=1 tries
# the run out in minutes: tests/check.sh --quick in place of check-full, and on appletv only its
# build in place of the Simulator and UI tests.

set -u
export PATH=/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin
cd "$(dirname "$0")/.." || exit 2
repo=$(pwd)
base=${NIGHTLY_DIR:-$HOME/work/git/faery-tale-nightly}
appletv_checkout=${NIGHTLY_APPLETV_CHECKOUT:-$HOME/work/git/faery-tale-amiga-appletv}
limit=$((${NIGHTLY_LIMIT:-240} * 60))
day=$(date +%Y-%m-%d)
logs=$HOME/Library/Logs/faery-tale-nightly/$day
mkdir -p "$logs" "$base"
exec >> "$logs/nightly.log" 2>&1
echo "== nightly run from $(date)"

# one run at a time
if ! mkdir "$base/.running" 2> /dev/null; then
    echo "another run holds $base/.running; not starting"
    exit 1
fi
trap 'rm -rf "$base/.running"' EXIT

summary=$logs/summary.txt
: > "$summary"
results=()
failures=0
start_all=$(date +%s)

# the branch's worktree at origin's tip, with anything left from last night taken out
worktree() {
    local branch=$1 dir=$base/$1
    if [ ! -d "$dir" ]; then
        git -C "$repo" worktree add -q --detach "$dir" "origin/$branch" || return 1
    fi
    git -C "$dir" checkout -q --detach "origin/$branch" &&
        git -C "$dir" reset -q --hard &&
        git -C "$dir" clean -q -fd
}

# step NAME DIR COMMAND...: the command in DIR, its output in NAME.log, killed past the limit
step() {
    local name=$1 dir=$2
    shift 2
    local log=$logs/$name.log t=$(date +%s) code
    echo "-- $name: $*"
    set -m
    (cd "$dir" && exec "$@") > "$log" 2>&1 < /dev/null &
    local pid=$!
    set +m
    (
        sleep "$limit"
        kill -TERM -"$pid" 2> /dev/null && echo "nightly: $name stopped after $((limit / 60)) minutes" >> "$log"
    ) &
    local watch=$!
    wait "$pid"
    code=$?
    kill "$watch" 2> /dev/null
    wait "$watch" 2> /dev/null
    local mins=$((($(date +%s) - t + 30) / 60))
    if [ $code -eq 0 ]; then
        results+=("$name passed ($mins min)")
    else
        results+=("$name FAILED, exit $code ($mins min)")
        failures=$((failures + 1))
        {
            echo "== $name failed (exit $code); the end of $log:"
            tail -25 "$log"
            echo
        } >> "$summary"
    fi
    echo "-- $name: exit $code, $mins min"
}

git -C "$repo" fetch -q origin || echo "fetch failed; checking what was last fetched"

full=(make check-full)
[ "${NIGHTLY_SMOKE:-0}" = 1 ] && full=(tests/check.sh --quick)

if [ "${NIGHTLY_ONLY:-modernization}" = modernization ]; then
    if worktree modernization; then
        echo "modernization at $(git -C "$base/modernization" log --oneline -1)" >> "$summary"
        step modernization-check-full "$base/modernization" "${full[@]}"
    else
        results+=("modernization worktree FAILED")
        failures=$((failures + 1))
    fi
fi

if [ "${NIGHTLY_ONLY:-appletv}" = appletv ]; then
    if worktree appletv; then
        dir=$base/appletv
        echo "appletv at $(git -C "$dir" log --oneline -1)" >> "$summary"
        # SDL and friends' sources, and SDL's slow build, from the Apple TV checkout, once
        [ -d "$dir/appletv/deps" ] || cp -R "$appletv_checkout/appletv/deps" "$dir/appletv/deps"
        if [ ! -d "$dir/appletv/build/sdl" ] && [ -d "$appletv_checkout/appletv/build/sdl" ]; then
            mkdir -p "$dir/appletv/build"
            cp -R "$appletv_checkout/appletv/build/sdl" "$dir/appletv/build/sdl"
        fi
        step appletv-check-full "$dir" "${full[@]}"
        if [ "${NIGHTLY_SMOKE:-0}" = 1 ]; then
            step appletv-build "$dir" appletv/build.sh build
        else
            step appletv-simulator "$dir" appletv/build.sh test
            step appletv-uitest "$dir" appletv/build.sh uitest
        fi
    else
        results+=("appletv worktree FAILED")
        failures=$((failures + 1))
    fi
fi

total=$((($(date +%s) - start_all + 30) / 60))
{
    echo
    printf '%s\n' "${results[@]}"
    echo "in $((total / 60)) h $((total % 60)) min"
} | tee -a "$summary"

what="Faery Tale nightly"
[ "${NIGHTLY_SMOKE:-0}" = 1 ] && what="Faery Tale nightly, a short trial run"
if [ $failures -eq 0 ]; then
    message="$what: all ${#results[@]} checks passed, in $((total / 60)) hours $((total % 60)) minutes."
else
    failed=$(printf '%s\n' "${results[@]}" | grep FAILED | sed 's/ FAILED.*//' | tr '\n' ',' | sed 's/,$//; s/,/, /g')
    message="$what: $failures of ${#results[@]} failed: $failed. The summary is in the nightly logs."
fi
# as in quiet hours: the phone, silently, and nothing spoken
ANNOUNCE_HOUR=3 "$HOME/.claude/scripts/announce" "$message" || echo "the message to the phone failed"

find "$HOME/Library/Logs/faery-tale-nightly" -mindepth 1 -maxdepth 1 -type d -mtime +14 -exec rm -rf {} +
exit $((failures > 0))
