#!/usr/bin/env bash
# Reuse the exact game objects and replace only the program entry point.
set -euo pipefail
repo=$(cd "$(dirname "$0")/.." && pwd)
source "$repo/tools/env.sh"
base=$(realpath "${1:?path to compiled p3928 directory}")
work=$(mktemp -d "${2:-/tmp}/check-ppu.XXXXXX")
mkdir "$work/p3928"
cp -a "$base"/{source,include,Makefile} "$work/p3928/"
mkdir "$work/p3928/build"
cp -a "$base"/build/*.o "$work/p3928/build/"
cd "$work/p3928"
cp "$repo/ps3/test_load_ppu.c" source/main.c
make -j4 -W source/main.c
test -f build/p3928.elf
echo "$PWD/build/p3928.elf"
