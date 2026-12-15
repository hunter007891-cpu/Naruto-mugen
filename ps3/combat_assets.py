"""Export static arenas and big-endian AIR clips for the prototype."""
import gzip
import re
import struct
import sys
from pathlib import Path
from PIL import Image,ImageChops
from assets import SFF


def actions(path):
    clips={}
    for part in re.split(r'(?im)^\s*\[\s*begin\s+action\s+',path.read_text('latin1'))[1:]:
        if not re.match(r'\d+',part): continue
        frames=clips[int(re.match(r'\d+',part)[0])]=[]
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
            elif re.match(r'\d+\s*,',line):
                f=line.split(',')
                try: g,i,x,y,t=map(int,f[:5])
                except ValueError: continue
                if t: frames.append(((g,i),x,y,t,'h' in (f+[''])[5],boxes.get(1,defaults.get(1,[])),boxes.get(2,defaults.get(2,[]))))
                boxes={}
    return clips


def fighter(folder,sprites):
    clips=actions(max(folder.glob('*.[aA][iI][rR]'),key=lambda p:p.stat().st_size))
    s=SFF(max(sprites.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
    cache={}
    pixels=bytearray()
    records=[]
    counts=[]
    for choices in ((0,1,5),(20,21),(41,40),(130,120),(200,201,230),(210,220,240),(5000,5010),(5110,5100)):
        frames=[]
        for a in choices:
            for key,x,y,t,flip,attack,hurt in clips.get(a,[])[:36]:
                if key not in cache:
                    try: im,ax,ay=s.sprite(key)
                    except (ValueError,KeyError,OSError,IndexError): continue
                    bounds=im.getbbox()
                    if not bounds: continue
                    im=im.crop(bounds)
                    if im.width*im.height>165000 or len(pixels)+4*im.width*im.height>7000000: continue
                    cache[key]=(len(pixels),im.width,im.height,ax-bounds[0],ay-bounds[1])
                    pixels.extend(im.tobytes())
                off,w,h,ax,ay=cache[key]
                if not records and not frames: scale=max(1,min(5,round(180/h)))
                def rects(items):
                    return [v for b in (items+[[0]*4]*6)[:6] for v in b]
                frames.append(struct.pack('>I8h48h',off,w,h,x+(ax-w if flip else -ax),y-ay,
                    min(120,t) if t>0 else 8,flip,min(6,len(attack)),min(6,len(hurt)),*rects(attack),*rects(hurt)))
                if t<0: break
            if frames: break
        if not records and not frames: raise ValueError('no idle')
        counts.append(len(frames))
        records+=frames
    print(folder.name,counts,len(pixels))
    return struct.pack('>9I',scale,*counts)+b''.join(records)+pixels


def arena(path):
    data=re.sub(';[^\n]*','',path.read_text('latin1').lower())
    def nums(section,name,default):
        m=re.search(r'(?m)^\s*'+name+r'\s*=([^\n]*)',section)
        return tuple(int(float(v)) for v in re.findall(r'-?\d+\.?\d*',m[1])) if m else default
    file=re.search(r'(?m)^\s*spr\s*=(.*)',data)[1].strip().strip('"').replace('\\','/').split('/')[-1]
    s=SFF(next(p for p in path.parent.iterdir() if p.name.lower()==file))
    w,h=nums(data,'localcoord',(320,240))[:2]
    floor=nums(data,'zoffset',(int(h*.85),))[0]
    im=Image.new('RGB',(w,h),(59,93,135))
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
        left=w//2+dx-x
        if nums(part,'tile',(0,))[0]: left=left%layer.width-layer.width
        for px in range(left,w,layer.width):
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
    if im.getpixel((w//2,h-1))==(59,93,135):
        im=im.crop((0,0,w,next((y+1 for y in range(h-1,0,-1) if im.getpixel((w//2,y))!=(59,93,135)),h)))
    return im.resize((1280,720)),max(360,min(690,round(floor*720/h)))


if __name__=='__main__':
    root,art,out=map(Path,sys.argv[1:])
    slots=[line.split('\t')[1] for line in sys.stdin.read().splitlines() if 'Hidden Leaf Village Reconstruction' not in line]
    assert len(slots)==164
    for i,name in enumerate(slots[:134]):
        try: raw=fighter(root/'chars'/name,art/'chars'/name)
        except Exception as e:
            print('FAIL',i,name,repr(e))
            continue
        (out/f'p{i}.gz').write_bytes(gzip.compress(raw,6,mtime=0))
    for i,name in enumerate(slots[135:]):
        try: im,y=arena(root/name)
        except Exception as e:
            print('STAGE',i,name,repr(e))
            continue
        im.save(out/f's{i}.jpg',quality=86)
        (out/f'y{i}').write_bytes(struct.pack('>I',y))
