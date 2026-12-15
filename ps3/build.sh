#!/usr/bin/env bash
set -eo pipefail
repo=$(cd "$(dirname "$0")/.." && pwd)
source "$repo/tools/env.sh"
cd /workspace/scratch
mkdir -p v9/{source,include,release/USRDIR} assets
if [[ ${1:-} != --reuse ]]; then
  unrar-nonfree x -o+ -inul game.bin '*/data/MENU.mp3' '*/data/select.mp3' '*/data/system.snd' '*/chars/*.sff' '*/data/systemHD.*' '*/data/selectHD.def' '*/data/MugenClimax/Main_Menu.sff' assets/
  root="assets/Naruto MUGEN Battle Climax (DirectX)"
  gcc -DROSTER_CLI "$repo/src/roster.c" -o roster
  unrar-nonfree x -o+ -inul game.bin '*/data/MugenClimax/*' '*/data/common.snd' '*/chars/*.snd' '*/chars/*.def' '*/chars/*.cns' '*/chars/*.air' '*/stages/*.def' '*/stages/*.sff' '*/sound/TrainingField.mp3' assets/
  ffmpeg -y -loglevel error -i "$root/sound/TrainingField.mp3" -ar 24000 -ac 1 -f s16be v9/release/USRDIR/music2.pcm
  mkdir -p raw03
  ./roster < "$root/data/selectHD.def" | tee slots | python3 -B "$repo/ps3/assets.py" "$root" raw03
  python3 "$repo/ps3/compact.py" raw03 v9/release/USRDIR
  python3 -B "$repo/ps3/combat_assets.py" "$root" "$root" v9/release/USRDIR <slots
  python3 -B "$repo/ps3/hud.py" "$root" v9/release/USRDIR <slots
  python3 -B "$repo/ps3/camera_assets.py" "$root" v9/release/USRDIR <slots
  python3 -B "$repo/ps3/stage_tiles.py" "$root" "$root" v9/release/USRDIR <slots
  python3 -B "$repo/ps3/visuals.py" "$root" v9/release/USRDIR <slots
fi
for dep in zlib03:madler/zlib:51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf stb03:nothings/stb:21866938dc8288aec83f31bb02e655a0d3847cd7; do
  IFS=: read -r dir url rev <<<"$dep"
  if [[ ! -d $dir ]]; then git clone "https://github.com/$url" "$dir"; git -C "$dir" checkout "$rev"; fi
  test "$(git -C "$dir" rev-parse HEAD)" = "$rev"
done
cp -p zlib03/{adler32,crc32,inflate,inffast,inftrees,zutil,gzlib,gzread,gzclose}.c v9/source/
cp -p zlib03/*.h stb03/stb_image.h v9/include/
sample=PSL1GHT/samples
sed '/#include <cairo/d' "$sample/graphics/cairo/source/rsxutil.c" > v9/source/rsxutil.c
cp -p "$sample/graphics/cairo/include/rsxutil.h" v9/include/
cp -p "$repo/ps3/"{main,view,sound,menu,fight,jpeg}.c "$repo/ps3/"*.h v9/source/
sed 's/-O2/-O2 -DHAVE_UNISTD_H -DNO_GZCOMPRESS/;s/Pad Test - PSL1GHT/Battle Climax - Combate 0.9/;s/TEST0PAD1/NMBC00009/;s/:= -lio$/:= -lio -laudio -lm -lrsx -lgcm_sys -lsysutil -lrt -llv2/' "$sample/input/padtest/Makefile" >v9/Makefile
make -j4 -C v9
if [[ ${ELF_ONLY:-0} != 1 ]]; then make -C v9 pkg; fi
