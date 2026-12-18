"""Index playable command paths, preserving source state IDs and AIR timing."""
import re, struct, zlib, sys
from pathlib import Path
from PIL import Image
from tech_timing import MAX_PARTS, spawn_times, coordinate, fall_time, super_pause, dynamic_damage
from io import StringIO
from combat_assets import actions
from motion import fields, impact, hit_values, reaction
from assets import SFF
from hud import bank,pcm
from cancels import definition,field,sources

def num(v,d=0):
    try: return int(v)
    except (TypeError,ValueError): return d

def speed(v):
    try: return int(max(-100,min(100,float(v)))*4000)
    except (TypeError,ValueError): return 0

def pair(v):
    items=v.split(',')
    return num(items[0]),num(items[1]) if len(items)>1 else 0

def pack(*v): return struct.pack('>'+str(len(v))+'i',*v)

def controls(body):
    return [fields(b) for b in re.split(r'(?m)^\s*\[state\b',body)[1:]]

def time(v,clip):
    if v in ('1','!time'):return 0
    if m:=re.fullmatch(r'time\s*>=\s*(\d+)',v):return int(m[1])
    m=re.fullmatch(r'(time|animelem)\s*=\s*(\d+)',v)
    if not m:return None
    if m[1]=='time':return int(m[2])
    return sum(max(1,row[3]) for row in clip[:int(m[2])-1])

def command_list(folder,is_giant=False):
    cmd,linked=sources(folder)
    names={}
    for block in re.split(r'(?m)^\s*\[command\]',cmd)[1:]:
        h=fields(block.split('[')[0]); seq=re.sub(r'[\s~$/]','',h.get('command',''))
        m=re.fullmatch(r'd,d([fb]),\1,([abc])',seq) or re.fullmatch(r'd,([fb]),([abc])',seq)
        if m:names[h.get('name','').strip('"')]=(1 if m[1]=='f' else 4)+'abc'.index(m[2])
    # Giants route their actual player inputs through a negative CNS state.
    # Some also carry unrelated template commands in their CMD.
    giant=[b for b in re.split(r'(?m)^\s*\[state\b',linked)[1:]
           if re.search(r'stateno\s*=\s*3401\b',b) and re.search(r'command\s*=\s*"',b)]
    blocks=giant if is_giant and any(re.search(r'value\s*=\s*3430\b',b) for b in giant) else re.split(r'(?m)^\s*\[state\b',cmd)[1:]
    for block in blocks:
        h=fields(block)
        if h.get('type')!='changestate':continue
        n=num(h.get('value')); c=re.search(r'\bpower\s*>=\s*(\d+)',block)
        if not n or not c:continue
        label=block.split(']')[0].partition(',')[2].strip()
        buttons=re.findall(r'command\s*=\s*"([^"]+)"',block)
        key=next((names[name] for name in buttons if name in names),0)
        if 'holddown' in buttons:
            key=next((7+'abc'.index(name) for name in buttons if name in ('a','b','c')),0)
        if not key:continue
        # Positive form flags cannot be assumed true in the initial form.
        flags=re.findall(r'var\s*\(\s*(2|5|59)\s*\)\s*=\s*(\d+)',block)
        transformed=folder.name in ('G6_Naruto_Kid_1_Tail','G6_Sasuke_Kid_CS2','G6_Sasuke_Hebi_CS2','G6_Minato_Jonin','G6_Obito_Rikudou')
        if folder.name=='Hagoromo_Otsutsuki' and re.search(r'var\((?:1|4|6)\)\s*=\s*1',block):continue
        if any(int(v)!=int(transformed and k=='2') for k,v in flags):continue
        if re.search(r'statetype\s*=\s*a\b',block):continue
        yield n,int(c[1]),key,label

def compile_book(folder,report,index,side=112,is_giant=False):
    dest,report=report,StringIO()
    overflow=False
    files,definition_text=definition(folder)
    def resource(key):
        return files[field(definition_text,key).strip('"')]
    _,text=sources(folder)
    # Select the startup form for literal conditional sprite and damage selectors.
    from tech_timing import base_expressions
    text=base_expressions(text,folder.name)

    sections=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*(?:,[^\]\n]*)?\]',text)
    states={}
    for state,body in zip(sections[1::2],sections[2::2]):
        states.setdefault(state,body)
    flags={}
    clips=actions(resource('anim'),True,blend_flags=flags)
    sff=SFF(resource('sprite'))
    snd=bank(resource('sound'))
    # One stream per fighter. Identical sprites and audio are stored once.
    data=bytearray()
    cache={}
    moves=[]
    used=set()
    def sprite(key,scale,flip):
        ident=key,scale
        if ident in cache:return cache[ident]
        if key[0]<0:return (0,1,1,0,0,1000)
        im,x,y=sff.sprite(key)
        bounds=im.getbbox()
        if not bounds:return (0,1,1,0,0,1000)
        im=im.crop(bounds)
        x-=bounds[0];y-=bounds[1]
        # Keep original coordinates for CLSN. Only resample large textures.
        factor=min(scale,side/max(im.size))
        if factor<=0:raise ValueError
        w,h=[max(1,round(v*factor)) for v in im.size]
        if im.size!=(w,h):im=im.resize((w,h),Image.Resampling.LANCZOS)
        rec=len(data),w,h,round(x*scale),round(y*scale),round(1000*scale/factor)
        if rec[-1]>64000:raise ValueError
        data.extend(im.tobytes());cache[ident]=rec
        return rec
    animations={}
    def pictures(anim,scale,attack):
        sig=anim,scale,attack
        if sig in animations:return animations[sig]
        frames=clips[anim]
        if not frames or len(frames)>256:raise ValueError
        rows=[]
        for j,(key,x,y,t,flip,hit,hurt) in enumerate(frames):
            off,w,h,ax,ay,ratio=sprite(key,scale,flip)
            boxes=hit if attack else []
            if len(boxes)>16 or len(hurt)>64:raise ValueError
            rows.append(pack(off,w,h,round(x*scale)+(ax-round(w*ratio/1000) if flip else -ax),
                         round(y*scale)-ay,ratio,int(flip)|flags.get((anim,j),0),min(600,t) if t>0 else 1,len(boxes),len(hurt))+
                         b''.join(pack(*b) for b in boxes+hurt))
        pos=len(data);data.extend(b''.join(rows))
        animations[sig]=pos,len(rows)
        return animations[sig]
    def sound(v):
        m=re.fullmatch(r's\s*(\d+)\s*,\s*(\d+)',v)
        if not m:return (0,0)
        pair=tuple(map(int,m.groups()))
        if pair not in snd:return (0,0)
        if pair not in cache:
            try: wave=pcm(snd[pair])
            except Exception:return (0,0)
            cache[pair]=(len(data),len(wave)//2);data.extend(wave)
        return cache[pair]
    def visit(n,start,kind,x,y,scale,depth,seen,rx=0,ry=0):
        if n in seen or depth>5 or len(tracks)>=MAX_PARTS or start>480 or n not in states:return
        if not n.isdigit() or int(n)>2147483647 or max(abs(x),abs(y))>10000:return
        body=states[n]
        head=fields(body.split('[')[0])
        anim=num(head.get('anim'),-1)
        clip=clips.get(anim,[])
        if not clip:return
        ctrls=controls(body)
        hit=next((c for c in ctrls if c.get('type')=='hitdef'),None)
        vals=hit_values(body,False) if hit else (0,0,0,0)
        delta=0
        if hit and not vals[0]:
            dmg,guard,delta=dynamic_damage(hit.get('damage',''))
            vals=dmg,guard,*vals[2:]
        if vals[0]:
            push=impact(body)[0];lift=reaction(body,0)[2]
        else:push=lift=0
        gate=hit.get('trigger1','') if hit else ''
        period=re.fullmatch(r'timemod\s*=\s*(\d+),\s*0',gate)
        active=time(gate,clip) or 0
        targetPause=vals[2]
        hitmask=0
        if hit:
            pauses=hit.get('pausetime','').split(',')
            if len(pauses)>1:targetPause=min(90,max(0,num(pauses[1],vals[2])))
            if '||' in gate and all(re.fullmatch(r'animelem\s*=\s*\d+',v.strip()) for v in gate.split('||')):
                for el in re.findall(r'animelem\s*=\s*(\d+)',gate):
                    if 0<int(el)<=30:hitmask|=1<<(int(el)-1)
        limit=0
        if hit:
            first=next((x for x in re.split(r'(?m)^\s*\[state\b',body)[1:] if fields(x).get('type')=='hitdef'),'')
            if not period:period=re.search(r'(?m)^\s*triggerall\s*=\s*timemod\s*=\s*(\d+),\s*0\s*$',first)
            threshold=re.search(r'(?m)^\s*triggerall\s*=\s*time\s*(>=|>)\s*(\d+)',first)
            if threshold:active=max(active,int(threshold[2])+(threshold[1]=='>'))
            maximum=re.search(r'(?m)^\s*triggerall\s*=\s*hitcount\s*<\s*(\d+)',first)
            if maximum:limit=int(maximum[1])
        near=far=0
        duration=sum(max(1,c[3]) for c in clip)
        follow=0
        vx=speed(head.get('velset','').split(',')[0])
        vy=speed((head.get('velset','').split(',')+['0'])[1])
        varia=0
        events=[]
        for h in ctrls:
            k=h.get('type')
            when=time(h.get('trigger1',''),clip)
            if k=='bindtoparent' and kind and when==0:
                x,y=pair(h.get('pos','0,0'))
            if k=='velset' and when==0:
                if 'x' in h:vx=speed(h['x'])
                if 'y' in h:
                    vy=speed(h['y'])
                    if 'random' in h['y']:
                        base,varia=coordinate(h['y'],0);vy=speed(base)
            if k=='velset' and when and 'x' in h and len(events)<4 and h.get('triggerall','') in ('','movehit'):
                if re.fullmatch(r'[+-]?[0-9.]+',h['x']):events.append((when,speed(h['x']),int('triggerall' in h)))
            if k=='posset' and when==0 and kind and re.fullmatch(r'-?\d+',h.get('y','')):y=num(h['y'])
            if k=='playsnd' and when is not None and len(sounds)<12:
                off,length=sound(h.get('value',''))
                if length:sounds.append(pack(start+when,off,length))
            if k in ('changestate','destroyself'):
                t=when if when is not None else time(h.get('trigger2',''),clip)
                if t is None and kind:t=fall_time(h,y,vy)
                if t and t<=480:
                    duration=t;follow=num(h.get('value'))
                    gap=re.fullmatch(r'p2bodydist\s*x\s*=\s*\[(-?\d+),\s*(-?\d+)\]',h.get('trigger1',''))
                    if gap: near,far=map(int,gap.groups())
                    break
                if re.fullmatch(r'animtime\s*=\s*0',h.get('trigger1','')):
                    follow=num(h.get('value'));break
        # An explicit ChangeAnim loop keeps the state alive through its spawn window.
        if not kind and any(h.get('type')=='changeanim' and num(h.get('value'))==anim and
                            'numhelper' in h.get('trigger1','') for h in ctrls):
            for h in ctrls:
                if h.get('type')=='helper':
                    m=re.search(r'time\s*=\s*\[\d+,\s*(\d+)\]',h.get('trigger1',''))
                    if m:duration=max(duration,int(m[1])+1)
        # A hold (-1) does not expire before a state timer fires.
        if clip[-1][3]<0 or any(c.get('type')=='changestate' and 'numhelper' in c.get('trigger1','') for c in ctrls):
            for c in ctrls:
                if c.get('type')=='helper':
                    duration=max(duration,(time(c.get('trigger1',''),clip) or 0)+1)
        duration=max(1,min(480,duration))
        try: off,count=pictures(anim,scale,vals[0]>0)
        except (ValueError,IndexError,KeyError,OSError,StopIteration):
            return
        hidden=any(c.get('type')=='assertspecial' and c.get('trigger1')=='1' and c.get('flag')=='invisible' for c in ctrls)
        event_data=[v for row in events for v in row]+[-1,0,0]*(4-len(events))
        tracks.append(pack(near,far,limit,int(n),kind,start,duration,x,y,vx,off,count,*vals,push,lift,active,
                           int(period[1]) if period else 0,vy,rx,ry,varia,delta,targetPause,hitmask,int(hidden),*event_data,int(bool(vals[0] and any(c[5] for c in clip)))))
        seen=seen|{n}
        if follow and follow!=int(n) and follow!=3401:
            nx=x+int(duration*vx/4000) if kind else x
            ny=y+int(duration*vy/4000) if kind else y
            visit(str(follow),start+duration,kind,nx,ny,scale,depth+1,seen,rx,ry)
        for h in ctrls:
            if h.get('type')!='helper' or h.get('postype','p1')!='p1':continue
            gate_form=re.fullmatch(r'var\(2\)\s*=\s*([01])',h.get('triggerall',''))
            if gate_form and int(gate_form[1])!=int(folder.name in ('G6_Naruto_Kid_1_Tail','G6_Sasuke_Kid_CS2','G6_Sasuke_Hebi_CS2','G6_Minato_Jonin','G6_Obito_Rikudou')):continue
            if gate_form:h={**h,'triggerall':''}
            if re.fullmatch(r'prevstateno\s*=\s*[1-9]\d*',h.get('triggerall','')):continue
            try: sc=float(h.get('size.xscale',1))
            except ValueError:continue
            if not 0<sc<=4:continue
            coords=h.get('pos','0,0').split(',')+['0']
            for when in spawn_times(h,duration,time,clip):
                dx,jx=coordinate(coords[0],when);dy,jy=coordinate(coords[1],when)
                visit(h.get('stateno'),start+when,1,x+dx,y+dy,sc,depth+1,seen,jx,jy)
        for h in ctrls:
            if h.get('type')!='explod' or h.get('postype','p1')!='p1' or len(art)>=MAX_PARTS:continue
            when=time(h.get('trigger1',''),clip)
            a=num(h.get('anim'),-1)
            if when is None or a not in clips or start+when>960:continue
            dx,dy=pair(h.get('pos','0,0'))
            try:
                sc=float(h.get('scale','1').split(',')[0])
                if not 0<sc<=3:continue
                pos,cnt=pictures(a,sc,False)
            except (ValueError,IndexError,KeyError,OSError,StopIteration):continue
            length=sum(max(1,c[3]) for c in clips[a])
            art.append(pack(0,0,0,a,2,start+when,max(1,min(180,length)),x+dx,y+dy,0,pos,cnt,*([0]*29)))
    data.extend(bytes(4))
    for n,cost,key,label in sorted(command_list(folder,is_giant),key=lambda e:('susano' not in e[3],e[2])):
        if key in used or not 0<cost<=9000:continue
        tracks=[];sounds=[];art=[]
        save=len(data);old=cache.copy();previous=animations.copy()
        visit(str(n),0,0,0,0,1,0,set())
        if tracks and any(t[-1] for t in tracks) and len(data)>9000000:overflow=True
        if not tracks or not any(t[-1] for t in tracks) or len(data)>9000000:
            print(index,folder.name,n,key,label,'pendente',sep='\t',file=report)
            del data[save:];cache=old;animations=previous
            continue
        tracks.extend(art[:MAX_PARTS-len(tracks)])
        used.add(key)
        print(index,folder.name,n,key,label,cost,','.join(str(struct.unpack_from('>i',t,12)[0]) for t in tracks),sep='\t',file=report)
        controls0=controls(states[str(n)])
        from tech_timing import background_fx
        moves.append(pack(n,key,cost,len(tracks),len(sounds),*super_pause(controls0),*background_fx(controls0))+b''.join(tracks+sounds))
    result=zlib.compress(pack(len(moves),len(data))+b''.join(moves)+data,5)
    if (overflow or len(result)>5*1048576) and side>56:
        return compile_book(folder,dest,index,80 if side==112 else 56,is_giant)
    assert len(result)<=5*1048576
    dest.write(report.getvalue())
    print(index,side,len(data),len(moves),file=sys.stderr)
    return result

if __name__=='__main__':
    root,out=map(Path,sys.argv[1:])
    with (out/'tech.bin').open('wb') as bankfile:
        bankfile.write(bytes(134*8))
        for i,line in enumerate(sys.stdin.read().splitlines()[:134]):
            folder=root/'chars'/line.split('\t')[1]
            giant=struct.unpack_from('>i',(out/f'm{i}.bin').read_bytes(),252)[0]==3430
            try: blob=compile_book(folder,sys.stdout,i,is_giant=giant)
            except Exception as e:
                print(i,folder.name,repr(e),file=sys.stderr);raise
            pos=bankfile.tell();bankfile.seek(8*i);bankfile.write(pack(pos,len(blob)));bankfile.seek(pos);bankfile.write(blob)
            sys.stdout.flush()
