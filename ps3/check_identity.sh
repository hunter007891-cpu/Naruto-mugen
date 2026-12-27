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
files=['poses','retreat','tech393','cues393','tech3910','cues3910','tech3913','cues3913','tech3916','cues3916','tech3917','cues3917','tech3918','cues3918','tech3919','cues3919','tech3920','cues3920','tech3921','cues3921','impact3911','windows3912','guide','cancel']
sandbox=tmp/'substitutions'
sandbox.mkdir()
for name in files+['tech','cues']:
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
        # A newer sparse bank supersedes some older slots. Corrupt an
        # active record, otherwise the test never reads the changed bytes.
        def active(i):
            if name[:4] in ('tech','cues'):
                for later in files:
                    if later[:4]==name[:4] and int(later[4:])>int(name[4:]):
                        with (game/(later+'.bin')).open('rb') as g:
                            if read(g,i):return False
            return True
        dst,old=next(((i,r) for i,r in records if r and active(i)),(None,None))
        if dst is None:
            assert name in ("cues3918","cues3919") and all(not read(f,i) or not active(i) for i in range(134))
            print("all records superseded",name)
            continue
        src,other=next(((i,r) for i,r in records if r and r!=old),(None,None))
        if other is None:
            assert name.startswith(('cues','tech'))
            with (game/(name[:4]+'.bin')).open('rb') as g:other=read(g,0)
            assert other and other!=old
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
