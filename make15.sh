#!/bin/sh
# Rebuild to stdout. Alternative valid strategies can give different bytes.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for s in audit_split audit_cases audit_deep replay15
do
    "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -DRECORD15 "$s.cpp" -o "$work/$s"
done
TRANSCRIPT15="$work/5" "$work/audit_split" >&2
for k in 0 1 2 3 4
do
    TRANSCRIPT15="$work/$k" "$work/audit_cases" "$k" >&2
done
TRANSCRIPT15="$work/6" "$work/audit_deep" >&2
cd "$work"
cat 5 0 1 2 3 4 6 > data
./replay15 data >&2
gzip -nc data
