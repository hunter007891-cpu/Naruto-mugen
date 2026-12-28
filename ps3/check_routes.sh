#!/usr/bin/env bash
set -eu
if [[ ${3:-} && ( $2 != ranges || $3 != --responses && $3 != --moving ) ]]; then exit 2; fi
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
gcc -std=c11 -O2 -Wall -fsanitize=undefined -DROOT='"./"' ps3/test_${2:-routes}.c ps3/menu.c -lz -o "$tmp/routes"
PYTHONPATH=ps3 python3 -B -c 'from check_roster import actor,sys
for i in [100,*range(134)]: sys.stdout.buffer.write(actor(i))' "$1" > "$tmp/frames"
(cd "$1" && stdbuf -oL "$tmp/routes" ${3:+"$3"} < "$tmp/frames")
