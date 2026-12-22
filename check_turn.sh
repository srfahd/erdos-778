#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for tool in replay_cap replay_switch; do
    "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra "$tool.cpp" -o "$work/$tool"
done
gzip -dc certificates/degree/P10.cap.gz > "$work/cap"
"$work/replay_cap" "$work/cap" "$(python3 -B turn.py trace)"
python3 -B turn.py > "$work/roots"
gzip -dc certificates/degree/P10.turn.gz > "$work/data"
"$work/replay_switch" "$work/data" turn < "$work/roots"
