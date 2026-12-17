"""Export literal CMD helper shots and timed Explods from original CNS/AIR/SFF."""
import gzip
import re
import struct
import sys
from pathlib import Path
from PIL import Image
from assets import SFF
from motion import cns,fields
from combat_assets import actions


def controls(body,kind):
    for part in re.split(r'(?m)^\s*\[state\b',body)[1:]:
        h=fields(part)
        if h.get('type')==kind: yield h


def pair(v):
    x,y=map(float,v.split(','))
    return x,y


def tick(trigger,frames):
    m=re.fullmatch(r'(time|animelem)\s*=\s*(\d+)',trigger)
    if not m: raise ValueError
    n=int(m[2])
    if m[1]=='time': return n
    if not 1<=n<=len(frames): raise ValueError
    return sum(max(1,f[3]) for f in frames[:n-1])


def export(folder,meta):
    _,states=cns(folder)
    air=max(folder.glob('*.[aA][iI][rR]'),key=lambda p:p.stat().st_size)
    additive=set()
    clips=actions(air,include_empty=True,additive=additive)
    if folder.name=='G6_Minato_Jonin': clips[1300]=clips[17300]
    sff=SFF(max(folder.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
    cmd=re.sub(';[^\n]*','',next(folder.glob('*.[cC][mM][dD]')).read_text('latin1').lower())
    data=bytearray()
    offsets={}
    tracks=[[] for _ in range(17)]
    shot=[0]*18
    def animation(*args):
        # Failed candidates must not consume atlas space for later effects.
        start=len(data)
        try: return encode(*args)
        except (KeyError,ValueError,IndexError,OSError):
            del data[start:]
            for ident in list(offsets):
                if offsets[ident]*4>=start: del offsets[ident]
            raise

    def encode(a,scale=(1,1),x=0,y=0,add=0,subset=None):
        frames=[]
        for key,dx,dy,t,flip,*_ in (clips[a] if subset is None else subset):
            if key[0]<0 or len(frames)>=24: raise ValueError
            im,u,v=sff.sprite(key)
            bounds=im.getbbox()
            if not bounds: raise ValueError
            im=im.crop(bounds)
            w,h=[round(d*r) for d,r in zip(im.size,scale)]
            if min(w,h)<1 or max(w,h)>384: raise ValueError
            ident=(key,w,h)
            if ident not in offsets:
                if len(data)+4*w*h>3600000: raise ValueError
                offsets[ident]=len(data)//4
                data.extend(im.resize((w,h),Image.Resampling.NEAREST).tobytes())
            px=round((bounds[0]-u)*scale[0])
            frames.append((offsets[ident],w,h,round(4*(x+dx+(-px-w if flip else px))),
                           round(4*(y+dy+(bounds[1]-v)*scale[1])),max(1,t),int(add or (a,*key) in additive),int(flip)))
        if not frames: raise ValueError
        return frames

    def effect(body,slot,delay=0):
        controls_list=list(controls(body,'explod'))
        # Chidori follows three hand positions. Fit the pulses in 24 records.
        ids=('9023','3180','3181','1030') if 'sasuke' in folder.name.lower() else ('9023',)
        pulses=[h for h in controls_list if h.get('anim') in ids and 'triggerall' not in h][:3]
        if len(pulses)==3:
            try:
                times=[tick(h['trigger1'],[]) for h in pulses]
                if times==[30,60,70]:
                    seq=[]
                    for h,duration in zip(pulses,(30,10,20)):
                        anim=int(h['anim'])
                        seq.extend(animation(anim,pair(h['scale']),*pair(h['pos']),1,(clips[anim][:2]*5 if anim==1030 else clips[anim])[:duration//3]))
                        for j in range(1,duration//3+1):
                            f=seq[-j]
                            seq[-j]=(*f[:5],3+(duration%3 if j==1 else 0),*f[6:])
                    tracks[slot]=(delay+30,seq)
                    return
            except (ValueError,KeyError,IndexError,OSError): pass
        for h in controls_list:
            if h.get('postype','p1')!='p1' or 'triggerall' in h: continue
            try:
                a=int(h['anim'])
                if a in (9999,9022) or (9000<=a<9100 and a!=9023): continue
                time=tick(h['trigger1'],clips.get(int(fields(body.split('[')[0]).get('anim','0')),[]))
                x,y=pair(h.get('pos','0,0'))
                if max(abs(x),abs(y))>160: continue
                frames=animation(a,pair(h.get('scale','1,1')),x,y,int(a in (7400,11825) or h.get('trans','').startswith('add')))
                tracks[slot]=(delay+time,frames)
                return
            except (KeyError,ValueError,IndexError,OSError): continue
    if folder.name=="Sasuke_BTM": effect(states["1000"],4)
    candidates=[]
    for part in re.split(r'(?m)^\s*\[state\b',cmd):
        h=fields(part)
        if h.get('type')!='changestate' or 'command' not in part: continue
        cost=re.search(r'\bpower\s*>=\s*(\d+)',part)
        if cost: candidates.append((int(cost[1]),h.get('value','')))
    if folder.name=='G6_Chomei': candidates.insert(0,(0,'3432'))
    for cost,n in sorted(set(candidates)):
        if shot[0]: break
        body=states.get(n,'')
        head=fields(body.split('[')[0])
        if head.get('type')!='s' or not n.isdigit(): continue
        for h in controls(body,'helper'):
            if h.get('postype','p1')!='p1' or h.get('facing','1')!='1': continue
            try:
                k=h['stateno']
                child=states[k]
                hit=next(controls(child,'hitdef'))
                damage=[int(v) for v in hit['damage'].split(',')]
                if not 0<damage[0]<=999: continue
                a=int(head['anim'])
                spawn=tick(h['trigger1'],clips[a])
                pos=pair(h.get('pos','0,0'))
                if not 0<spawn<200 or max(map(abs,pos))>150: continue
                ch=fields(child.split('[')[0])
                vx,vy=pair(ch.get('velset','0,0'))
                for vel in controls(child,'velset'):
                    if vel.get('trigger1','').replace(' ','') in ('1','time=0'):
                        vx=float(vel.get('x',vx));vy=float(vel.get('y',vy))
                if not 0<vx<=30 or abs(vy)>15: continue
                anim=int(ch['anim'])
                boxes=next(f[5] for f in clips[anim] if f[5])
                if len(boxes)>16: continue
                launch=hit.get('ground.velocity','0,0').split(',')
                pause=hit.get('pausetime','0,0').split(',')
                values=[int(n),int(k),cost,spawn,round(pos[0]*4),round(pos[1]*4),round(vx*4000),round(vy*4000),
                        damage[0],(damage+[0])[1],round(float(launch[0])*4000),round(float((launch+['0'])[1])*4000),
                        int(hit.get('ground.hittime',12)),int(pause[0]),int(pause[-1]),len(boxes)]
                cast=animation(a)
                if clips[anim][0][0][0]<0:
                    effect(child,14)
                    if not tracks[14]: continue
                else: tracks[14]=(0,animation(anim))
                tracks[13]=(0,cast)
                effect(body,16)
                effect(states.get('3438','') if k=='34370' else '',15)
                shot=values+[max(spawn+1,sum(f[5] for f in cast)),0]
                break
            except (ValueError,KeyError,StopIteration,IndexError,OSError): continue
    for j,n in enumerate(meta):
        if folder.name=='Yagura' and n==215:
            coral=[]
            for i in range(1,6):
                coral.extend(animation(215,(1,i/5),40,0,0,[(*clips[215][0][:3],1,*clips[215][0][4:])]))
            coral.extend(animation(215,(1,1),40,0,0,clips[215][1:]))
            tracks[j]=(8,coral)
        elif n and not tracks[j]: effect(states[str(n)],j)
    rects=[v*4 for rect in boxes for v in rect] if shot[0] else []
    header=shot+rects+[0]*(64-len(rects))
    for track in tracks:
        start,frames=track or (0,[])
        header.extend([start,len(frames)])
        for f in frames: header.extend(f)
        header.extend([0]*(8*(24-len(frames))))
    header.append(len(data))
    return struct.pack('>%di'%len(header),*header)+data,shot,sum(bool(t) for t in tracks[:13])


def write_bank(out,count):
    # Deduplicate identical frames across the roster, inflating only the two
    # current fighters on PS3. Each record holds a file offset and zlib size.
    import zlib
    bank=bytearray()
    headers=bytearray()
    cache={}
    for i in range(count):
        path=out/f'q{i}.gz'
        raw=gzip.decompress(path.read_bytes())
        head=bytearray(raw[:13524])
        for j in range(17):
            start=328+776*j
            for n in range(struct.unpack_from('>i',head,start+4)[0]):
                index=start+8+n*32
                off,w,h=struct.unpack_from('>iii',head,index)
                pixels=raw[13524+off*4:13524+(off+w*h)*4]
                if pixels not in cache:
                    compressed=zlib.compress(pixels,9)
                    cache[pixels]=len(bank)
                    bank.extend(struct.pack('>I',len(compressed))+compressed)
                struct.pack_into('>I',head,index,cache[pixels])
        headers.extend(head)
        path.unlink()
    (out/"casts.gz").write_bytes(gzip.compress(headers,mtime=0))
    (out/'casts.bin').write_bytes(bank)

if __name__=='__main__':
    root,out=map(Path,sys.argv[1:])
    for i,line in enumerate(sys.stdin.read().splitlines()[:134]):
        name=line.split('\t')[1]
        meta=struct.unpack_from('>13i',(out/f'm{i}.bin').read_bytes(),63*4)
        data,shot,fx=export(root/'chars'/name,meta)
        (out/f'q{i}.gz').write_bytes(gzip.compress(data,6,mtime=0))
        print(i,*shot[:4],fx,len(data),name,flush=True)
    write_bank(out,134)
