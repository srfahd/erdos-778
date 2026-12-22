#!/bin/sh
# The high-center games on eleven and the split center on thirteen.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
python3 -B stars17.py
sh check_center4.sh
for source in replay_preload check_k12
do
    "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra "$source.cpp" -o "$work/$source"
done
case "${1:-stored}" in
    stored)
        gzip -dc certificates/split17/K401.gz > "$work/data" ;;
    build)
        for source in make_preload make_k12
        do
            "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -DRECORD15 "$source.cpp" -o "$work/$source"
        done
        TRANSCRIPT15="$work/data" "$work/make_k12" 7 4 01 ;;
    *) exit 2 ;;
esac
"$work/check_k12" 4 01 "$work/data"
for root in 415 456 345 234 347 314 235 123 213
do
    if [ "${1:-stored}" = build ]
    then
        TRANSCRIPT15="$work/data" "$work/make_preload" "$root"
    else
        gzip -dc "certificates/split17/$root.gz" > "$work/data"
    fi
    "$work/replay_preload" "$root" "$work/data"
done
