"""The ground rings called by State 500 are AIR 7014, including linked frames."""
from combat_assets import SFF,actions
from pathlib import Path
from PIL import Image
import sys,struct,gzip

root,out=map(Path,sys.argv[1:])
folder=root/'chars/G6_Naruto_Kid'
s=SFF(next(folder.glob('*.[sS][fF][fF]')))
a=actions(next(folder.glob('*.[aA][iI][rR]')))
table=struct.unpack_from('<I',s.b,36)[0]
data=bytearray()
for key,*_ in a[7014]:
    # A later duplicate points to the original by index and has the same key.
    record=struct.unpack_from('<HHHHhhHBBIIHH',s.b,table+28*s.keys.index(key))
    s.index[key]=record[2:]
    im,x,y=s.sprite(key)
    data.extend(im.resize((160,24),Image.Resampling.LANCZOS).tobytes())
assert len(data)==5*160*24*4
(out/'ring.gz').write_bytes(gzip.compress(data,mtime=0))
