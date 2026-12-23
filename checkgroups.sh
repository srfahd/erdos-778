#!/bin/sh
# Local lemmas, degree lists through eight and the conditional reductions.
set -eu
cd "$(dirname "$0")"
python3 -B -c 'import sys; sys.exit(0 if __debug__ else "Enable Python assertions")'
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for name in smallset treecharge coverconstant twoloops rectangles degreesix upto21 onesingle twins12 twelveL sevenY y3 other12 y2 eightfinish broadgroups
do
    echo "$name"
    python3 -B "$name.py"
done
sh check_tenL.sh
sh check_tenY.sh
sh check_y2.sh
python3 -B oneround.py 14
python3 -B allB.py certificates/B/*.txt
for name in fourblocks fourthree latefour spectrum2 u9 twinsleaf sevenY y3 fouractive eightgap
do
    echo "$name"
    c++ -O3 -std=c++17 "$name.cpp" -o "$work/check"
    "$work/check"
done
python3 -B diamond12.py
c++ -O3 -std=c++17 diamond12.cpp -o "$work/check"
"$work/check" < diamond12.txt
for n in 4 5 6 7 8
do
    for option in '' -DTAIL
    do
        echo "spectrum $n $option"
        c++ -O3 -std=c++17 -DORDER="$n" $option spectrum.cpp -o "$work/check"
        "$work/check"
    done
done
