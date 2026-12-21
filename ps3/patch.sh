#!/usr/bin/env bash
# Small update over 0.39.8. Keep its four combat banks and both bonus stages.
set -euo pipefail
repo=$(cd "$(dirname "$0")/.." && pwd)
source "$repo/tools/env.sh"
cd /workspace/scratch
test -f v39/Makefile || { echo 'Build the 0.39 tree first (ELF_ONLY=1 bash ps3/build.sh --reuse)'; exit 1; }
grep -q 'NMBC00039' "$repo/ps3/paths.h"
work=$(mktemp -d "$PWD/patch39.XXXXXX")
mkdir "$work/p391"
cp -r v39/{source,include,Makefile} "$work/p391/"
cd "$work/p391"
cp "$repo"/ps3/{main,view,sound,menu,fight,jpeg}.c "$repo"/ps3/*.h source/
# Only APP_VER changes in PARAM.SFO. Preserve title, ID and XMB artwork.
sed '/name="APP_VER"/{n;s/01.00/01.09/;}' "$PS3DEV/bin/sfo.xml" > update.xml
mkdir -p release/USRDIR/pc399
cp -l /workspace/scratch/changes399/{profiles,retreat}.bin release/USRDIR/
cp -l /workspace/scratch/changes399/data/common1.cns release/USRDIR/pc399/
sed -i '/^static u32 \*depth_buffer;$/d' source/rsxutil.c
make -j4
make pkg ICON0="$repo/ps3/ICON0.PNG" SFOXML="$PWD/update.xml"
test "$(find build/pkg -type f -printf '%P\n' | LC_ALL=C sort)" = "$(printf 'ICON0.PNG\nPARAM.SFO\nUSRDIR/EBOOT.BIN\nUSRDIR/pc399/common1.cns\nUSRDIR/profiles.bin\nUSRDIR/retreat.bin')"
mv p391.gnpdrm.pkg /workspace/scratch/Patch-0.39.9.pkg
echo "$PWD" >/workspace/scratch/patchpath399
sha256sum /workspace/scratch/Patch-0.39.9.pkg
