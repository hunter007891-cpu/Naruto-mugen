#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
game=$(realpath "${1:?installed USRDIR}")
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
extra=()
if [[ ${2:-} == summons ]];then extra+=(-DTEST_SUMMONS);fi
if [[ ${2:-} == pulse ]];then extra+=(-DTEST_PULSE);fi
if [[ ${2:-} == windows ]];then extra+=(-DTEST_WINDOWS);fi
if [[ ${2:-} == impact ]];then extra+=(-DTEST_IMPACT);fi
if [[ ${2:-} == projectiles ]];then extra+=(-DTEST_PROJECTILE);fi
if [[ ${2:-} == captures ]];then extra+=(-DTEST_CAPTURE);fi
gcc "${extra[@]}" -std=c11 -O1 -Wall -fsanitize=undefined -fno-sanitize-recover=undefined -DROOT='"./"' ps3/test_motion.c ps3/menu.c -lz -o "$tmp/check"
PYTHONPATH=ps3 python3 -B -c 'from check_roster import actor,sys
for i in range(134): sys.stdout.buffer.write(actor(i))' "$game" > "$tmp/frames"
(cd "$game" && "$tmp/check" < "$tmp/frames")
