"""One indexed bank of AIR introductions, clone effects and Uzumaki Barrage."""
from combat_assets import actions, SFF
from pathlib import Path
import zlib,struct,sys

def pack(folder,slot):
    clips=actions(max(folder.glob('*.[aA][iI][rR]'),key=lambda p:p.stat().st_size))
    sprites=SFF(max(folder.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
    if folder.name=="Ashura_Otsutsuki": clips[190]=clips[13190]
    pixels=bytearray()
    frames=[]
    cache={}
    counts=[]
    intro=next((k for k in (190,191,192,193,194,195,13190) if clips.get(k)),0)
    if len(clips.get(intro,[]))<=1:
        intro=next((k for k in (191,192,193,194) if len(clips.get(k,[]))>1),intro)
    if intro==195: intro=0
    for n,k in enumerate((intro,1150,3100,3103,3111,3112,3113,1100)):
        start=len(frames)
        if n==7 and slot in (63,119): k=215 if slot==63 else 425
        if k and (not n or slot<2 or (n==7 and slot in (63,119))):
            for key,x,y,t,flip,attack,hurt in clips[k][:24] if k in clips else []:
                if key[0]<0: continue
                if key not in cache:
                    try: im,ax,ay=sprites.sprite(key)
                    except (ValueError,KeyError,OSError,IndexError):continue
                    b=im.getbbox()
                    if not b:continue
                    im=im.crop(b)
                    if im.width>240 or im.height>(320 if slot==119 else 230) or len(pixels)+im.width*im.height*4>1500000:continue
                    cache[key]=(len(pixels),im.width,im.height,ax-b[0],ay-b[1])
                    pixels.extend(im.tobytes())
                off,w,h,ax,ay=cache[key]
                boxes=[v for l,t1,r,b in (attack+[[0]*4]*16)[:16] for v in (min(l,r),min(t1,b),max(l,r),max(t1,b))]
                frames.append(struct.pack('>I8h64h128x',off,w,h,x+(ax-w if flip else -ax),y-ay,min(120 if n==7 else 16,t) if t>0 else 6,flip,min(16,len(attack)),0,*boxes))
                if t<0:break
        counts.append(len(frames)-start)
    print(slot,folder.name,intro,*counts)
    return zlib.compress(struct.pack('>8I',*counts)+b''.join(frames)+pixels,6)

root,out=map(Path,sys.argv[1:])
folders=[root/'chars'/s.split('\t')[1] for s in sys.stdin.read().splitlines()[:134]]
assert len(folders)==134
with (out/'entries.bin').open('wb') as bank:
    bank.write(bytes(134*8))
    for i,folder in enumerate(folders):
        blob=pack(folder,i)
        pos=bank.tell()
        bank.seek(i*8)
        bank.write(struct.pack('>II',pos,len(blob)))
        bank.seek(pos)
        bank.write(blob)
