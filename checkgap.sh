#!/bin/sh
# From the repository root, using Python 3.10+ and a C++17 compiler.
set -eu
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for stem in twoactive threegate lastgate
do
    "${CXX:-c++}" -std=c++17 -O3 "$stem.cpp" -o "$work/$stem"
done
for n in 2 4 6
do
    "$work/twoactive" "$n"
done
for stem in lastsix oppose6 linked lastv lastvx thirdcore oneopen beforegate shiftgate
do
    echo "$stem"
    python3 -B "$stem.py"
done
"$work/threegate"
python3 -B lastgate.py "$work/lastgate"
