#!/bin/sh
# Use C++17 with unsigned 128-bit integers. Keep assertions enabled.
set -eu
cd "$(dirname "$0")"
python3 -B -c 'import sys; sys.exit(0 if __debug__ else "Enable Python assertions")'
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build() {
    name=$1
    shift
    echo "Building $name"
    "${CXX:-c++}" -std=c++17 -O3 "$@" "$name.cpp" -o "$work/$name"
}
direct() {
    build "$1"
    "$work/$1"
}
listed() {
    build "$1"
    "$work/$1" < "$1.txt"
}
bases() {
    sh check15.sh
    python3 -B paths18.py
    python3 -B corner18.py
    build tenof12 -DRED_FIRST18 -DFIXED_SLOTS
    "$work/tenof12" 12 24
    "$work/tenof12" 27
    direct six18
}
five() {
    direct sixlow
    listed sixplus
    direct mixedstart
    python3 -B third03.py
    direct third7
    listed third07
}
fresh() {
    direct barefour
    listed endfresh
}
four() {
    direct fourPP
    listed finishPP
    direct fourmix
    direct boostmix
    listed finishmix
    fresh
}
case "${1:-all}" in
    all) bases; five; four ;;
    bases|five|four|fresh) "$1" ;;
    *) echo "Use all, bases, five, four or fresh" >&2; exit 2 ;;
esac
