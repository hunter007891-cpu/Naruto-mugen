"""Sample moving BG layers in the same crop as the PS3 panorama."""
from combat_assets import arena
from stage_layers import export
from PIL import Image
from pathlib import Path
import gzip
import numpy as np
import struct
import sys

root,out=map(Path,sys.argv[1:])
for i,line in enumerate(l for l in sys.stdin if l.startswith('S') and 'Reconstruction' not in l):
    path=root/line.strip().split('\t')[1]
    ground,left,width,top,height,*_=struct.unpack('>14i',(out/f'y{i}').read_bytes())
    skip,layers=export(path)
    frames=[]
    for t in (0,6,12,18,24):
        im,w,h,floor=arena(path,t,skip)
        x=w+round(left*w/1280)
        y=h-h//2+floor+round(top*h/720)
        y=max(0,min(y,2*h-round(height*h/720)))
        region=im.crop((x,y,x+round(width*w/1280),y+round(height*h/720)))
        pixels=np.asarray(region.convert('L').resize((480,270)),dtype=np.int16)
        if not t:
            base=pixels
            if skip:
                region.resize((1920,1080),Image.Resampling.LANCZOS).save(out/f's{i}.jpg',quality=88)
        else:
            delta=np.clip(np.rint((pixels-base)/4)*4,-64,64).astype('i1')
            frames.append(delta.tobytes())
    data=b''.join(frames)
    print('layers',i,len(skip),len(layers),flush=True)
    data+=layers
    print(i,path.stem,len(gzip.compress(data,5)),sum(map(bool,data)),flush=True)
    (out/f'bg{i}.gz').write_bytes(gzip.compress(data,5,mtime=0))
