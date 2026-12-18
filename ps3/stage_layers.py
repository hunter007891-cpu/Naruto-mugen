"""Compile supported front layers separately from the rear panorama."""
import re
import struct
from PIL import Image
from assets import SFF

def numbers(part,name,default):
    m=re.search(r'(?m)^\s*'+re.escape(name)+r'\s*=([^\n]*)',part)
    if not m: return default
    return tuple(float(v.strip()) for v in m[1].split(','))

def animation(data,part):
    if 'actionno' not in part:
        g,i=numbers(part,'spriteno',())
        return [(int(g),int(i),0,0,1,'')],0
    num=int(numbers(part,'actionno',())[0])
    m=re.search(r'(?m)^\s*\[begin\s+action\s+'+str(num)+r'\s*\]',data)
    if not m: raise ValueError('action')
    frames=[]
    loop=0
    for row in data[m.end():].split('[',1)[0].splitlines():
        row=row.strip()
        if not row or row=='interpolate blend': continue
        if row=='loopstart':
            loop=len(frames)
            continue
        vals=[v.strip() for v in row.split(',')]
        g,i,x,y,t=map(int,vals[:5])
        if not (0<t<=32767) or g<0 or (len(vals)>5 and vals[5]): raise ValueError('frame')
        if any(v and float(v)!=n for v,n in zip(vals[7:],(1,1,0))): raise ValueError('scale')
        frames.append((g,i,x,y,t,vals[6] if len(vals)>6 else ''))
    if not 0<=loop<len(frames)<=64: raise ValueError('loop')
    return frames,loop

def export(path):
    data=re.sub(';[^\n]*','',path.read_text('latin1').lower())
    parts=re.split(r'(?m)^\s*\[',data)
    bg=[j for j,p in enumerate(parts) if p.startswith('bg') and ('spriteno' in p or 'actionno' in p)]
    if len(bg)<2: return set(),b''
    w,h=numbers(data,'localcoord',(320,240))[:2]
    floor=numbers(data,'zoffset',(int(h*.85),))[0]
    info=data.split('[stageinfo]')[-1].split('[')[0]
    div=2 if numbers(info,'hires',(0,))[0] and 'xscale' not in info else 1
    sx,sy=1280/w/div,720/h/div
    filename=re.search(r'(?m)^\s*spr\s*=(.*)',data)[1].strip().strip('"').replace('\\','/').split('/')[-1]
    sff=SFF(next(p for p in path.parent.iterdir() if p.name.lower()==filename))
    skip=set()
    layers=[]
    pixels=bytearray()
    indices={}
    # Remove a contiguous suffix only. Do not move a rear layer in front of a static one.
    for j in reversed(bg[1:]):
        p=parts[j]
        if not re.search(r'(?m)^\s*layerno\s*=\s*1\s*$',p) or len(layers)>=8: break
        checkpoint=len(pixels)
        try:
            if re.search('positionlink|parallax|scale(start|delta)',p): break
            dx,dy=numbers(p,'start',(0,0))
            vx,vy=numbers(p,'velocity',(0,0))
            tx,ty=numbers(p,'tile',(0,0))
            if tx not in (0,1) or ty not in (0,1): break
            gx,gy=numbers(p,'tilespacing',(0,0))
            deltaX,deltaY=numbers(p,'delta',(1,1))
            curve=[]
            for axis,scale in [('x',sx),('y',sy)]:
                a,b,c=numbers(p,'sin.'+axis,(0,0,0))
                curve.extend([round(a*scale),round(b),round(c)])
            frames,loop=animation(data,p)
            trans=re.search(r'(?m)^\s*trans\s*=\s*(\w+)',p)
            mode=trans[1] if trans else 'none'
            if mode not in ('none','add','addalpha'): break
            alpha,dest=numbers(p,'alpha',(256,256 if mode!='none' else 0))
            if dest not in (0,256): break
            layer=[len(frames),loop,round(vx*sx*1000),round(vy*sy*1000),
                   round(deltaX*1000),round(deltaY*1000),*curve,int('interpolate blend' in data and 'actionno' in p)]
            for g,i,x,y,t,blend in frames:
                strength,add=int(alpha),int(dest==256)
                if blend:
                    m=re.fullmatch('as(\\d+)d256',blend)
                    if not m and blend not in ('a','a1'): raise ValueError('blend')
                    strength,add=int(m[1]) if m else 256,1
                if (g,i) not in indices:
                    im,ax,ay=sff.sprite((g,i))
                    im=im.convert('RGBA')
                    rw,rh=round(im.width*sx),round(im.height*sy)
                    tw,th=max(1,round(rw*.25)),max(1,round(rh*.25))
                    if tw*th>524288 or len(pixels)+tw*th*4>2097152: raise ValueError('size')
                    indices[g,i]=(len(pixels)//4,ax,ay,rw,rh,tw,th)
                    red,green,blue,a=im.resize((tw,th),Image.Resampling.LANCZOS).split()
                    pixels.extend(Image.merge('RGBA',(a,red,green,blue)).tobytes())
                offset,ax,ay,rw,rh,tw,th=indices[g,i]
                layer.extend([t,offset,tw,th,rw,rh,round((dx+x-ax)*sx),round((dy+y-ay)*sy-floor*720/h),
                              rw+round(gx*sx) if tx else 0,rh+round(gy*sy) if ty else 0,strength,add])
            if any(abs(v)>1000000 for v in layer): raise ValueError('bounds')
            layers.insert(0,struct.pack('>'+str(len(layer))+'i',*layer))
            skip.add(j)
        except (ValueError,IndexError,KeyError,OSError) as err:
            print('Panorama',path.stem,j,err)
            del pixels[checkpoint:]
            break
    if not layers: return set(),b''
    return skip,struct.pack('>3I',0x42473131,len(layers),len(pixels)//4)+b''.join(layers)+pixels
