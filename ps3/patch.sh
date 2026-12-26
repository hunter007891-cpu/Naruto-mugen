#!/usr/bin/env bash
# Delta over 01.15. Sparse banks retain prior moves and add landing states.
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
sed '/name="APP_VER"/{n;s/01.00/01.16/;}' "$PS3DEV/bin/sfo.xml" > update.xml
mkdir -p release/USRDIR
cp "${BANKS:-/workspace/scratch/pc16/banks}"/{tech3916.bin,cues3916.bin,guide.bin} release/USRDIR/
sed -i 's/-O2 /-O2 -fstack-usage /' Makefile
sed -i '/^static u32 \*depth_buffer;$/d' source/rsxutil.c
make -j4
make pkg ICON0="$repo/ps3/ICON0.PNG" SFOXML="$PWD/update.xml"
test "$(find build/pkg -type f -printf '%P\n' | LC_ALL=C sort)" = "$(printf 'ICON0.PNG\nPARAM.SFO\nUSRDIR/EBOOT.BIN\nUSRDIR/cues3916.bin\nUSRDIR/guide.bin\nUSRDIR/tech3916.bin')"
mv p391.gnpdrm.pkg /workspace/scratch/Patch-0.39.16.pkg
echo "$PWD" >/workspace/scratch/patchpath3916
sha256sum /workspace/scratch/Patch-0.39.16.pkg
