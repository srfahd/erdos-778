#!/bin/sh
# Use C++17 with unsigned 128-bit integers. Keep assertions enabled.
set -eu
cd "$(dirname "$0")"
python3 -B -c 'import sys; sys.exit(0 if __debug__ else "Enable Python assertions")'
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build() {
    echo "Building $1"
    "${CXX:-c++}" -std=c++17 -O3 "$1.cpp" -o "$work/$1"
}
tables() {
    python3 -B oneround.py 16
    for name in mark16 center14 doublecenter diamond12
    do
        echo "$name"
        python3 -B "$name.py"
    done
}
limits() {
    build center14
    for group in nine four high
    do
        echo "$group"
        "$work/center14" "$group"
    done
}
links() {
    for name in mobile hseven u9
    do
        build "$name"
        "$work/$name"
    done
    build diamond12
    "$work/diamond12" < diamond12.txt
}
earlier() {
    sh check16.sh win
    python3 -B even14.py
    python3 -B fiveholes.py
    python3 -B holes19.py
    sh check18.sh ten
    for name in early18 six18 holes19 reduced10
    do
        build "$name"
        "$work/$name"
    done
    build fiveholes
    "$work/fiveholes" 0112152324 0112153467 0104122435 0103122434 \
        0112153446 0112344657 0112345678 0123456789
}
case "${1:-win}" in
    win) tables; limits; links; sh checkcenters.sh; earlier ;;
    tables|limits|links|earlier) "$1" ;;
    centers) sh checkcenters.sh ;;
    *) echo "Use win, tables, limits, links, centers or earlier" >&2; exit 2 ;;
esac
