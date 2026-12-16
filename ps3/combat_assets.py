"""Export static arenas and big-endian AIR clips for the prototype."""
import gzip
import re
import struct
import sys
from pathlib import Path
from PIL import Image,ImageChops
from assets import SFF


def actions(path,include_empty=False):
    clips={}
    for part in re.split(r'(?im)^\s*\[\s*begin\s+action\s+',path.read_text('latin1'))[1:]:
        if not re.match(r'\d+',part): continue
        number=int(re.match(r'\d+',part)[0])
        frames=clips[number]=[]
        defaults={}
        boxes={}
        for line in part.splitlines():
            line=line.partition(';')[0].strip().lower()
            m=re.match(r'clsn([12])(default)?\s*:',line)
            if m:
                k=int(m[1])
                boxes[k]=[]
                if m[2]: defaults[k]=boxes[k]
            elif re.match(r'clsn[12]\s*\[',line):
                b=list(map(int,re.findall(r'-?\d+',line.partition('=')[2])))
                if len(b)==4: boxes.setdefault(int(line[4]),[]).append(b)
            elif re.match(r'-?\d+\s*,',line):
                f=line.split(',')
                try: g,i,x,y,t=map(int,f[:5])
                except ValueError: continue
                if g<0 and not include_empty and (t<1 or number not in (230,310,320,410,415,420,600,610,620,1704)): continue
                if t: frames.append(((g,i),x,y,t,'h' in (f+[''])[5],boxes.get(1,defaults.get(1,[])),boxes.get(2,defaults.get(2,[]))))
                boxes={}
    return clips


def fighter(folder,sprites):
    clips=actions(max(folder.glob('*.[aA][iI][rR]'),key=lambda p:p.stat().st_size))
    s=SFF(max(sprites.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
    from motion import motion
    movement,attacks=motion(sprites,clips)
    cache={}
    pixels=bytearray()
    records=[]
    counts=[]
    giant=not clips.get(0) and clips.get(3450)
    poses=((3450,),(3460,),(3465,),(3470,)) if giant else ((0,1,5),(20,21),(41,40),(130,120))
    for choices in (*poses,(attacks[0],),(attacks[1],),(5000,5010),(5110,5100),*((a,) for a in attacks[2:])):
        frames=[]
        for a in choices:
            for key,x,y,t,flip,attack,hurt in clips.get(a,[])[:36]:
                if key[0]<0:
                    if key not in cache:
                        cache[key]=(len(pixels),1,1,0,0)
                        pixels.extend(bytes(4))
                if key not in cache:
                    try: im,ax,ay=s.sprite(key)
                    except (ValueError,KeyError,OSError,IndexError): continue
                    bounds=im.getbbox()
                    if not bounds: continue
                    im=im.crop(bounds)
                    if im.width*im.height>800000 or len(pixels)+4*im.width*im.height>8000000: continue
                    cache[key]=(len(pixels),im.width,im.height,ax-bounds[0],ay-bounds[1])
                    pixels.extend(im.tobytes())
                off,w,h,ax,ay=cache[key]
                if not records and not frames: scale=max(1,min(5,round(180/h)))
                def rects(items):
                    if len(items)>16: raise ValueError('rectangle overflow')
                    return [v for l,t,r,b in (items+[[0]*4]*16)[:16]
                            for v in (min(l,r),min(t,b),max(l,r),max(t,b))]
                frames.append(struct.pack('>I8h128h',off,w,h,x+(ax-w if flip else -ax),y-ay,
                    min(120,t) if t>0 else 8,flip,len(attack),len(hurt),*rects(attack),*rects(hurt)))
                if t<0: break
            if frames: break
        if not records and not frames: raise ValueError('no idle')
        if len(counts)>=8 and a!=-1 and (len(frames)!=len(clips[a]) or not any(struct.unpack_from('>h',f,16)[0] for f in frames)):
            print('skipped incomplete move',folder.name,a)
            frames=[]
            meta=list(struct.unpack('>357i',movement))
            k=len(counts)-6
            meta[63+k]=0
            for slot in range(13):
                for button in range(3):
                    j=214+10*slot+button
                    if slot==k or abs(meta[j])==k+1: meta[j]=0
            for j in range(4):
                if j==k or abs(meta[194+j])==k+1: meta[194+j]=0
            movement=struct.pack('>357i',*meta)
        # Keep AIR timing and collision records. Replace only the visual fields
        # of empty elements, preferring the last pose within this action.
        visible=[j for j,f in enumerate(frames) if struct.unpack_from('>hh',f,4)!=(1,1)]
        for j,f in enumerate(frames):
            if j in visible: continue
            pose=frames[max((i for i in visible if i<j),default=visible[0])] if visible else records[0]
            frames[j]=pose[:12]+f[12:14]+pose[14:16]+f[16:]
            print('held pose',folder.name,a,j)
        counts.append(len(frames))
        records+=frames
    print(folder.name,counts,len(pixels))
    return movement,struct.pack('>20I',scale,*counts)+b''.join(records)+pixels


def arena(path):
    data=re.sub(';[^\n]*','',path.read_text('latin1').lower())
    def nums(section,name,default):
        m=re.search(r'(?m)^\s*'+name+r'\s*=([^\n]*)',section)
        return tuple(int(float(v)) for v in re.findall(r'-?\d+\.?\d*',m[1])) if m else default
    file=re.search(r'(?m)^\s*spr\s*=(.*)',data)[1].strip().strip('"').replace('\\','/').split('/')[-1]
    s=SFF(next(p for p in path.parent.iterdir() if p.name.lower()==file))
    w,h=nums(data,'localcoord',(320,240))[:2]
    floor=nums(data,'zoffset',(int(h*.85),))[0]
    info=data.split('[stageinfo]')[-1].split('[')[0]
    hires=nums(info,'hires',(0,))[0] and 'xscale' not in info
    im=Image.new('RGB',(w*2,h*2),(59,93,135))
    n=0
    for part in re.split(r'(?m)^\s*\[',data):
        if not part.startswith('bg') or re.search(r'trans\s*=\s*sub',part): continue
        key=nums(part,'spriteno',())
        if not key:
            a=nums(part,'actionno',())
            if not a: continue
            m=re.search(r'begin\s+action\s+'+str(a[0])+r'\s*\]\s*(\d+)\s*,\s*(\d+)',data)
            if not m: continue
            key=tuple(map(int,m.groups()))
        try: layer,x,y=s.sprite(key)
        except (ValueError,KeyError,IndexError,OSError): continue
        dx,dy=(nums(part,'start',())+(0,0))[:2]
        if hires:
            layer=layer.resize((max(1,layer.width//2),max(1,layer.height//2)),Image.Resampling.LANCZOS)
            x,y,dx,dy=x//2,y//2,dx//2,dy//2
        left=im.width//2+dx-x
        dy+=im.height//2-h//2
        if nums(part,'tile',(0,))[0]: left=left%layer.width-layer.width
        for px in range(left,im.width,layer.width):
            if re.search(r'trans\s*=\s*add',part):
                glow=Image.new('RGB',im.size)
                glow.paste(layer,(px,dy-y),layer)
                factor=nums(part,'alpha',(256,))[0]/256
                im=ImageChops.add(im,glow.point(lambda v:v*factor))
            else:
                im.paste(layer,(px,dy-y),layer)
            n+=1
            if not nums(part,'tile',(0,))[0]: break
    if not n: raise ValueError('empty arena')
    return im,w,h,floor


if __name__=='__main__':
    root,art,out=map(Path,sys.argv[1:])
    slots=[line.split('\t')[1] for line in sys.stdin.read().splitlines() if 'Hidden Leaf Village Reconstruction' not in line]
    assert len(slots)==164
    combo=SFF(art/'data/MugenClimax/VPHD_Combo.sff')
    with gzip.open(out/'combo.gz','wb') as f:
        for ch in '0123456789GH':
            im=combo.sprite((0,ord(ch)))[0]
            f.write(struct.pack('>I',im.width)+im.tobytes())
    for i,name in enumerate(slots[:134]):
        try: movement,raw=fighter(root/'chars'/name,art/'chars'/name)
        except Exception as e:
            print('FAIL',i,name,repr(e))
            continue
        (out/f'm{i}.bin').write_bytes(movement)
        (out/f'p{i}.gz').write_bytes(gzip.compress(raw,6,mtime=0))
