#!/bin/sh
set -eu
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
case "${1:-}" in
  generate)
    "${CXX:-c++}" -std=c++17 -O3 nineof12.cpp -o "$dir/make"
    "$dir/make" "$dir/proof"
    ;;
  '') gzip -dc certificates/degree/nineof12.gz > "$dir/proof" ;;
  *) exit 2 ;;
esac
"${CXX:-c++}" -std=c++17 -O3 -DREPLAY_NINE nineof12.cpp -o "$dir/check"
"$dir/check" "$dir/proof"
