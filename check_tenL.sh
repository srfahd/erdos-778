#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
c++ -std=c++17 -O3 -DBUILD_TEN_L tenL.cpp -o "$work/build"
c++ -std=c++17 -O3 tenL.cpp -o "$work/read"
"$work/build" "$work/tree"
"$work/read" "$work/tree"
head -c 1000 "$work/tree" > "$work/part"
if "$work/read" "$work/part" 2>"$work/error"; then exit 1; fi
grep -q 'missing byte' "$work/error"
printf X >> "$work/tree"
if "$work/read" "$work/tree" 2>"$work/error"; then exit 1; fi
grep -q 'trailing bytes' "$work/error"
