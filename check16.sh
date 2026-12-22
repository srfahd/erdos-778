#!/bin/sh
# Generate the proofs locally, then replay each one in both readers.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
python3 -B openings16.py
for src in make16 replay16 audit16
do
    "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra "$src.cpp" -o "$work/$src"
done
case "${1:-base}" in
    base) set -- Q S C ;;
    extra) set -- U ;;
    paths) set -- H01 H02 H12 H23 F P R ;;
    Q|S|C|H01|H02|H12|H23|F|P|R) set -- "$1" ;;
    *) exit 2 ;;
esac
for mode in "$@"
do
    "$work/make16" "$mode" "$work/data"
    "$work/replay16" "$mode" "$work/data"
    "$work/audit16" "$mode" "$work/data"
done
