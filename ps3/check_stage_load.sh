#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'unlink "$tmp/load" && rmdir "$tmp"' EXIT
gcc -O2 -Wall -fsanitize=undefined -fno-sanitize-recover=undefined -I "${2:-/workspace/scratch/v39/include}" ps3/test_stage_load.c -lm -o "$tmp/load"
"$tmp/load" "${1:?USRDIR}"
