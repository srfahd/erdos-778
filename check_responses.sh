#!/bin/sh
# Any failed check is fatal. Run groups separately to resume long computations.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build() {
    src=$1
    shift
    "${CXX:-c++}" -std=c++17 -O3 "$@" "$src.cpp" -o "$work/$src"
}
if [ "$#" -eq 0 ]; then
    set -- streams deadlines A E red blue more continuations
fi
for group in "$@"; do
    echo "Checking $group"
    case "$group" in
      streams)
        python3 -B exterior16.py
        python3 -B lift16.py
        python3 -B branches.py
        ;;
      deadlines)
        for t in 12 13 14; do
            build fiveT "-DDEEP16=$t"
            case "$t" in
              12) rows="A B C D E" ;;
              13) rows="C D" ;;
              14) rows=E ;;
            esac
            for row in $rows; do "$work/fiveT" "$row"; done
        done
        ;;
      A)
        build redT
        "$work/redT" A07 A08 A25 A27 A28 A36 A79 A89 A03 A35 A38 A23 A37 A57 A58 A13 A17 A15 A18
        ;;
      E)
        build redT -DLOW_RED
        "$work/redT" E371624 E371625 E371626 E371628 E371638 E371645 E371646 E371648 E371658 E371627 E371647 E371657 E371678
        "$work/redT" E371603 E371604 E371605 E371608
        ;;
      red)
        build redT
        "$work/redT" X16
        "$work/redT" B28
        "$work/redT" E03
        ;;
      blue)
        build switchT
        "$work/switchT" 17 03 04 05 08 24 25 26 28 38 45 46 48 58 > "$work/blue.log"
        cat "$work/blue.log"
        # This specific first response is also used in a transposition.
        grep -q '^17 blue 15 verified,' "$work/blue.log"
        ;;
      more)
        build switchT -DBLUE_ADVICE
        for mv in 27 47 57 78; do "$work/switchT" "$mv"; done
        "$work/switchT" --after "34 56 35 68 36 69 89 67 06 37 07 05" 03 14 04 08 13 15 17 18 23 24 25 26 27 28 38 45 46 47 48 57 58 78
        "$work/switchT" --after "34 56 35 68 06 69 36 03 89 26 16 67" 04 05 07 08 13 14 15 18 23 24 25 27 28 37 38 45 47 48 57 58 78
        ;;
      continuations)
        build switchT
        mv "$work/switchT" "$work/direct"
        build switchT -DBLUE_ADVICE
        mv "$work/switchT" "$work/proof"
        set -f
        while IFS='|' read -r left right || [ -n "$left" ]; do
            engine=${left%% *}
            case "$engine" in direct|proof) ;; *) exit 2 ;; esac
            prefix=${left#* }
            echo "Checking $engine $prefix|$right"
            "$work/$engine" --after "$prefix" $right
        done < continuations.txt
        ;;
      *) echo "Unknown verification group $group" >&2; exit 2 ;;
    esac
done
