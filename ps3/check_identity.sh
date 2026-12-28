#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
game=$(realpath "${1:?installed USRDIR}")
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
gcc -DROOT='"./"' -O1 -Wall -std=c11 -fsanitize=undefined -fno-sanitize-recover=undefined ps3/test_identity.c ps3/menu.c -lz -o "$tmp/check"
(cd "$game"; "$tmp/check")
# Keep the installed files read-only. Only the substituted slot exists in
# the temporary file. The other tables point to the real installation.
python3 -B - "$game" "$tmp" <<'PY'
import struct, subprocess, sys, zlib
from pathlib import Path

game,tmp=map(Path,sys.argv[1:])
files=['poses','recovery3929','timing3931','steps3926','retreat','tech','cues','tech3923','cues3923','tech3925','impact3911','windows3912','guide','cancel']
sandbox=tmp/'substitutions'
sandbox.mkdir()
for name in files:
    (sandbox/(name+'.bin')).symlink_to(game/(name+'.bin'))
for name in files:
    path=sandbox/(name+'.bin')
    width={'guide':1344,'cancel':640,'retreat':12}.get(name,8)
    fixed=name in ('guide','cancel')
    def read(f,i):
        f.seek(width*i)
        rec=f.read(width)
        if fixed:
            return rec
        offset,size=struct.unpack('>II',rec[:8])
        f.seek(offset)
        return f.read(size)
    with path.open('rb') as f:
        records=((i,read(f,i)) for i in range(134))
        dst,old=next((i,r) for i,r in records if r)
        if name.endswith(("3923","3925")):
            assert dst==(82 if name.endswith("3925") else 47)
            with (game/(name[:4]+'.bin')).open('rb') as backup:
                other=read(backup,0)
        else:
            src,other=next((i,r) for i,r in records if r and r!=old)
    path.unlink()
    with path.open('xb') as f:
        f.seek(width*dst)
        if fixed:
            f.write(other)
        else:
            zlib.decompress(other)
            at=width*139
            f.write(struct.pack('>II',at,len(other)))
            if width==12:
                f.write(struct.pack('>I',zlib.crc32(other)))
            f.seek(at)
            f.write(other)
    subprocess.run([tmp/'check',str(dst),name],cwd=sandbox,check=True)
    path.unlink()
    path.symlink_to(game/path.name)
PY
