#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra replay_joint.cpp -o "$work/check"
gzip -dc certificates/degree/P10.joint.gz > "$work/data"
"$work/check" "$work/data"
