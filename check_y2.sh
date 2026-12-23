#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
c++ -std=c++17 -O3 -DBUILD_FINISH finish10.cpp -o "$work/build"
c++ -std=c++17 -O3 finish10.cpp -o "$work/read"
set -- 2 -1 0 1 0 0 0 0 0 0 01 02 12 13
"$work/build" "$work/tree" 6 15000 "$@"
"$work/read" "$work/tree" 6 "$@"
set -- 3 -2 0 1 0 0 0 0 0 0 01 02 03 04 05 12 14 15
"$work/build" "$work/tree" 7 50000 "$@"
"$work/read" "$work/tree" 7 "$@"
