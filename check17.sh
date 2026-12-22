#!/bin/sh
# Reproduce the reduction. This does not claim a win for all of K17.
set -eu
cd "$(dirname "$0")"
python3 -B path17.py
sh check15.sh
sh check_preload.sh stored
sh check_stars17.sh
