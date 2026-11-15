#!/bin/bash
# make check: everything to run before a commit, in order, stopping at the first failure.
#
#   0. the changed C lines are in .clang-format's style (make format-check; skipped outside a
#      git checkout or without clang-format), and the map's kinds list in the game
#      (assets/hires/map/kinds.txt) is the same as its source (utility/sprites/mapkinds.txt),
#      which paintmap.sh copies over it: an edit made to one copy only is lost or not played
#   1. the debug build (./fta, warnings are errors)
#   2. the unit tests and the quick leak check (make test)
#   3. the static analyser, against tests/analyze-baseline.txt (make analyze)
#   4. the end-to-end scripts (make e2e)
#   5. the leaks tool over saving, reviving, loading and art switches (make leaks-paths)
#   6. the sanitised build, its unit tests and the end-to-end scripts under it (make asan)
#   7. the release build, and the end-to-end scripts on it (the build the Apple TV runs)
#   with --full, also:
#   8. the end-to-end scripts under ThreadSanitizer (make tsan): races with the sound thread
#   9. the end-to-end scripts with locals started as a pattern and as zero (make uninit)
#
#   tests/check.sh           steps 0 to 7, about thirteen minutes
#   tests/check.sh --quick   steps 0 to 3, about three and a half minutes
#   tests/check.sh --full    every step, about 27 minutes: before merging into another
#                            branch (appletv) or a release
#
# The windowed leak checks (make leaks, make leaks-regions) open a window for minutes, so they
# are left out: run them by hand after a change to loading or freeing.

set -eu -o pipefail
cd "$(dirname "$0")/.."

mode=normal
case "${1:-}" in
    "") ;;
    --quick) mode=quick ;;
    --full) mode=full ;;
    *) echo "check: tests/check.sh [--quick | --full]" >&2; exit 2 ;;
esac

start=$(date +%s)
step() { printf '\n== %s (%d s in)\n' "$*" $(($(date +%s) - start)); }
done_() { printf '\ncheck: %s passed, in %d s\n' "$1" $(($(date +%s) - start)); }

step "format";                     make -s format-check
step "map kinds copies"
if ! cmp -s utility/sprites/mapkinds.txt assets/hires/map/kinds.txt; then
    echo "check: assets/hires/map/kinds.txt differs from utility/sprites/mapkinds.txt, its source:" >&2
    diff utility/sprites/mapkinds.txt assets/hires/map/kinds.txt >&2 || true
    echo "check: edit utility/sprites/mapkinds.txt and copy it over the other" >&2
    exit 1
fi
step "debug build";                make -s
step "unit tests and quick leaks"; make -s test
step "static analysis";            make -s analyze
if [ $mode = quick ]; then
    done_ "the quick checks"
    exit 0
fi
step "end to end";                 make -s e2e
step "leaks tool on the paths";    make -s leaks-paths
step "asan build and tests";       make -s CONFIG=asan all test
step "end to end under asan";      E2E_BIN=build/asan/fta tests/e2e.sh
step "release build";              make -s release
step "end to end on release";      E2E_BIN=build/release/fta tests/e2e.sh
if [ $mode = normal ]; then
    done_ "everything but --full's"
    exit 0
fi
step "tsan build";                 make -s tsan
step "end to end under tsan";      E2E_BIN=build/tsan/fta tests/e2e.sh
step "uninitialised locals";       make -s uninit
done_ "everything"
