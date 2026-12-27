"""Compile per-actor CNS audio and contact effects, independent of technique lifetime."""
import io, re, struct, sys, wave, zlib
from pathlib import Path
from multiprocessing import Pool
import numpy as np
from PIL import Image
from techniques import controls, definition, sources, field, fields, actions, time, pack, num
from assets import SFF
from hud import bank
from tech_timing import spawn_times, base_expressions
from form_rules import FORMS

MAX_DATA=3000000
HIT, GUARD=-1,-2

def trigger(h,clip):
    expr=h.get('trigger1','').replace(' ','')
    for name,key in [('movehit',HIT),('moveguarded',GUARD),('movecontact',0)]:
        if expr in (name,name+'=1'):
            return [key] if key else [HIT,GUARD]
    return [i for i in spawn_times(h,480,time,clip) if 0<=i<=480]

def samples(blob):
    with wave.open(io.BytesIO(blob)) as f:
        rate=f.getframerate()
        if f.getsampwidth() not in (1,2):return b''
        a=np.frombuffer(f.readframes(4*rate),'<i2' if f.getsampwidth()==2 else 'u1').astype(float)
        if f.getsampwidth()==1:a=(a-128)*256
        a=a.reshape(-1,f.getnchannels()).mean(axis=1)
        if not len(a):return b''
        return np.interp(np.arange(0,len(a),rate/16000),np.arange(len(a)),a).astype('>i2').tobytes()

def compile_actor(task, texture_scale=.65, random_states=(), extra_states=""):
    i,folder,ids,common=task
    files,d=definition(folder)
    def resource(k):return files[field(d,k).strip('"')]
    snd=bank(resource('sound'))
    air=actions(resource('anim'),True,first=True)
    sff=SFF(resource('sprite'))
    text=base_expressions(sources(folder)[1]+"\n"+extra_states,folder.name)
    chunks=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*(?:,[^\]\n]*)?\]',text)
    states={}
    for k,v in zip(chunks[1::2],chunks[2::2]):states.setdefault(int(k),v)
    data=bytearray()
    cache={};events={};fx=[];miss=0
    def add(state,tick,ref,default,choice=(0,0,0)):
        nonlocal miss
        match=re.fullmatch(r'([sf]?)\s*(\d+)\s*,\s*(\d+)',ref)
        if not match:return
        src=match[1] or default
        pair=int(match[2]),int(match[3])
        key=src,pair
        if key not in cache:
            blob=(snd if src=='s' else common).get(pair)
            if not blob:
                print(i,state,'missing SND',src,pair,file=sys.stderr)
                miss+=1
                return
            try:pcm=samples(blob)
            except (ValueError,wave.Error,EOFError):return
            if not pcm or len(data)+len(pcm)>MAX_DATA:
                miss+=1
                return
            cache[key]=len(data),len(pcm)//2
            data.extend(pcm)
        off,n=cache[key]
        events[state,tick,0,off,n,*choice]=src+str(pair[0])+','+str(pair[1])
    # Parent-triggered sounds in clone AI run when the parent uses the follow-up.
    for h in controls(states.get(15000,'')):
        if h.get('type')!='playsnd':continue
        match=re.fullmatch(r'parent,stateno=(\d+)&&parent,time=(\d+)',h.get('trigger1','').replace(' ',''))
        if match and int(match[1]) in ids and int(match[2])<=480:
            add(int(match[1]),int(match[2]),h.get('value',''),'s')
    for state in sorted(ids):
        if state not in states:continue
        body=states[state]
        clip=air.get(num(fields(body.split('[')[0]).get('anim'),state),[])
        first=True
        channel=0
        for h in controls(body):
            kind=h.get('type')
            if kind=='changeanim' and clip and h.get('value')==fields(body.split('[')[0]).get('anim'):
                # Loop from the authored element while the attacking helper is alive.
                cond=re.fullmatch(r'time>(\d+)&&timemod=(\d+),0&&helper\((\d+)\),stateno=\3',
                                  h.get('trigger1','').replace(' ',''))
                elem=num(h.get('elem'))
                if cond and 0<elem<=len(clip) and 0<int(cond[2])<=120:
                    at=sum(max(1,c[3]) for c in clip[:elem-1])
                    events[state,0,4,int(cond[3]),int(cond[2]),at,int(cond[1]),0]='loop'
            if kind=='hitdef' and first:
                first=False
                contact = re.fullmatch(r's(\d+),(\d+)\+random%([1-9])',h.get('hitsound','').replace(' ',''))
                if state in random_states and contact:
                    channel+=1
                    for j in range(int(contact[3])):
                        add(state,HIT,'s%s,%d'%(contact[1],int(contact[2])+j),'s',(channel,j,1000))
                else:
                    add(state,HIT,h.get('hitsound',''),'f')
                add(state,GUARD,h.get('guardsound',''),'f')
                shake=num(h.get('envshake.time'))
                if 0<shake<=60:events[state,HIT,2,shake,0,0,0,0]='shake'
                if h.get('numhits')=='0':events[state,HIT,3,0,0,0,0,0]='numhits=0'
            if kind not in ('playsnd','superpause','explod','envshake'):continue
            ticks=trigger(h,clip)
            if kind=='playsnd':
                for key in ('trigger2','trigger3','trigger4'):
                    if key in h:ticks+=trigger({'trigger1':h[key]},clip)
            for tick in set(ticks):
                gate=re.fullmatch(r'random<(\d+)',h.get('triggerall','').replace(' ',''))
                sample=re.fullmatch(r's(\d+),(\d+)(?:\+random%([1-9]))?',h.get('value','').replace(' ',''))
                if state in random_states and kind=='playsnd' and gate and sample:
                    channel+=1
                    for j in range(int(sample[3] or 1)):
                        add(state,tick,'s%s,%d'%(sample[1],int(sample[2])+j),'s',(channel,j,int(gate[1])))
                elif kind in ('playsnd','superpause'):
                    add(state,tick,h.get('value' if kind=='playsnd' else 'sound',''),'s' if kind=='playsnd' else 'f')
                elif kind=='envshake' and not h.get('triggerall'):
                    shake=num(h.get('time'))
                    if 0<shake<=60:events[state,tick,2,shake,0,0,0,0]='shake'
                elif kind=='explod' and tick<0 and h.get('postype','p1') in ('p1','p2'):
                    a=num(h.get('anim'),-1)
                    if a in air and 7000<=a<7100:fx.append((state,tick,a,h))
    # Record original AIR effects only when their contact predicate is true.
    pix={}
    blends={}
    for block in re.split(r'(?im)^\s*\[begin\s+action\s+',resource('anim').read_text('latin1'))[1:]:
        a=num(block.split(']')[0])
        if 7000<=a<7100 and a not in blends:
            modes=[]
            for line in block.splitlines()[1:]:
                row=line.partition(';')[0].strip().lower().replace(' ','').split(',')
                if not row[0].isdigit() or len(row)<5 or not num(row[4]):continue
                mode=row[6] if len(row)>6 else ''
                level=re.match(r'as(\d+)',mode)
                modes.append(min(256,int(level[1])) if level else 256 if mode.startswith('a') else 0)
            blends[a]=modes
    # Prioritize smaller authored scales, leaving space for multi-layer impacts.
    def size(row):
        try:return float(row[3].get('scale','1').split(',')[0])
        except ValueError:return 1.
    for state,tick,a,h in sorted(fx,key=size):
        try:
            dx,dy=map(int,h.get('pos','0,0').split(','))
            sx,sy=map(float,h.get('scale','1,1').split(','))
            if max(abs(dx),abs(dy))>2048 or not (0<sx<=4 and 0<sy<=4):continue
            # Reuse the same texture for different authored sizes. Store the
            # draw ratio, keeping positions in original world coordinates.
            ratio=max(1.,max(sx,sy)/texture_scale)
            sx,sy=round(sx/ratio,5),round(sy/ratio,5)
            key=a,sx,sy
            if key not in pix:
                if not 1<=len(air[a])<=32:continue
                off=(len(data)+3)&~3
                frames=[];images=bytearray();seen={}
                for j,((g,index),x,y,t,flip,*_) in enumerate(air[a]):
                    if g<0 or t<1 or t>120:raise ValueError
                    ident=g,index,flip
                    if ident not in seen:
                        im,u,v=sff.sprite((g,index))
                        w,b=round(im.width*sx),round(im.height*sy)
                        if not (0<w<=384 and 0<b<=384):raise ValueError
                        im=im.resize((w,b),Image.Resampling.LANCZOS)
                        if flip:im=im.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
                        seen[ident]=(off+28*len(air[a])+len(images),w,b,u,v)
                        images.extend(im.tobytes())
                    loc,w,b,u,v=seen[ident]
                    modes=blends.get(a,[])
                    frames.append(pack(loc,w,b,round((x-u)*sx*4),round((y-v)*sy*4),t,modes[j] if j<len(modes) else 0))
                if off+28*len(frames)+len(images)>MAX_DATA:continue
                data.extend(bytes(off-len(data)))
                pix[key]=off,len(frames)
                data.extend(b''.join(frames));data.extend(images)
            off,n=pix[key]
            flags=4*round(1000*ratio)+(h.get('postype')=='p2')+2*(h.get('facing')=='-1')
            events[state,tick,1,off,n,4*dx,4*dy,flags]='anim '+str(a)
        except (ValueError,KeyError,IndexError,OSError,StopIteration):continue
    assert len(data)<=MAX_DATA and len(events)<=2048
    rows=sorted(events)
    assert all(len(r)==8 for r in rows)
    raw=pack(len(rows))+b''.join(pack(*row) for row in rows)+data
    return zlib.compress(raw,4),[(r[0],r[1],events[r],r[4]) for r in rows],len(data),miss

def generate(root,out,tsv,slots):
    tasks=[]
    ids=[set() for _ in range(134+len(FORMS))]
    for row in tsv.read_text().splitlines():
        i,_,_,_,_,cost,states=row.split('\t')[:7]
        if cost.isdigit():ids[int(i)].update(map(int,states.split(',')))
    common=bank(root/'data/common.snd')
    for i,states in enumerate(ids):
        base=i if i<134 else FORMS[i-134][0]
        folder=root/'chars'/slots[base].split('\t')[1]
        states.update(n for n in struct.unpack_from(">13i",(out/f"m{base}.bin").read_bytes(),252) if n>0)
        tasks.append((i,folder,states,common))
    with Pool(3) as pool,(out/'cues.new').open('wb') as f:
        f.write(bytes(8*len(tasks)))
        for i,(blob,rows,size,miss) in enumerate(pool.imap(compile_actor,tasks)):
            pos=f.tell()
            f.seek(i*8);f.write(pack(pos,len(blob)));f.seek(pos);f.write(blob)
            for row in rows:print(i,*row,sep='\t')
            print(i,size,len(rows),miss,file=sys.stderr,flush=True)
    (out/'cues.new').replace(out/'cues.bin')

if __name__=='__main__':
    generate(*map(Path,sys.argv[1:]),sys.stdin.read().splitlines())
