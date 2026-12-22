#!/bin/sh
# Compile in a temporary directory, then replay each certificate separately.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra replay_degree.cpp -o "$work/check"
for game in K4 K6 P5 P7 P8 P9; do
    gzip -dc "certificates/degree/$game.blue.gz" > "$work/data"
    "$work/check" "$game" "$work/data"
done
