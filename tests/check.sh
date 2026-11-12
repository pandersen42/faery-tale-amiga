#!/bin/bash
# make check: everything to run before a commit, in order, stopping at the first failure.
#
#   1. the debug build (./fta, warnings are errors)
#   2. the unit tests (make test)
#   3. the static analyser, against tests/analyze-baseline.txt (make analyze)
#   4. the end-to-end scripts (make e2e)
#   5. the sanitised build, its unit tests and the end-to-end scripts under it
#   6. the release build
#
# About two and a half minutes, most of it the two e2e passes. tests/check.sh --quick stops
# after step 3.
# The leak check (make leaks) opens a window and takes two and a half minutes more, so it is
# left out: run it by hand after a change to loading or freeing.

set -eu -o pipefail
cd "$(dirname "$0")/.."

quick=0
[ "${1:-}" = "--quick" ] && quick=1

step() { printf '\n== %s\n' "$*"; }

step "debug build";            make -s
step "unit tests";             make -s test
step "static analysis";        make -s analyze
if [ $quick = 1 ]; then
    printf '\ncheck: the quick checks passed\n'
    exit 0
fi
step "end to end";             make -s e2e
step "asan build and tests";   make -s CONFIG=asan all test
step "end to end under asan";  E2E_BIN=build/asan/fta tests/e2e.sh
step "release build";          make -s release

printf '\ncheck: everything passed\n'
