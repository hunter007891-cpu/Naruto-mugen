#!/usr/bin/env bash
# Build an incremental 01.22–01.26 -> 01.27 patch. BASE22 also produces a standalone PKG.
set -euo pipefail
repo=$(cd "$(dirname "$0")/.." && pwd)
source "$repo/tools/env.sh"
cd /workspace/scratch
test -f "${ENGINE:-$PWD/v39}/Makefile"
out=${OUT:-$PWD}
work=$(mktemp -d "$out/full39.XXXXXX")
mkdir "$work/p3927"
cp -r "${ENGINE:-$PWD/v39}"/{source,include,Makefile} "$work/p3927/"
cd "$work/p3927"
cp "$repo"/ps3/{main,view,sound,menu,fight,jpeg}.c "$repo"/ps3/*.h source/
sed '/name="APP_VER"/{n;s/01.00/01.27/;}' "$PS3DEV/bin/sfo.xml" > update.xml
mkdir release
cp -r "${BANKS:?directory from ride_tracks.py, wave_tracks.py and direction_tracks.py}" release/USRDIR
test ! -e release/USRDIR/EBOOT.BIN
(cd release/USRDIR && sha256sum --quiet --check "$repo/ps3/assets3926.sha256")
test "$(find release/USRDIR -type f | wc -l)" = "$(wc -l < "$repo/ps3/assets3926.sha256")"
sed -i '/-fstack-usage/!s/-O2 /-O2 -fstack-usage /' Makefile
sed -i '/^static u32 \*depth_buffer;$/d' source/rsxutil.c
make -j4
make pkg ICON0="$repo/ps3/ICON0.PNG" SFOXML="$PWD/update.xml"
test "$(find build/pkg -type f -printf '%P\n' | LC_ALL=C sort)" = "$( { printf '%s\n' ICON0.PNG PARAM.SFO USRDIR/EBOOT.BIN; find release/USRDIR -type f -printf 'USRDIR/%P\n'; } | LC_ALL=C sort -u)"
mv p3927.gnpdrm.pkg "$out/Patch-0.39.27.pkg"
echo "$PWD" >"$out/patchpath3927"
sha256sum "$out/Patch-0.39.27.pkg"

if [[ -n ${BASE22:-} ]]; then
    cp -a build/pkg build/delta
    # Restore only the listed resources. Do not include player files.
    (cd "$BASE22" && sha256sum --quiet -c "$repo/ps3/assets3922.sha256")
    while read -r hash file; do
        mkdir -p "build/pkg/USRDIR/$(dirname "$file")"
        cp "$BASE22/$file" "build/pkg/USRDIR/$file"
    done < "$repo/ps3/assets3922.sha256"
    pkg --contentid UP0001-NMBC00039_00-0000000000000000 "$PWD/build/pkg/" "$PWD/full.pkg" >/dev/null
    package_finalize "$PWD/full.pkg"
    mv full.pkg "$out/BattleClimax-0.39.27.pkg"
    sha256sum "$out/BattleClimax-0.39.27.pkg"
fi
