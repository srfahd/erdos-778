#!/bin/sh
# Default checks the older conditional reduction. "win" checks the full proof.
set -eu
cd "$(dirname "$0")"
case "${1:-reduction}" in
    win)
        python3 -B q13.py
        python3 -B -c 'from close17 import cases; cases(win=True)'
        python3 -B -c 'from after15 import cases; cases(win=True)'
        python3 -B reply46.py
        python3 -B -c 'from after16 import cases; cases(win=True)'
        python3 -B final17.py
        sh check15.sh
        sh check_preload.sh win17
        ;;
    reduction)
        python3 -B path17.py
        sh check15.sh
        sh check_preload.sh stored
        sh check_stars17.sh
        ;;
    *) exit 2 ;;
esac
