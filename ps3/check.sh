#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
python3 -B -m unittest discover -s tools
python3 -B -m unittest discover -s ps3
tmp=$(mktemp -d)
gcc -std=c11 -Wall -Werror ps3/test_air_color.c -o "$tmp/color"
"$tmp/color"
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined ps3/menu.c ps3/test_menu.c -o "$tmp/test_menu"
"$tmp/test_menu" "$tmp/menu.cfg"
gcc -std=c11 -Wall -fsanitize=undefined ps3/menu.c ps3/fight.c ps3/test_fight.c -lz -o "$tmp/fight"
"$tmp/fight"
gcc -std=c11 -Wall -fsanitize=undefined ps3/menu.c ps3/test_flow.c -lz -o "$tmp/flow"
"$tmp/flow"
gcc -std=c11 -Wall -fsanitize=undefined ps3/menu.c ps3/test_pause.c -lz -o "$tmp/pause"
"$tmp/pause"
mkdir -p "$tmp/mods/chars" "$tmp/mods/stages"
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -DROOT="\"$tmp/\"" ps3/menu.c ps3/test_catalog.c -o "$tmp/catalog"
"$tmp/catalog"
gcc -std=c11 -Wall -fsanitize=undefined ps3/menu.c ps3/test_movement.c -lz -o "$tmp/movement"
"$tmp/movement"
gcc -std=c11 -Wall -fsanitize=undefined ps3/menu.c ps3/test_flight.c -lz -o "$tmp/flight"
"$tmp/flight"
gcc -std=c11 -Wall -fsanitize=undefined ps3/menu.c ps3/test_import.c -lz -o "$tmp/import"
"$tmp/import"
tmp=$(mktemp -d)
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -DROOT="\"$tmp/\"" ps3/menu.c ps3/test_discovery.c -o "$tmp/discovery"
"$tmp/discovery"
gcc -std=c11 -Wall -Wno-unused-function -fsanitize=undefined ps3/test_palette.c -lz -o "$tmp/palette"
"$tmp/palette"
gcc -std=c11 -O2 -Wall -Werror -fsanitize=undefined ps3/test_foreground.c -lm -lz -o "$tmp/foreground"
"$tmp/foreground"
gcc -std=c11 -O2 -Wall -Werror -fsanitize=undefined ps3/test_random.c ps3/menu.c -o "$tmp/random"
"$tmp/random"
