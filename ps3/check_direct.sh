#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
gcc "-DROOT=\"$(realpath "$1")/\"" -O2 -std=c11 -Wall -fsanitize=undefined ps3/test_tech.c ps3/menu.c -lz -o "$tmp/tech"
"$tmp/tech" "${1:?USRDIR}/tech.bin"
gcc -DROOT='"./"' -O2 -std=c11 -Wall -fsanitize=undefined ps3/test_cancels.c ps3/menu.c -lz -o "$tmp/cancels"
(cd "$1" && "$tmp/cancels")
gcc -std=c11 -O1 -Wall -Werror -fsanitize=undefined ps3/test_voices.c ps3/menu.c -lz -o "$tmp/voices"
(cd "$1" && "$tmp/voices")
if [[ -n ${2:-} ]]; then
    gcc -O2 -std=c11 -Wall -fsanitize=undefined ps3/test_raw.c ps3/menu.c -lz -o "$tmp/raw"
    gcc -O2 -std=c11 -Wall -fsanitize=undefined ps3/test_scene.c ps3/menu.c -lz -o "$tmp/scenes"
    "$tmp/raw" "$2"/chars/*/*.[dD][eE][fF]
    "$tmp/scenes" "$2"/stages/*.[dD][eE][fF]
fi
