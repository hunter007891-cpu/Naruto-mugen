"""Extract first literal hit and guard Explods per attack, sharing identical sprite pixels."""
import gzip
import re
import struct
import sys
from pathlib import Path
from PIL import Image
from assets import SFF
from motion import cns,fields

root,out=map(Path,sys.argv[1:])
atlas=bytearray()
offsets={}
records=[]
covered=set()
for i,line in enumerate(sys.stdin.read().splitlines()[:134]):
    folder=root/'chars'/line.split('\t')[1]
    meta=out/f'm{i}.bin'
    if not meta.exists(): continue
    actions=struct.unpack_from('>13i',meta.read_bytes(),63*4)
    _,states=cns(folder)
    sff=SFF(max(folder.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
    air=max(folder.glob('*.[aA][iI][rR]'),key=lambda p:p.stat().st_size).read_text('latin1')
    parts=re.split(r'(?im)^\s*\[begin\s+action\s+(\d+)\s*\]',air)
    animations=dict(zip(parts[1::2],parts[2::2]))
    for k,n in enumerate(actions*2):
        if not n: continue
        for ctrl in re.split(r'(?m)^\s*\[state\b',states[str(n)]):
            h=fields(ctrl)
            if h.get('type')!='explod': continue
            event='moveguarded' if k>=13 else 'movehit'
            triggers=[v.replace(' ','') for key,v in h.items() if re.fullmatch(r'trigger\d+',key)]
            if not any(t in (event,event+'=1','movecontact','movecontact=1') for t in triggers): continue
            a=h.get('anim','')
            if a not in animations or not (7000<=int(a)<7100 or a in ('6010','6016','11202')): continue
            try:
                x,y=map(int,h.get('pos','0,0').split(','))
                sx,sy=map(float,h.get('scale','1,1').split(','))
                frames=[]
                for row in animations[a].splitlines():
                    f=row.split(';')[0].lower().replace(' ','').split(',')
                    if not f[0].isdigit(): continue
                    g,j,dx,dy,t=map(int,f[:5])
                    if t<=0 or len(frames)>=16*7: raise ValueError
                    im,u,v=sff.sprite((g,j))
                    w,b=round(im.width*sx),round(im.height*sy)
                    if not 0<w<=384 or not 0<b<=384: raise ValueError
                    pixels=im.resize((w,b),Image.Resampling.LANCZOS).tobytes()
                    if pixels not in offsets:
                        offsets[pixels]=len(atlas)//4
                        atlas.extend(pixels)
                    mode=f[6] if len(f)>6 else ''
                    m=re.match('as(\\d+)',mode)
                    alpha=int(m[1]) if m else 256 if mode.startswith('a') else 0
                    frames.extend([offsets[pixels],w,b,round((dx-u)*sx*4),round((dy-v)*sy*4),t,alpha])
                if frames:
                    header=[i,k,int(h.get('postype')=='p2'),x*4,y*4,int(h.get('facing','1')),len(frames)//7]
                    records.append(header+frames)
                    covered.add(i)
                    break
            except (ValueError,KeyError,IndexError,OSError):
                continue
print(len(covered),len(records),len(atlas))
assert records and len(atlas)<=24000000
with gzip.open(out/'sparks.gz','wb') as fp:
    fp.write(struct.pack('>II',len(atlas),len(records)))
    for r in records: fp.write(struct.pack('>'+str(len(r))+'i',*r))
    fp.write(atlas)
