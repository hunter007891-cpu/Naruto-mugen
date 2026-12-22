#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
gcc -DROOT='"./"' -O1 -std=c11 -Wall -fsanitize=undefined -fno-sanitize-recover=undefined ps3/test_windows.c ps3/menu.c -lz -o "$tmp/check"
(cd "${1:?installed USRDIR}" && "$tmp/check")
