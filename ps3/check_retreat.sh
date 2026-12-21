#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
game=$(realpath "${1:?USRDIR}")
gcc -std=c11 -O1 -Wall -Werror -fsanitize=undefined -fno-sanitize-recover=undefined -DROOT='"./"' ps3/test_retreat.c ps3/menu.c -lz -o "$tmp/check"
PYTHONPATH=ps3 python3 -B -c 'from check_roster import actor,sys
for i in range(134): sys.stdout.buffer.write(actor(i))' "$game" > "$tmp/frames"
(cd "$game" && stdbuf -oL "$tmp/check" < "$tmp/frames")
