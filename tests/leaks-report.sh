# Sourced by tests/leaks.sh and tests/leaks-paths.sh: read a `leaks` report and judge it.
#
#   leaks_report <report> <game's name>
#
# Prints the summary and a line per failure, and returns 1 on any failure: a leaked block whose
# stack passes through the game's own code, or a root leak of a type not in
# tests/leaks-baseline.txt (macOS's own, which come and go with system updates). Returns 2 if the
# report has no summary.

leaks_report() {
    local report=$1 name=$2 baseline=tests/leaks-baseline.txt fail=0 summary own known type
    summary=$(grep -m1 -E 'leaks for [0-9]+ total leaked bytes' "$report")
    if [ -z "$summary" ]; then
        echo "leaks: FAIL, couldn't read the leaks report (see $report)"
        return 2
    fi
    echo "leaks: ${summary#Process *: }"

    # a stack frame in the game itself: "  7   fta   0x1020b4f2c read_shapes + 120  fmain2.c:1088"
    own=$(grep -cE "^[[:space:]]*[0-9]+[[:space:]]+${name}[[:space:]]+0x" "$report")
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
    done < <(grep -E "^STACK OF .*'ROOT [A-Z]+: <" "$report" |
        sed -E "s/.*'ROOT [A-Z]+: <([^ >]+).*/\1/" | sort -u)
    return $fail
}
