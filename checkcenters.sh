#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
c++ -std=c++17 -O3 -DBUILD_FINISH finish10.cpp -o "$work/build"
c++ -std=c++17 -O3 finish10.cpp -o "$work/read"
check_board() {
    depth=$1
    budget=$2
    shift 2
    echo "$@"
    "$work/build" "$work/tree" "$depth" "$budget" "$@"
    "$work/read" "$work/tree" "$depth" "$@"
}
for k in ${*:-2 3 4 5 6 7 8 C}
do
    echo "Case $k"
    if [ "$k" = C ]; then
        check_board 6 30000 1 -1 0 1 1 0 0 0 0 0 01 02 03 12 14
        continue
    fi
    case "$k" in
      2|4) depth=7; budget=50000 ;;
      3|5|6|7|8) depth=6; budget=20000 ;;
      *) exit 2 ;;
    esac
    a=$((3-k%2))
    set -- "$a" "$((2-a))" 0 0 0 0 0 0 0 0 01
    for i in 0 1; do
        j=2
        while [ "$j" -le "$((k+1))" ]; do
            set -- "$@" "$i$j"
            j=$((j+1))
        done
    done
    check_board "$depth" "$budget" "$@"
done
