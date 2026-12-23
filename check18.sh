#!/bin/sh
# Use a C++17 compiler with unsigned 128-bit integers. Keep assertions on.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build(){
    name=$1
    shift
    "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra "$@" "$name.cpp" -o "$work/$name"
}
tables(){
    for name in win18 paths18 mixed18 corner18 fourlinks weakmark reply03 reply13 early18 reply48 branch27
    do
        python3 -B "$name.py"
    done
}
earlier(){
    sh check_joint.sh
    sh check16.sh win
    sh check_even14.sh
}
ten(){
    build tenof12 -DRED_FIRST18 -DFIXED_SLOTS
    "$work/tenof12" 12 15 24
    "$work/tenof12" 25 26
    "$work/tenof12" 27
}
other(){
    for name in six18 last04 weakk9 dlinks elinks early18
    do
        build "$name"
        "$work/$name"
    done
}
case "${1:-win}" in
    win) tables; earlier; ten; other ;;
    tables) tables ;;
    earlier) earlier ;;
    ten) ten ;;
    other) other ;;
    *) exit 2 ;;
esac
