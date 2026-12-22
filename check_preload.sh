#!/bin/sh
# Regenerate local certificates and verify them with the order-fifteen checker.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
python3 -B preload.py
mode=${1:-build}
case "$mode" in
    build) "${CXX:-c++}" -std=c++17 -Wall -Wextra -O3 -DRECORD15 make_preload.cpp -o "$work/make" ;;
    stored) ;;
    *) exit 2 ;;
esac
"${CXX:-c++}" -std=c++17 -Wall -Wextra -O3 replay_preload.cpp -o "$work/read"
for root in W M L D J
do
    if [ "$mode" = build ]
    then
        TRANSCRIPT15="$work/data" "$work/make" "$root"
    else
        gzip -dc "certificates/preload/$root.gz" > "$work/data"
    fi
    "$work/read" "$root" "$work/data"
done
