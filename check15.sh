#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build() {
    "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra "$1.cpp" -o "$work/$1"
}
case "${1:-replay}" in
    replay|direct|negative)
        python3 -B transfer.py 15
        if [ "${1:-}" = direct ]; then
            "${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -DDIRECT15 replay15.cpp -o "$work/replay15"
        else
            build replay15
        fi
        gzip -dc certificates/degree/P11.gz > "$work/data"
        if [ "${1:-}" = negative ]; then
            ulimit -c 0
            python3 -B test15.py "$work/replay15" "$work/data"
        else
            "$work/replay15" "$work/data"
        fi
        ;;
    alternate)
        python3 -B transfer.py 15
        build audit15
        gzip -dc certificates/degree/P11.gz > "$work/data"
        "$work/audit15" < "$work/data"
        ;;
    search)
        build deep15
        "$work/deep15"
        ;;
    audit)
        build audit_deep
        "$work/audit_deep"
        ;;
    *) exit 2 ;;
esac
