"""Verify installed PSL1GHT files and account for the RPCS3 progress warning."""
import hashlib
import struct
import sys
from pathlib import Path

pkg,source,installed=map(Path,sys.argv[1:])
with pkg.open('rb') as f:
    header=f.read(48)
assert header[:4]==b'\x7fPKG'
count,size,offset,data=struct.unpack_from('>IQQQ',header,20)
assert size==pkg.stat().st_size and offset+data<=size
paths=[p.relative_to(source) for p in source.rglob('*')]
assert len(paths)==count
content=overhead=verified=0
for path in paths:
    before,after=source/path,installed/path
    overhead+=32+((len(path.as_posix().encode())+15)//16)*16
    if before.is_dir():
        assert after.is_dir()
        continue
    n=after.stat().st_size
    content+=n
    overhead+=(-n)%16
    if path.as_posix()=='USRDIR/EBOOT.BIN':
        # pkg finalizes this file and aligns it differently from regular data.
        assert n==((before.stat().st_size-48+63)//64)*64+48
        original=before.read_bytes()
        assert original[:4]==b'SCE\0'
        assert after.read_bytes()==original+bytes(n-len(original)),path
        print('Verified EBOOT.BIN with',n-len(original),'bytes of zero padding')
    else:
        assert hashlib.sha256(before.read_bytes()).digest()==hashlib.sha256(after.read_bytes()).digest(),path
        verified+=1
assert content+overhead==data,(content,overhead,data)
print(count,'entries,',verified,'identical files,',content,'file bytes,',overhead,'metadata and padding')
