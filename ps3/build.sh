#!/usr/bin/env bash
set -eo pipefail
repo=$(cd "$(dirname "$0")/.." && pwd)
source "$repo/tools/env.sh"
cd /workspace/scratch
mkdir -p v2/{source,include,release/USRDIR} assets
if [[ ${1:-} != --reuse ]]; then
  unrar-nonfree x -o+ -inul game.bin '*/data/MENU.mp3' '*/data/select.mp3' '*/data/system.snd' '*/chars/*.sff' '*/data/systemHD.*' '*/data/selectHD.def' '*/data/MugenClimax/Main_Menu.sff' assets/
  root="assets/Naruto MUGEN Battle Climax (DirectX)"
  gcc -DROSTER_CLI "$repo/src/roster.c" -o roster
  ./roster < "$root/data/selectHD.def" | python3 -B "$repo/ps3/assets.py" "$root" v2/release/USRDIR
fi
sample=PSL1GHT/samples
sed '/#include <cairo/d' "$sample/graphics/cairo/source/rsxutil.c" > v2/source/rsxutil.c
cp "$sample/graphics/cairo/include/rsxutil.h" v2/include/
cp "$repo/ps3/"{main,view,sound,menu}.c "$repo/ps3/"*.h v2/source/
sed 's/Pad Test - PSL1GHT/Battle Climax - Menu 0.2/;s/TEST0PAD1/NMBC00002/;s/:= -lio$/:= -lio -laudio -lm -lrsx -lgcm_sys -lsysutil -lrt -llv2/' "$sample/input/padtest/Makefile" >v2/Makefile
make -C v2
if [[ ${ELF_ONLY:-0} != 1 ]]; then make -C v2 pkg; fi
