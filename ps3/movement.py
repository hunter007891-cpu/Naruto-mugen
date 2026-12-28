"""Small native-pixel AIR bank. One entry per base or alternate command profile."""
import re,struct,sys,zlib
from pathlib import Path
from combat_assets import actions,SFF
from cancels import definition,field
from form_rules import FORMS

# Keep order in sync with fight.h
ACTIONS=(10,11,12,40,41,42,43,44,47,100,500,501,20,110,7015,0)
def loop_points(text):
    loops={}
    for block in re.split(r'(?im)^\s*\[\s*begin\s+action\s+',text)[1:]:
        n=re.match(r'\d+',block)
        if not n:continue
        k=int(n[0])
        if k in loops:continue
        count=0
        for line in block.splitlines():
            line=line.split(';')[0].lower().strip()
            if line=='loopstart':break
            if re.match(r'-?\d+\s*,',line):count+=1
        else:count=0
        loops[k]=count
    return loops

def build(folder,idx,giant,costume=None,*,tracks=ACTIONS,log=True,capacity=1500000,exact=False):
    files,d=definition(folder)
    air=files[field(d,'anim').strip('"')]
    sprites=SFF(files[field(d,'sprite').strip('"')])
    vertical=set()
    clips=actions(air,first=True,vertical=vertical)
    loops=loop_points(air.read_text('latin1'))
    base={1:15000,12:15000,14:15000,54:15000,134:2000,138:10000}.get(idx,0)
    if folder.name=='Ashura_Otsutsuki':base=13000
    if folder.name in ('G6_Naruto_4_Tails','G6_Naruto_KCM2'):base=11000
    if costume:base=costume[1]
    atlas=bytearray()
    cache={}
    rows=[];lengths=[]
    for k in tracks:
        number=base+k
        if giant:number={20:3460,21:3461,41:3465}.get(k,-1)
        if k==7015 or (k==110 and number not in clips and not giant and not costume):number=k
        if not k and idx<134:number=-1
        if idx>=134 and number not in clips:number=k
        if exact:number=k  # already resolved by the controlling state, no fallback
        frames=clips.get(number,[])
        track=[]
        for key,x,y,t,flip,hit,hurt in frames[:32]:
            invert=(exact or k in (5200,5210)) and (number,len(track)) in vertical
            ident=key,invert
            if ident not in cache:
                try:im,ax,ay=sprites.sprite(key)
                except (KeyError,IndexError,ValueError,OSError):break
                bounds=im.getbbox()
                if not bounds:break
                im=im.crop(bounds)
                if invert:
                    from PIL import Image
                    im=im.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
                    ay=im.height-ay+2*bounds[1]
                if len(atlas)+4*im.width*im.height>capacity:break
                cache[ident]=len(atlas),im.width,im.height,ax-bounds[0],ay-bounds[1]
                atlas.extend(im.tobytes())
            off,w,h,ax,ay=cache[ident]
            boxes=[v for l,top,r,b in hurt[:16] for v in (min(l,r),min(top,b),max(l,r),max(top,b))]
            track.append(struct.pack('>I8h128x64h',off,w,h,x+(ax-w if flip else -ax),y-ay,
                         min(600,t) if t>0 else 1,int(flip),0,len(boxes)//4,*(boxes+[0]*(64-len(boxes)))))
            if t<0:break
        length=len(track)
        if length!=len(frames) and (not length or frames[length-1][3]>=0):length=0
        loop=loops.get(number,0)
        if length and frames[length-1][3]<0:loop=length-1
        lengths.extend((length,loop if loop<length else 0))
        rows.extend(track[:length])
    if log:print(idx,folder.name,*lengths[::2],sep='\t',flush=True)
    return zlib.compress(bytes(lengths)+b''.join(rows)+atlas,5)

if __name__=='__main__':
    root,out=map(Path,sys.argv[1:])
    names=[row.split('\t')[1] for row in sys.stdin.read().splitlines()[:134]]
    with (out/'poses.bin').open('wb') as bank:
        bank.write(bytes((134+len(FORMS))*8))
        for i,name in enumerate(names+[names[f[0]] for f in FORMS]):
            giant=i<134 and struct.unpack_from('>i',(out/f'm{i}.bin').read_bytes(),252)[0]==3430
            blob=build(root/'chars'/name,i,giant)
            pos=bank.tell();bank.seek(i*8);bank.write(struct.pack('>II',pos,len(blob)))
            bank.seek(pos);bank.write(blob)
