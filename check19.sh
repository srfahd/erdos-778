#!/bin/sh
# Use a C++17 compiler with unsigned 128-bit integers. Keep assertions on.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
build(){
    echo "Building $1"
    "${CXX:-c++}" -std=c++17 -O3 "$1.cpp" -o "$work/$1"
}
run(){
    for target in "$@"
    do
        build "$target"
        "$work/$target"
    done
}
stage215(){
    python3 -B audit215.py
    build early213
    "$work/early213" 17
    run next215 two215 row35 row46 row67 row68 row13
}
fresh(){
    run leaves256 line46
}
stage3(){
    python3 -B lowstar.py
    build replay_lowstar
    for k in 2 3
    do
        gzip -dc "certificates/split17/G$k.gz" > "$work/data"
        "$work/replay_lowstar" "$k" "$work/data"
    done
    run freshrow tree334 path337 leaf317 second317 chain317 endchain path317 \
        fork314 pair314 narrow314 triangle314 final314 final313 cross378
}
stage213(){
    run twored213 fork213 second213 late213 end213 spoke213 fresh17 pair17 \
        late27 late47 among17 last17 red23 red24 term24 last24 red27 other27 \
        edge27 either27 round27 shift27 piece27 join27 last58 corner26 other26 \
        last26 final27 negative213 links213 allow314 split19
    build outer213
    "$work/outer213" 37
    "$work/outer213" 47
    run box29 after29 red29
}
case "${1:-}" in
    stage215|stage213|stage3|fresh) "$1" ;;
    *) echo "Use stage215, stage213, stage3 or fresh" >&2; exit 2 ;;
esac
