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
    python3 -B audit19.py
    python3 -B audit78.py
    run sym78 close78 last59 first78
}
tables(){
    for file in reduce19 verifyfull19 linked19 answer67 diamond19 oneround holes19 fiveholes \
        three15 lean27 pendingq
    do
        echo "Checking $file"
        python3 -B "$file.py"
    done
}
other(){
    build pendingstar
    gzip -dc certificates/split17/K401.gz > "$work/data"
    "$work/pendingstar" "$work/data"
    run early18 diamond19 holes19 six18 reduced10 links15
    build fiveholes
    "$work/fiveholes" 0112152324 0112153467 0104122435 0103122434 \
        0112153446 0112344657 0112345678 0123456789
}
earlier(){
    sh check17.sh win
    sh check_preload.sh stored
    sh check_stars17.sh
    sh check18.sh ten
}
case "${1:-win}" in
    win) tables; earlier; other; stage3; fresh; stage215; stage213 ;;
    stage215|stage213|stage3|fresh|tables|other|earlier) "$1" ;;
    *) echo "Use win, stage215, stage213, stage3, fresh, tables, other or earlier" >&2; exit 2 ;;
esac
