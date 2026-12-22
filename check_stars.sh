#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build() {
    "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra "$1.cpp" -o "$work/$1"
}
case "${1:-search}" in
    search)
        build split_win
        build test_four
        build preemption
        build fifth
        build fourth
        build verify4
        build counter15
        build conditional15
        build star_cases
        "$work/split_win" 5
        "$work/test_four"
        "$work/preemption"
        "$work/fifth"
        "$work/fourth"
        gzip -dc certificates/degree/common4.gz > "$work/common4"
        "$work/verify4" < "$work/common4"
        "$work/counter15" 2
        "$work/counter15" 3
        "$work/conditional15" 1
        "$work/conditional15" 4
        set -- star_cases c x y z f 0 1 4 3 2
        ;;
    audit)
        build audit_split
        build audit_cases
        "$work/audit_split"
        set -- audit_cases c x y z w f 0 1 4 3 2
        ;;
    *) exit 2 ;;
esac
check="$1"
shift
for group in "$@"
do
    "$work/$check" "$group"
done
