#!/bin/sh
# usage: tests/run.sh <ftlc> [test.cpp...]
# tests/run/*.cpp must compile and exit 0; tests/fail/*.cpp must be rejected with the text of their "// error:" line.
# A "// std:" line replaces the default standard, c++23.
set -u
ftlc=$1
shift
dir=$(dirname "$0")
[ $# -gt 0 ] || set -- "$dir"/run/*.cpp "$dir"/fail/*.cpp
tmp=$(mktemp -d) || exit 2
trap 'rm -rf "$tmp"' EXIT
export FTLC_NOCACHE=1
failed=0
for t; do
    std=$(sed -n 's,^// std: ,,p' "$t")
    for opt in -O0 -O3; do
        "$ftlc" -std="${std:-c++23}" "$opt" -w "$t" -o "$tmp/out" > "$tmp/log" 2>&1
        status=$?
        case $t in
            */fail/*)
                want=$(sed -n 's,^// error: ,,p' "$t")
                [ $status -eq 1 ] && [ -n "$want" ] && grep -qF -- "$want" "$tmp/log" && continue
                ;;
            *)
                if [ $status -eq 0 ]; then
                    "$tmp/out" > "$tmp/log" 2>&1
                    status=$?
                    [ $status -eq 0 ] && continue
                fi
                ;;
        esac
        failed=$((failed + 1))
        echo "FAIL $opt $t (exit $status)"
        sed 's/^/    /' "$tmp/log" | head -n 8
    done
done
[ $failed -eq 0 ] && echo "ok: $# tests"
exit $((failed != 0))
