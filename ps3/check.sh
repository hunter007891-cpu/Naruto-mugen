#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
python3 -B -m unittest discover -s tools
python3 -B -m unittest discover -s ps3
tmp=$(mktemp -d)
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined ps3/menu.c ps3/test_menu.c -o "$tmp/test_menu"
"$tmp/test_menu" "$tmp/menu.cfg"
