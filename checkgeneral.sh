#!/bin/sh
# Short checks for the all-order strategies and their limitations.
# Small-order inputs and the separate residual classification have their own drivers.
set -eu
cd "$(dirname "$0")"
python3 -B -c 'import sys; sys.exit(0 if __debug__ else "Enable Python assertions")'
for name in doublemany lastmany tenmoves duelodd forest degreeduel doublefour_ext fourduo lastv lastvx thirdcore lastfight criticalrows complement pairsize obstruction adaptivecover
do
    echo "$name"
    python3 -B "$name.py"
done
