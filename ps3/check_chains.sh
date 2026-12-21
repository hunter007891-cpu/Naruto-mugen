#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
gcc -DROOT='"./"' -std=c11 -O2 -fsanitize=undefined ps3/test_chains.c ps3/menu.c -lz -o "$tmp/chains"
PYTHONPATH=ps3 python3 -B -c 'from check_roster import actor,sys
for i in [100,*range(134)]: sys.stdout.buffer.write(actor(i))' "$1" > "$tmp/frames"
(cd "$1" && "$tmp/chains" "${2:-free}" < "$tmp/frames")
