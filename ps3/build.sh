#!/usr/bin/env bash
set -eo pipefail
repo=$(cd "$(dirname "$0")/.." && pwd)
source "$repo/tools/env.sh"
cd /workspace/scratch
mkdir -p v32/{source,include,release/USRDIR} assets
if [[ ${1:-} != --reuse ]]; then
  unrar-nonfree x -o+ -inul game.bin '*/data/win.mp3' '*/data/MENU.mp3' '*/data/select.mp3' '*/data/system.snd' '*/chars/*.sff' '*/data/systemHD.*' '*/data/selectHD.def' '*/data/MugenClimax/Main_Menu.sff' assets/
  root="assets/Naruto MUGEN Battle Climax (DirectX)"
  gcc -DROSTER_CLI "$repo/src/roster.c" -o roster
  unrar-nonfree x -o+ -inul game.bin '*/data/MugenClimax/*' '*/data/common.snd' '*/chars/*.snd' '*/chars/*.def' '*/chars/*.cmd' '*/chars/*.cns' '*/chars/*.air' '*/stages/*.def' '*/stages/*.sff' '*/sound/*.mp3' assets/
  ffmpeg -y -loglevel error -i "$root/sound/TrainingField.mp3" -ar 24000 -ac 1 -f s16be v32/release/USRDIR/music2.pcm
  mkdir -p raw03
  ./roster < "$root/data/selectHD.def" | tee slots | python3 -B "$repo/ps3/assets.py" "$root" raw03
  python3 "$repo/ps3/compact.py" raw03 v32/release/USRDIR
  python3 -B "$repo/ps3/combat_assets.py" "$root" "$root" v32/release/USRDIR <slots
  python3 -B "$repo/ps3/hud.py" "$root" v32/release/USRDIR <slots
  python3 -B "$repo/ps3/pack_audio.py" v32/release/USRDIR
  python3 -B "$repo/ps3/sparks.py" "$root" v32/release/USRDIR <slots
  python3 -B "$repo/ps3/projectiles.py" "$root" v32/release/USRDIR <slots >projectiles32.txt
  python3 -B "$repo/ps3/camera_assets.py" "$root" v32/release/USRDIR <slots
  python3 -B "$repo/ps3/stage_motion.py" "$root" v32/release/USRDIR <slots >motion32.txt
  python3 -B "$repo/ps3/stage_tiles.py" "$root" "$root" v32/release/USRDIR <slots
  python3 -B "$repo/ps3/visuals.py" "$root" v32/release/USRDIR <slots
  python3 -B "$repo/ps3/presentation.py" "$root" v32/release/USRDIR
  python3 -B "$repo/ps3/victory.py" "$root" v32/release/USRDIR <slots >victory32.txt
  python3 -B "$repo/ps3/entrances.py" "$root" v32/release/USRDIR <slots >entries32.txt
  python3 -B "$repo/ps3/tracks.py" "$root" v32/release/USRDIR <slots >music32.txt
  python3 -B "$repo/ps3/events.py" "$root" v32/release/USRDIR <slots >events32.txt
  python3 -B "$repo/ps3/awakening.py" "$root" v32/release/USRDIR
  python3 -B "$repo/ps3/charge.py" "$root" v32/release/USRDIR
  python3 -B "$repo/ps3/controllers.py" "$root" v32/release/USRDIR <slots >ai32.tsv
  python3 -B "$repo/ps3/mods.py" "$root" v32/release/USRDIR --chars-only
fi
python3 -B "$repo/ps3/contact_rules.py" v32/release/USRDIR
python3 -B "$repo/ps3/menu_pack.py" v32/release/USRDIR
for dep in zlib03:madler/zlib:51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf stb03:nothings/stb:21866938dc8288aec83f31bb02e655a0d3847cd7; do
  IFS=: read -r dir url rev <<<"$dep"
  if [[ ! -d $dir ]]; then git clone "https://github.com/$url" "$dir"; git -C "$dir" checkout "$rev"; fi
  test "$(git -C "$dir" rev-parse HEAD)" = "$rev"
done
cp -p zlib03/{adler32,uncompr,crc32,inflate,inffast,inftrees,zutil,gzlib,gzread,gzclose}.c v32/source/
cp -p zlib03/*.h stb03/stb_image.h stb03/stb_vorbis.c v32/include/
sample=PSL1GHT/samples
# Presentation uses 2D blits only, without a depth render target.
sed '/#include <cairo/d; /depth_buffer = (u32 \*) rsxMemalign/d; /rsxAddressToOffset (depth_buffer/d' "$sample/graphics/cairo/source/rsxutil.c" > v32/source/rsxutil.c
cp -p "$sample/graphics/cairo/include/rsxutil.h" v32/include/
cp -p "$repo/ps3/"{main,view,sound,menu,fight,jpeg}.c "$repo/ps3/"*.h v32/source/
sed 's/-O2/-O2 -DHAVE_UNISTD_H -DNO_GZCOMPRESS/;s/Pad Test - PSL1GHT/Mugen Battle Clímax/;s/TEST0PAD1/NMBC00032/;s/:= -lio$/:= -lio -laudio -lm -lrsx -lgcm_sys -lsysutil -lrt -llv2/' "$sample/input/padtest/Makefile" >v32/Makefile
make -j4 -C v32
# The SDK enumerator silently truncates entries beyond MAX_FILES.
entries=$(find v32/release -mindepth 1 | wc -l)
if (( entries+3 > 1024 )); then echo "PSL1GHT PKG entry limit exceeded" >&2; exit 1; fi
if [[ ${ELF_ONLY:-0} != 1 ]]; then make -C v32 ICON0="$repo/ps3/ICON0.PNG" pkg; fi
