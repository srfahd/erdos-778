#!/bin/sh
# Three additional P10 openings and the finite reductions through M16.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
python3 -B even14.py
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra extra12.cpp -o "$work/make"
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -DREAD12 extra12.cpp -o "$work/read"
for shape in far near spoke
do
    "$work/make" "$shape" "$work/data"
    "$work/read" "$shape" "$work/data"
done
