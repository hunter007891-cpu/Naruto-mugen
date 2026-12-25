#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
game=$(realpath "${1:?installed USRDIR}")
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
gcc -O1 -Wall -std=c11 -fsanitize=undefined -fno-sanitize-recover=undefined -DROOT='"./"' ps3/test_helpers.c ps3/menu.c -lz -o "$tmp/test_helpers"
PYTHONPATH=ps3 python3 -B -c 'from check_roster import actor,sys
for i in [100,*range(134)]: sys.stdout.buffer.write(actor(i))' "$game" > "$tmp/frames"
(cd "$game" && "$tmp/test_helpers" < "$tmp/frames")
