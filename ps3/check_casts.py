"""Validate PS3 track ranges, per-player memory, projectile data and coverage."""
import gzip
from pathlib import Path
import struct
import sys
import zlib

out=Path(sys.argv[1])
headers=gzip.decompress((out/'casts.gz').read_bytes())
bank=(out/'casts.bin').read_bytes()
assert len(headers)==13524*134
shots=effects=covered=peak=0
for actor in range(134):
    data=headers[13524*actor:13524*(actor+1)]
    meta=struct.unpack_from('>18i',data)
    used={}
    tracks=[]
    for j in range(17):
        start=328+j*776
        delay,count=struct.unpack_from('>ii',data,start)
        assert 0<=delay and 0<=count<=24
        tracks.append(count)
        for k in range(count):
            off,w,h,x,y,t,add,flip=struct.unpack_from('>8i',data,start+8+k*32)
            assert off>=0 and 0<w<=384 and 0<h<=384 and 0<t<=1000
            assert add in (0,1) and flip in (0,1)
            n=struct.unpack_from('>I',bank,off)[0]
            assert n<=600000 and off+4+n<=len(bank)
            if off not in used:
                used[off]=len(zlib.decompress(bank[off+4:off+4+n]))
            assert used[off]==w*h*4
    assert sum(used.values())<=3600000
    peak=max(peak,sum(used.values()))
    if meta[0]:
        assert tracks[13] and tracks[14] and 0<meta[15]<=16
        assert 0<meta[3]<meta[16] and 0<=meta[2]<=9000
        shots+=1
    if 11<=actor<=21 and actor!=19: assert tracks[4]==19
    if actor==128: assert meta[:4]==(3432,34370,0,20)
    effects+=sum(bool(n) for n in tracks[:13])
    covered+=any(tracks[:13])
print(shots,'shots,',effects,'timed effects for',covered,'fighters, peak',peak)
