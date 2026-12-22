#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra replay_center4.cpp -o "$work/read"
gzip -dc certificates/split17/five.gz > "$work/data"
"$work/read" "$work/data"
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -DRECORD15 make_center4.cpp -o "$work/make"
TRANSCRIPT15="$work/rebuilt" "$work/make"
"$work/read" "$work/rebuilt"
