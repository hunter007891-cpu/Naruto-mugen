#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
gcc -std=c11 -O1 -Wall -Werror -fsanitize=undefined -fno-sanitize-recover=undefined ps3/test_forms.c ps3/menu.c -lz -o "$tmp/forms"
stdbuf -oL "$tmp/forms" "$@"
