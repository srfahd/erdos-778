#!/bin/sh
# Two interrupted stars in the marked game on thirteen.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -DDIRECT15 replay_preload.cpp -o "$work/check"
case "${1:-stored}" in
    stored) ;;
    build)
        "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -DRECORD15 make_preload.cpp -o "$work/make" ;;
    *) exit 2 ;;
esac
for root in 134 378
do
    if [ "${1:-stored}" = build ]
    then
        TRANSCRIPT15="$work/data" "$work/make" "$root"
    else
        gzip -dc "certificates/split17/$root.gz" > "$work/data"
    fi
    "$work/check" "$root" "$work/data"
done
