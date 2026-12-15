import gzip
import sys
from pathlib import Path
from PIL import Image

src,out=map(Path,sys.argv[1:])
out.mkdir(parents=True,exist_ok=True)
for p in src.iterdir():
    if p.suffix not in ('.bin','.pcm'): continue
    data=p.read_bytes()
    if p.stem=='faces':
        n=374*636*4
        for i in range(len(data)//n):
            Image.frombytes('RGB',(374,636),data[i*n:i*n+n],'raw','XRGB').save(out/f'f{i}.jpg',quality=81)
    elif p.stem=='title':
        n=1280*720*4
        for i in range(13):
            (out/f't{i}.gz').write_bytes(gzip.compress(data[i*n:i*n+n],5,mtime=0))
    elif p.stem in ('motion','intro','reveal'):
        (out/p.name).write_bytes(gzip.compress(data,5,mtime=0))
    else:
        (out/p.name).write_bytes(data)
