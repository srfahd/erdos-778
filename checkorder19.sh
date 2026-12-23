#!/bin/sh
# Usage: sh checkorder19.sh g++-13 clang++
# Each command should use its own standard C++ library.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
first=${1:-g++-13}
second=${2:-clang++}
"$first" --version
"$second" --version
for name in pair17 late27 close78 second317 chain317 leaf317 fork314 triangle314
do
    echo "$name"
    "$first" -std=c++17 -O3 "$name.cpp" -o "$work/a"
    "$second" -std=c++17 -O3 "$name.cpp" -o "$work/b"
    "$work/a" > "$work/first" 2>&1
    "$work/b" > "$work/second" 2>&1
    cmp "$work/first" "$work/second"
    tail -n 1 "$work/first"
done
echo "All eight pairs of outputs match."
