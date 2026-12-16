"""Validate the separate Kyubi timeline and compare the unmodified body."""
from pathlib import Path
import gzip
import struct
import sys
from PIL import Image
import combat_assets

root,out=map(Path,sys.argv[1:])
folder=root/'chars/G6_Naruto_Kid_1_Tail'
_,reference=combat_assets.fighter(folder,folder)
assert reference==gzip.decompress((out/'p1.gz').read_bytes())
counts=struct.unpack_from('>19I',reference,4)
with gzip.open(out/'cloak.gz') as f:
    timelines=[]
    for count in counts:
        n=struct.unpack('>I',f.read(4))[0]
        assert n<=16 and (not count or n)
        timelines.append([struct.unpack('>7i',f.read(28)) for _ in range(n)])
    size=struct.unpack('>I',f.read(4))[0]
    pixels=f.read()
assert len(pixels)==size<=2000000
assert [r[5] for r in timelines[0]]==[8]*12
for seq in timelines:
    for off,w,h,x,y,t,add in seq:
        assert 0<=off and (off+w*h)*4<=size and 1<=t<=10000 and not add
        im=Image.frombytes('RGBA',(w,h),pixels[4*off:4*(off+w*h)])
        assert im.getbbox() and im.getchannel('A').getextrema()[0]==0
        for r,g,b,a in im.get_flattened_data() if hasattr(im,"get_flattened_data") else im.getdata():
            if a: assert r-g>32
print(sum(counts),'unchanged body frames and',sum(map(len,timelines)),'independent chakra frames')
