"""Export static arenas and big-endian AIR clips for the prototype."""
import gzip
import re
import struct
import sys
from pathlib import Path
from PIL import Image,ImageChops
from assets import SFF


def actions(path,include_empty=False,additive=None):
    clips={}
    for part in re.split(r'(?im)^\s*\[\s*begin\s+action\s+',path.read_text('latin1'))[1:]:
        if not re.match(r'\d+',part): continue
        number=int(re.match(r'\d+',part)[0])
        frames=[]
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
                if t and additive is not None and len(f)>6 and f[6].strip() in ('a','a1','as256d256'):
                    additive.add((number,g,i))
                if t: frames.append(((g,i),x,y,t,'h' in (f+[''])[5],boxes.get(1,defaults.get(1,[])),boxes.get(2,defaults.get(2,[]))))
                boxes={}
        if frames and (not clips.get(number) or number not in (0,3470)):
            clips[number]=frames
    return clips


def select_form(name,clips):
    if name=='Yagura':
        # AIR 210 reaches tick 8 after three frames. Helper 215 then grows
        # 40 local units forward. Its attack belongs to the coral alone.
        combined=clips[210][:3]
        for actor,coral in zip(clips[210][3:],clips[215]):
            boxes=[[l+40,t,r+40,b] for l,t,r,b in coral[5]]
            combined.append((*actor[:5],boxes,actor[6]))
        clips[215]=combined
    if name=='G6_Orochimaru' and clips.get(1):
        # The standing image in AIR 1 lacks Clsn2. AIR 310 uses the same
        # sprite and axis with an explicit body. Never copy its attack.
        idle=clips[1][0]
        body=next(f[6] for f in clips[310] if f[:3]==idle[:3] and f[4]==idle[4] and f[6])
        clips[0]=[(*idle[:5],[],body)]
    base={'G6_Minato_Jonin':15000,'G6_Naruto_Kid_1_Tail':15000,'G6_Sasuke_Kid_CS2':15000,
          'G6_Sasuke_Hebi_CS2':15000,'G6_Naruto_4_Tails':11000,
          'G6_Naruto_KCM2':11000,'Ashura_Otsutsuki':13000}.get(name)
    if base:
        for n in (0,20,21,41,130,1000,1110):
            variant=clips.get((15000 if base==11000 else base)+n)
            if variant: clips[{1000:5000,1110:5110}.get(n,n)]=variant
        for n in (200,210,215,220,230,300,310,320,400,410,415,420,600,610,620):
            aliases={'G6_Naruto_4_Tails':{220:400},'G6_Naruto_KCM2':{310:320},
                     'G6_Sasuke_Kid_CS2':{420:410,620:610},'G6_Sasuke_Hebi_CS2':{220:420}}
            variant=clips.get(base+aliases.get(name,{}).get(n,n),[])
            if any(f[5] for f in variant): clips[n]=variant



def cloak_rules(folder):
    # The child form stores its chakra separately in bound Explods.
    from motion import fields
    rules={0:(2001,0,-3,1.1,1.4),20:(2022,0,0,1.2,1.2),41:(2051,0,0,1.1,1.5)}
    for block in re.split(r'(?m)^\s*\[state\b',(folder/'IA.cns').read_text('latin1').lower()):
        h=fields(block)
        match=re.search(r'triggerall\s*=\s*anim\s*=\s*(\d+)',block)
        if not match or h.get('type')!='explod': continue
        n=int(match[1])
        if 15000<=n<16000: n-=15000
        try:
            x,y=map(int,h['pos'].split(','))
            sx,sy=map(float,h['scale'].split(','))
            rules[n]=(int(h['anim']),x,y,sx,sy)
        except (KeyError,ValueError): continue
    return rules


def export_cloak(folder,clips,source,attacks,path):
    # Keep the bound Explod on its own AIR clock, behind the untouched body.
    rules=cloak_rules(folder)
    data=bytearray()
    header=bytearray()
    cache={}
    for action in (0,20,41,130,*attacks[:2],5000,5110,*attacks[2:]):
        rule=rules.get(action%100000000,rules[0]) if action>=0 else None
        frames=clips[rule[0]] if rule else []
        assert len(frames)<=16
        header.extend(struct.pack('>I',len(frames)))
        for key,x,y,t,flip,*_ in frames:
            _,dx,dy,sx,sy=rule
            ident=(key,sx,sy,flip)
            if ident not in cache:
                im,u,v=source.sprite(key)
                im=im.resize((round(im.width*sx),round(im.height*sy)),Image.Resampling.NEAREST)
                # SFF additive art has a near-black matte. Recover coverage
                # from red chroma instead of adding its entire RGB rectangle.
                r,g,b,a=im.split()
                red=ImageChops.subtract(r,g)
                alpha=ImageChops.multiply(a,red.point(lambda c:max(0,min(255,2*(c-32)))))
                im.putalpha(alpha)
                bounds=alpha.getbbox()
                if not bounds: raise ValueError(('empty cloak',key))
                im=im.crop(bounds)
                left=bounds[0]-round(u*sx)
                if flip:
                    im=im.transpose(Image.Transpose.FLIP_LEFT)
                    left=-left-im.width
                cache[ident]=(len(data)//4,*im.size,left,bounds[1]-round(v*sy))
                data.extend(im.tobytes())
            off,w,h,l,top=cache[ident]
            header.extend(struct.pack('>7i',off,w,h,l+x+dx,top+y+dy,t if t>0 else 1,0))
    assert len(data)<=2000000
    path.write_bytes(gzip.compress(header+struct.pack('>I',len(data))+data,6,mtime=0))


def fighter(folder,sprites,out=None,serious=False):
    clips=actions(max(folder.glob('*.[aA][iI][rR]'),key=lambda p:p.stat().st_size))
    s=SFF(max(sprites.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
    from motion import motion
    select_form(folder.name,clips)
    if folder.name=="Ashura_Otsutsuki":
        for base in (0,20,21,41,130):
            if clips.get(13000+base): clips[base]=clips[13000+base]
        clips[300]=clips[310]
    # Helpers contribute attack boxes, never the owner's sprite or hurtbox.
    # Keep motion selection above this conversion so state 215 remains selectable.

    if serious:
        assert folder.name=='G6_Tobi'
        for n in (0,20,21,41,130):
            clips[n]=clips[15000+n]
        for n in (5000,5110):
            if clips.get(11000+n): clips[n]=clips[11000+n]
    movement,attacks=motion(sprites,clips,serious)
    # Bind the hand helper to the actor, keeping its own Clsn1 and the
    # fighter's Clsn2. Its axis is in local coordinates, before mirroring.
    composite={}
    if folder.name in ('G6_Naruto_Kid','G6_Naruto_Kid_1_Tail'):
        base=17000 if folder.name.endswith('Tail') else 1000
        orb=336 if base==17000 else 338
        pose=clips[base+1][0]
        ball=clips[orb][0]
        actor,ax,ay=s.sprite(pose[0])
        fx,bx,by=s.sprite(ball[0])
        size=48 if base==17000 else 26
        fx=fx.resize((size,size),Image.Resampling.LANCZOS)
        fx.putalpha(fx.convert("RGB").convert("L"))
        bx=by=size//2
        dx,dy=8,-30
        l,t=min(-ax,dx-bx),min(-ay,dy-by)
        r,b=max(actor.width-ax,dx-bx+fx.width),max(actor.height-ay,dy-by+fx.height)
        im=Image.new('RGBA',(r-l,b-t))
        im.alpha_composite(actor,(-ax-l,-ay-t))
        im.alpha_composite(fx,(dx-bx-l,dy-by-t))
        key=(990000,0)
        composite[key]=(im,-l,-t)
        boxes=[[x+dx,y+dy,u+dx,v+dy] for x,y,u,v in ball[5]]
        clips[base+50]=clips[base]+[(key,0,0,24,False,boxes,pose[6])]

    # Chomei has a low AIR strike alongside the high 3420. Both use HitDef 3430.
    if folder.name=="G6_Chomei": attacks[1]=3430
    if folder.name in ('Ashura_Otsutsuki','Kabuto'):
        ashura=folder.name=='Ashura_Otsutsuki'
        body=clips[420 if ashura else 210]
        layered=body[:2]
        for j,helper in enumerate(clips[425 if ashura else 215]):
            pose=body[2] if j<len(clips[425 if ashura else 215])-1 else body[-1]
            boxes=helper[5] if ashura else [[l+60,t,r+60,b] for l,t,r,b in helper[5]]
            layered.append((*pose[:3],helper[3],pose[4],boxes,pose[6]))
        clips[400 if ashura else 215]=layered
    if folder.name=='G6_Naruto_Kid_1_Tail' and out is not None:
        export_cloak(folder,clips,s,attacks,out/'cloak.gz')
    cache={}
    pixels=bytearray()
    records=[]
    counts=[]
    giant=struct.unpack_from('>i',movement,63*4)[0]==3430
    if giant:
        clips[5000]=clips.get(3450,[])
        clips[5110]=clips.get(3465,[])
        body=next((f[6] for f in clips.get(3470,[]) if f[6]),[])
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
                    try:
                        im,ax,ay=composite[key] if key in composite else s.sprite(key)
                    except (ValueError,KeyError,OSError,IndexError): continue
                    bounds=im.getbbox()
                    if not bounds: continue
                    im=im.crop(bounds)
                    if im.width*im.height>800000 or len(pixels)+4*im.width*im.height>20000000: continue
                    cache[key]=(len(pixels),im.width,im.height,ax-bounds[0],ay-bounds[1])
                    pixels.extend(im.tobytes())
                if giant and not hurt: hurt=body
                off,w,h,ax,ay=cache[key]
                if folder.name=="Chocho" and a==1000 and attack: y=ay-h+2
                if folder.name=='Mecha_Naruto' and a in (20,21):
                    # AIR hurt boxes already reach the ground. Correct only
                    # the image axis against the first standing frame.
                    idle_h,_,idle_y=struct.unpack_from('>3h',records[0],6)
                    y=ay+idle_y+idle_h-h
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
            print('skipped incomplete move',folder.name,a,len(frames),len(clips[a]))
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


def arena(path,tick=0):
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
            if tick:
                segment=data[m.start():].split('[',1)[0]
                frames=[tuple(map(int,row)) for row in re.findall(
                    r'(?m)^\s*(\d+)\s*,\s*(\d+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)\s*,\s*(\d+)',segment)]
                duration=sum(f[-1] for f in frames)
                age=tick%max(duration,1)
                for g,i,_,_,ticks in frames:
                    age-=ticks
                    if age<0:
                        key=(g,i)
                        break
        try: layer,x,y=s.sprite(key)
        except (ValueError,KeyError,IndexError,OSError): continue
        dx,dy=(nums(part,'start',())+(0,0))[:2]
        if tick:
            velocity=re.search(r'(?m)^\s*velocity\s*=\s*([-+.0-9]+)\s*,\s*([-+.0-9]+)',part)
            if velocity:
                dx+=round(tick*float(velocity[1]))
                dy+=round(tick*float(velocity[2]))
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
        try: movement,raw=fighter(root/'chars'/name,art/'chars'/name,out)
        except Exception as e:
            print('FAIL',i,name,repr(e))
            continue
        (out/f'm{i}.bin').write_bytes(movement)
        (out/f'p{i}.gz').write_bytes(gzip.compress(raw,6,mtime=0))
