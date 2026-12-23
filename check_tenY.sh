#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
c++ -std=c++17 -O3 -DBUILD_FINISH finish10.cpp -o "$work/build"
c++ -std=c++17 -O3 finish10.cpp -o "$work/read"
check_board() {
    depth=$1
    budget=$2
    shift 2
    "$work/build" "$work/tree" "$depth" "$budget" "$@"
    "$work/read" "$work/tree" "$depth" "$@"
}
check_board 4 20000 1 -2 0 1 1 1 0 0 0 0 01 02 03 04 05 12
check_board 6 40000 3 -1 0 1 -1 0 0 0 0 0 01 02 03 04 05 12 14 45
