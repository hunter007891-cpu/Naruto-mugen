"""Compare 0.13 AIR timing and contact boxes with the repaired exports."""
import gzip
import struct
import sys
from pathlib import Path

old,new=map(Path,sys.argv[1:])
frames=repairs=0
actors=set()
for path in old.glob('p[0-9]*.gz'):
    a,b=[gzip.decompress(p.read_bytes()) for p in (path,new/path.name)]
    assert a[:80]==b[:80],path
    end=80+276*sum(struct.unpack_from('>19I',a,4))
    for j in range(80,end,276):
        frames+=1
        if a[j:j+276]==b[j:j+276]: continue
        assert a[j+12:j+14]==b[j+12:j+14],(path,j,'time')
        assert a[j+16:j+276]==b[j+16:j+276],(path,j,'boxes')
        assert struct.unpack_from('>hh',a,j+4)==(1,1)
        offset,w,h=struct.unpack_from('>Ihh',b,j)
        assert any(b[end+offset+3:end+offset+4*w*h:4]),(path,j)
        actors.add(path.name)
        repairs+=1
assert (frames,repairs,len(actors))==(8612,39,20)
print(frames,'frames,',repairs,'repaired poses for',len(actors),'fighters')
