"""Store each distinct PCM clip once and reference byte offsets per actor."""
import gzip
import struct
import sys
from pathlib import Path

root=Path(sys.argv[1])
bank=bytearray()
offsets={}
for path in sorted(root.glob('a[0-9]*.gz')):
    with gzip.open(path) as src:
        data=bytearray(src.read(292*14*4))
        for i in range(13):
            data.extend(src.read(4))
            for j in range(3):
                n=struct.unpack('>I',src.read(4))[0]
                clip=src.read(2*n)
                assert n<=8000 and len(clip)==2*n
                if clip not in offsets:
                    offsets[clip]=len(bank)
                    bank.extend(clip)
                data.extend(struct.pack('>II',n,offsets[clip]))
        assert not src.read()
    path.write_bytes(gzip.compress(data,mtime=0))
(root/'voices.pcm').write_bytes(bank)
print(len(offsets),len(bank))
