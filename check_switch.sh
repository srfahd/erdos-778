#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
python3 -B profiles.py > "$work/roots"
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra replay_switch.cpp -o "$work/check"
gzip -dc certificates/degree/P10.switch.gz > "$work/data"
"$work/check" "$work/data" < "$work/roots"
