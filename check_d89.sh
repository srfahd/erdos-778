#!/bin/sh
# All 29 off-star moves for Alice after each of four possible blue spokes.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for name in makeT replayT auditT
do
    "${CXX:-c++}" -std=c++17 -O3 "$name.cpp" -o "$work/$name"
done
check_spoke() {
    spoke=$1
    except=$2
    depth=$3
    set -- 34 56 35 68 06 69 36 03 89 "$spoke" "except=$except"
    echo "D 03 89 blue $spoke"
    "$work/makeT" "$work/data" "$depth" 300000 "$@"
    "$work/replayT" "$work/data" "$depth" "$@"
    "$work/auditT" "$work/data" "$depth" "$@"
}
check_spoke 16 264667 1
check_spoke 26 164667 1
check_spoke 46 162667 1
check_spoke 67 162646 2
