"""Export the stage area around the fight, not only its opening viewport."""
import re
import struct
import sys
from pathlib import Path
import numpy as np
from PIL import Image
from combat_assets import arena


def export(root,dest,slots):
    for i,line in enumerate(s for s in slots if s.startswith('S') and 'Reconstruction' not in s):
        path=root/line.split('\t')[1]
        text=re.sub(';[^\n]*','',path.read_text('latin1').lower())
        def field(name,default):
            m=re.search(r'(?m)^\s*'+name+r'\s*=\s*(-?[.\d]+)',text)
            return float(m[1]) if m else default
        im,w,h,floor=arena(path)
        # Restrict scrolling to contiguous source art around the opening camera.
        a=np.asarray(im)
        used=np.any(a!=(59,93,135),axis=2)
        cx=im.width//2
        cy=im.height//2
        rows=np.flatnonzero(used[:,cx-w//4:cx+w//4].mean(axis=1)>.85)
        top,bottom=int(rows[0]),int(rows[-1]+1)
        cols=np.flatnonzero(used[top:bottom].mean(axis=0)>.90)
        left,right=int(cols[0]),int(cols[-1]+1)
        if right-left<min(w,im.width) or not left<cx<right: left,right=0,im.width
        sx,sy=1280/w,720/h
        fy=round(floor*sy)
        # The viewport's ground line is anchored to the DEF zoffset.
        ground=max(360,min(666,fy))
        origin=cy-h//2+floor
        if origin>bottom or origin<top:
            origin=round(top+(bottom-top)*ground/720)
        hi=field('zoomin',1)
        lo=min(hi,field('zoomout',hi))
        values=[ground,round((left-cx)*sx),round((right-left)*sx),
                round((top-origin)*sy),round((bottom-top)*sy),
                round(1000*lo),round(1000*hi),min(0,round(field('boundleft',0)*sx)),
                max(0,round(field('boundright',0)*sx)),round(field('verticalfollow',0)*1000),
                round(field('floortension',0)*sy),round(field('tension',0)*sx),
                round(field('p1startx',-w/4)*sx),round(field('p2startx',w/4)*sx)]
        print(i,path.stem,*values)
        (dest/f'y{i}').write_bytes(struct.pack('>14i',*values))
        im.crop((left,top,right,bottom)).resize((1920,1080),Image.Resampling.LANCZOS).save(dest/f's{i}.jpg',quality=88)


if __name__=='__main__':
    export(Path(sys.argv[1]),Path(sys.argv[2]),sys.stdin.read().splitlines())
