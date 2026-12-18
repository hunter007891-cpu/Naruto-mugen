#!/usr/bin/env bash
set -eo pipefail
repo=$(cd "$(dirname "$0")/.." && pwd)
source "$repo/tools/env.sh"
cd /workspace/scratch
mkdir -p v36/{source,include,release/USRDIR} assets
if [[ ${1:-} != --reuse ]]; then
  unrar-nonfree x -o+ -inul game.bin '*/data/win.mp3' '*/data/MENU.mp3' '*/data/select.mp3' '*/data/system.snd' '*/chars/*.sff' '*/data/systemHD.*' '*/data/selectHD.def' '*/data/MugenClimax/Main_Menu.sff' assets/
  root="assets/Naruto MUGEN Battle Climax (DirectX)"
  gcc -DROSTER_CLI "$repo/src/roster.c" -o roster
  unrar-nonfree x -o+ -inul game.bin '*/data/MugenClimax/*' '*/data/common.snd' '*/chars/*.snd' '*/chars/*.def' '*/chars/*.cmd' '*/chars/*.cns' '*/chars/*.air' '*/chars/*.reb1' '*/stages/*.def' '*/stages/*.sff' '*/sound/*.mp3' assets/
  ffmpeg -y -loglevel error -i "$root/sound/TrainingField.mp3" -ar 24000 -ac 1 -f s16be v36/release/USRDIR/music2.pcm
  mkdir -p raw03
  ./roster < "$root/data/selectHD.def" | tee slots | python3 -B "$repo/ps3/assets.py" "$root" raw03
  python3 "$repo/ps3/compact.py" raw03 v36/release/USRDIR
  python3 -B "$repo/ps3/combat_assets.py" "$root" "$root" v36/release/USRDIR <slots
  python3 -B "$repo/ps3/hud.py" "$root" v36/release/USRDIR <slots
  python3 -B "$repo/ps3/pack_audio.py" v36/release/USRDIR
  python3 -B "$repo/ps3/sparks.py" "$root" v36/release/USRDIR <slots
  python3 -B "$repo/ps3/projectiles.py" "$root" v36/release/USRDIR <slots >projectiles36.txt
  python3 -B "$repo/ps3/camera_assets.py" "$root" v36/release/USRDIR <slots
  python3 -B "$repo/ps3/stage_motion.py" "$root" v36/release/USRDIR <slots >motion36.txt
  python3 -B "$repo/ps3/stage_tiles.py" "$root" "$root" v36/release/USRDIR <slots
  python3 -B "$repo/ps3/visuals.py" "$root" v36/release/USRDIR <slots
  python3 -B "$repo/ps3/presentation.py" "$root" v36/release/USRDIR
  python3 -B "$repo/ps3/victory.py" "$root" v36/release/USRDIR <slots >victory36.txt
  python3 -B "$repo/ps3/entrances.py" "$root" v36/release/USRDIR <slots >entries36.txt
  python3 -B "$repo/ps3/tracks.py" "$root" v36/release/USRDIR <slots >music36.txt
  python3 -B "$repo/ps3/events.py" "$root" v36/release/USRDIR <slots >events36.txt
  python3 -B "$repo/ps3/awakening.py" "$root" v36/release/USRDIR
  python3 -B "$repo/ps3/charge.py" "$root" v36/release/USRDIR
  python3 -B "$repo/ps3/controllers.py" "$root" v36/release/USRDIR <slots >ai36.tsv
  python3 -B "$repo/ps3/movement.py" "$root" v36/release/USRDIR <slots >poses36.tsv
  python3 -B "$repo/ps3/techniques.py" "$root" v36/release/USRDIR <slots >tech36.tsv
  python3 -B "$repo/ps3/cancels.py" "$root" tech36.tsv v36/release/USRDIR/cancel.bin <slots >cancel36.tsv
  python3 -B "$repo/ps3/mods.py" "$root" v36/release/USRDIR --chars-only
fi
python3 -B "$repo/ps3/contact_rules.py" v36/release/USRDIR
python3 -B "$repo/ps3/menu_pack.py" v36/release/USRDIR
for dep in zlib03:madler/zlib:51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf stb03:nothings/stb:21866938dc8288aec83f31bb02e655a0d3847cd7; do
  IFS=: read -r dir url rev <<<"$dep"
  if [[ ! -d $dir ]]; then git clone "https://github.com/$url" "$dir"; git -C "$dir" checkout "$rev"; fi
  test "$(git -C "$dir" rev-parse HEAD)" = "$rev"
done
cp -p zlib03/{adler32,uncompr,crc32,inflate,inffast,inftrees,zutil,gzlib,gzread,gzclose}.c v36/source/
cp -p zlib03/*.h stb03/stb_image.h stb03/stb_vorbis.c v36/include/
if [[ ! -f dr_mp3.h ]]; then
  curl -fsSL https://raw.githubusercontent.com/mackron/dr_libs/dfbebc36e7a17a0f9511798c1bd77d96f0e74413/dr_mp3.h -o dr_mp3.h
fi
echo 'bd539c0cafee96a73b6075607aa3caae375ca1eda7eeb8479b87b33b16212570  dr_mp3.h' | sha256sum -c -
cp dr_mp3.h v36/include/
sample=PSL1GHT/samples
# Presentation uses 2D blits only, without a depth render target.
sed '/#include <cairo/d; /depth_buffer = (u32 \*) rsxMemalign/d; /rsxAddressToOffset (depth_buffer/d' "$sample/graphics/cairo/source/rsxutil.c" > v36/source/rsxutil.c
cp -p "$sample/graphics/cairo/include/rsxutil.h" v36/include/
cp -p "$repo/ps3/"{main,view,sound,menu,fight,jpeg}.c "$repo/ps3/"*.h v36/source/
sed 's/-O2/-O2 -DHAVE_UNISTD_H -DNO_GZCOMPRESS/;s/Pad Test - PSL1GHT/Mugen Battle Clímax/;s/TEST0PAD1/NMBC00036/;s/:= -lio$/:= -lio -laudio -lm -lrsx -lgcm_sys -lsysutil -lrt -llv2/' "$sample/input/padtest/Makefile" >v36/Makefile
make -j4 -C v36
# The SDK enumerator silently truncates entries beyond MAX_FILES.
entries=$(find v36/release -mindepth 1 | wc -l)
if (( entries+3 > 1024 )); then echo "PSL1GHT PKG entry limit exceeded" >&2; exit 1; fi
if [[ ${ELF_ONLY:-0} != 1 ]]; then make -C v36 ICON0="$repo/ps3/ICON0.PNG" pkg; fi
