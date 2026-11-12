#!/bin/bash
# make coverage: which lines of the game the tests run, and which they never do.
#
# Builds the game and the unit tests with Clang's coverage counters (make CONFIG=coverage, into
# build/coverage/), then runs, each writing its counts:
#   1. the unit tests (make test)
#   2. the quick leak round: saving, dying and reviving, loading, art switches (leaks-quick)
#   3. the E2E scripts with the 1987 art, and again with the painted art
# and merges them into one report: build/coverage/report.txt (lines, functions and branches run,
# per file), build/coverage/functions.txt (every function and how often it ran) and
# build/coverage/html/index.html (each file with the lines never run marked). Test failures are
# reported but don't stop the report: it measures what ran.
#
#   COVERAGE_ART=original   skip the painted E2E runs (the slow half)

set -u
cd "$(dirname "$0")/.." || exit 2
repo=$(pwd)
out=$repo/build/coverage
prof=$out/profiles
art=${COVERAGE_ART:-both}

cov=$(xcrun --find llvm-cov) || exit 2
profdata=$(xcrun --find llvm-profdata) || exit 2

make -s CONFIG=coverage all || exit 1
rm -rf "$prof" "$out/html"
mkdir -p "$prof"
# every run of every program writes its own file (%p: the process id; %m: the program)
export LLVM_PROFILE_FILE="$prof/%m-%p.profraw"

start=$(date +%s)
fail=()
step() { printf '\n== coverage: %s (%d s in)\n' "$*" $(($(date +%s) - start)); }

step "unit tests"
make -s CONFIG=coverage test || fail+=("unit tests")
step "the quick leak round"
LEAKS_BIN=build/coverage/fta tests/leaks-quick.sh || fail+=("leaks-quick")
step "end to end, 1987 art"
E2E_BIN=build/coverage/fta tests/e2e.sh || fail+=("e2e")
if [ "$art" != original ]; then
    step "end to end, painted art"
    E2E_BIN=build/coverage/fta E2E_ART=painted tests/e2e.sh || fail+=("e2e painted")
fi

step "report"
"$profdata" merge -sparse "$prof"/*.profraw -o "$out/all.profdata" || exit 1
# the game itself and each unit test (which holds the game's objects too)
objects=(build/coverage/fta)
for t in build/coverage/test/*; do
    [ -x "$t" ] && [ -f "$t" ] && objects+=(-object "$t")
done
# the game's own files only, not the tests or SDL
sources=(*.c *.m)
"$cov" report -instr-profile="$out/all.profdata" "${objects[@]}" "${sources[@]}" > "$out/report.txt"
"$cov" report -show-functions -instr-profile="$out/all.profdata" "${objects[@]}" "${sources[@]}" \
    > "$out/functions.txt"
"$cov" show -format=html -show-line-counts-or-regions -instr-profile="$out/all.profdata" \
    "${objects[@]}" "${sources[@]}" -output-dir="$out/html" > /dev/null

cat "$out/report.txt"
printf '\ncoverage: the report is in build/coverage/ (report.txt, functions.txt, html/index.html), %d s\n' \
    $(($(date +%s) - start))
if [ ${#fail[@]} -gt 0 ]; then
    echo "coverage: these failed, so their runs may have stopped early: ${fail[*]}"
fi
exit 0
