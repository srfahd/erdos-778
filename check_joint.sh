#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
case "${1:-replay}" in
    replay) src=replay_joint.cpp ;;
    audit) src=audit_joint.cpp ;;
    *) exit 2 ;;
esac
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra "$src" -o "$work/check"
gzip -dc certificates/degree/P10.joint.gz > "$work/data"
"$work/check" "$work/data"
