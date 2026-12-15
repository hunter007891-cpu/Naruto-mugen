#!/usr/bin/env bash
set -eo pipefail
repo=$(cd "$(dirname "$0")/.." && pwd)
source "$repo/tools/env.sh"
cd /workspace/scratch
mkdir -p port/{source,include,release/USRDIR} assets
if [[ ${1:-} != --reuse ]]; then
  unrar-nonfree x -o+ -inul game.bin '*/chars/*.sff' '*/data/systemHD.*' '*/data/selectHD.def' '*/data/MugenClimax/Main_Menu.sff' assets/
  root="assets/Naruto MUGEN Battle Climax (DirectX)"
  gcc -DROSTER_CLI "$repo/src/roster.c" -o roster
  ./roster < "$root/data/selectHD.def" | python3 "$repo/ps3/assets.py" "$root" port/release/USRDIR
fi
sample=PSL1GHT/samples
sed '/#include <cairo/d' "$sample/graphics/cairo/source/rsxutil.c" > port/source/rsxutil.c
cp "$sample/graphics/cairo/include/rsxutil.h" port/include/
cp "$repo/ps3/main.c" port/source/
sed 's/Pad Test - PSL1GHT/Battle Climax - Menu Demo/;s/TEST0PAD1/NMBC00001/;s/:= -lio$/:= -lio -lrsx -lgcm_sys -lsysutil -lrt -llv2/' "$sample/input/padtest/Makefile" >port/Makefile
make -C port
make -C port pkg
