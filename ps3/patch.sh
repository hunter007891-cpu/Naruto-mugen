#!/usr/bin/env bash
# Delta over 01.17. Sparse banks retain prior moves and add helper states.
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
sed '/name="APP_VER"/{n;s/01.00/01.18/;}' "$PS3DEV/bin/sfo.xml" > update.xml
mkdir -p release/USRDIR
cp "${BANKS:-/workspace/scratch/pc18/banks}"/{tech3918.bin,cues3918.bin,poses.bin,retreat.bin,entries.bin,p4.gz,p6.gz,p23.gz,p26.gz,p30.gz,p48.gz,p54.gz,p93.gz} release/USRDIR/
sed -i 's/-O2 /-O2 -fstack-usage /' Makefile
sed -i '/^static u32 \*depth_buffer;$/d' source/rsxutil.c
make -j4
make pkg ICON0="$repo/ps3/ICON0.PNG" SFOXML="$PWD/update.xml"
test "$(find build/pkg -type f -printf '%P\n' | LC_ALL=C sort)" = "$(printf 'ICON0.PNG\nPARAM.SFO\nUSRDIR/EBOOT.BIN\nUSRDIR/cues3918.bin\nUSRDIR/entries.bin\nUSRDIR/p23.gz\nUSRDIR/p26.gz\nUSRDIR/p30.gz\nUSRDIR/p4.gz\nUSRDIR/p48.gz\nUSRDIR/p54.gz\nUSRDIR/p6.gz\nUSRDIR/p93.gz\nUSRDIR/poses.bin\nUSRDIR/retreat.bin\nUSRDIR/tech3918.bin')"
mv p391.gnpdrm.pkg /workspace/scratch/Patch-0.39.18.pkg
echo "$PWD" >/workspace/scratch/patchpath3918
sha256sum /workspace/scratch/Patch-0.39.18.pkg
