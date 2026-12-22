#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for test in triple threshold; do
    "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra "replay_$test.cpp" -o "$work/check"
    gzip -dc "certificates/degree/P10.$test.gz" > "$work/data"
    "$work/check" "$work/data"
done
