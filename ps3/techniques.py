"""Index playable command paths, preserving source state IDs and AIR timing."""
import re, struct, zlib, sys
from pathlib import Path
from PIL import Image
from combat_assets import actions
from motion import cns, fields, impact, hit_values, reaction
from assets import SFF
from hud import bank,pcm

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
    m=re.fullmatch(r'(time|animelem)\s*=\s*(\d+)',v)
    if not m:return None
    if m[1]=='time':return int(m[2])
    return sum(max(1,row[3]) for row in clip[:int(m[2])-1])

def command_list(folder):
    cmd='\n'.join(p.read_text('latin1') for p in sorted(folder.glob('*.[cC][mM][dD]')))
    cmd=re.sub(';[^\n]*','',cmd.lower())
    names={}
    for block in re.split(r'(?m)^\s*\[command\]',cmd)[1:]:
        h=fields(block.split('[')[0]); seq=re.sub(r'[\s~$]','',h.get('command',''))
        m=re.fullmatch(r'd,d([fb]),\1,([abc])',seq)
        if m:names[h.get('name','').strip('"')]=(1 if m[1]=='f' else 4)+'abc'.index(m[2])
    for block in re.split(r'(?m)^\s*\[state\b',cmd)[1:]:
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
        transformed=folder.name in ('G6_Naruto_Kid_1_Tail','G6_Sasuke_Kid_CS2','G6_Sasuke_Hebi_CS2','G6_Minato_Jonin')
        if any(int(v)!=int(transformed and k=='2') for k,v in flags):continue
        if re.search(r'statetype\s*=\s*a\b',block):continue
        yield n,int(c[1]),key,label

def compile_book(folder,report,index):
    text,_=cns(folder)
    sections=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*(?:,[^\]\n]*)?\]',text)
    states=dict(zip(sections[1::2],sections[2::2]))
    clips=actions(max(folder.glob('*.[aA][iI][rR]'),key=lambda p:p.stat().st_size),True)
    sff=SFF(max(folder.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
    snd=bank(max(folder.glob('*.[sS][nN][dD]'),key=lambda p:p.stat().st_size))
    # One stream per fighter. Identical sprites and audio are stored once.
    data=bytearray()
    cache={}
    moves=[]
    used=set()
    def sprite(key,scale,flip):
        ident=key,scale,flip
        if ident in cache:return cache[ident]
        if key[0]<0:return (0,1,1,0,0,1000)
        im,x,y=sff.sprite(key)
        bounds=im.getbbox()
        if not bounds:return (0,1,1,0,0,1000)
        im=im.crop(bounds)
        x-=bounds[0];y-=bounds[1]
        # Keep original coordinates for CLSN. Only resample large textures.
        factor=min(scale,112/max(im.size))
        if factor<=0:raise ValueError
        w,h=[max(1,round(v*factor)) for v in im.size]
        if im.size!=(w,h):im=im.resize((w,h),Image.Resampling.LANCZOS)
        rec=len(data),w,h,round(x*scale),round(y*scale),round(1000*scale/factor)
        if rec[-1]>64000:raise ValueError
        data.extend(im.tobytes());cache[ident]=rec
        return rec
    def pictures(anim,scale,attack):
        frames=clips[anim]
        if not frames or len(frames)>96:raise ValueError
        rows=[]
        for key,x,y,t,flip,hit,hurt in frames:
            off,w,h,ax,ay,ratio=sprite(key,scale,flip)
            boxes=hit if attack else []
            if len(boxes)>16:raise ValueError
            rows.append(pack(off,w,h,round(x*scale)+(ax-round(w*ratio/1000) if flip else -ax),
                         round(y*scale)-ay,ratio,int(flip),min(600,t) if t>0 else 1,len(boxes))+
                         b''.join(pack(*b) for b in boxes))
        pos=len(data);data.extend(b''.join(rows))
        return pos,len(rows)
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
    def visit(n,start,kind,x,y,scale,depth,seen):
        if n in seen or depth>5 or len(tracks)>=20 or start>480 or n not in states:return
        if not n.isdigit() or int(n)>2147483647 or max(abs(x),abs(y))>10000:return
        body=states[n]
        head=fields(body.split('[')[0])
        anim=num(head.get('anim'),-1)
        clip=clips.get(anim,[])
        if not clip:return
        ctrls=controls(body)
        hit=next((c for c in ctrls if c.get('type')=='hitdef'),None)
        vals=hit_values(body,False) if hit else (0,0,0,0)
        if vals[0]:
            push=impact(body)[0];lift=reaction(body,0)[2]
        else:push=lift=0
        gate=hit.get('trigger1','') if hit else ''
        period=re.fullmatch(r'timemod\s*=\s*(\d+),\s*0',gate)
        active=time(gate,clip) or 0
        limit=0
        if hit:
            first=next((x for x in re.split(r'(?m)^\s*\[state\b',body)[1:] if fields(x).get('type')=='hitdef'),'')
            threshold=re.search(r'(?m)^\s*triggerall\s*=\s*time\s*(>=|>)\s*(\d+)',first)
            if threshold:active=max(active,int(threshold[2])+(threshold[1]=='>'))
            maximum=re.search(r'(?m)^\s*triggerall\s*=\s*hitcount\s*<\s*(\d+)',first)
            if maximum:limit=int(maximum[1])
        near=far=0
        duration=sum(max(1,c[3]) for c in clip)
        follow=0
        vx=speed(head.get('velset','').split(',')[0])
        for h in ctrls:
            k=h.get('type')
            when=time(h.get('trigger1',''),clip)
            if k=='bindtoparent' and kind and when==0:
                x,y=pair(h.get('pos','0,0'))
            if k=='velset' and when==0: vx=speed(h.get('x','0'))
            if k=='playsnd' and when is not None and len(sounds)<12:
                off,length=sound(h.get('value',''))
                if length:sounds.append(pack(start+when,off,length))
            if k in ('changestate','destroyself'):
                t=when if when is not None else time(h.get('trigger2',''),clip)
                if t and t<=480:
                    duration=t;follow=num(h.get('value'))
                    gap=re.fullmatch(r'p2bodydist\s*x\s*=\s*\[(-?\d+),\s*(-?\d+)\]',h.get('trigger1',''))
                    if gap: near,far=map(int,gap.groups())
                    break
                if re.fullmatch(r'animtime\s*=\s*0',h.get('trigger1','')):
                    follow=num(h.get('value'));break
        duration=max(1,min(480,duration))
        try: off,count=pictures(anim,scale,vals[0]>0)
        except (ValueError,IndexError,KeyError,OSError,StopIteration):
            return
        tracks.append(pack(near,far,limit,int(n),kind,start,duration,x,y,vx,off,count,*vals,push,lift,active,
                           int(period[1]) if period else 0,int(bool(vals[0] and any(c[5] for c in clip)))))
        seen=seen|{n}
        if follow and follow!=int(n):visit(str(follow),start+duration,kind,x,y,scale,depth+1,seen)
        for h in ctrls:
            if h.get('type')!='helper' or h.get('postype','p1')!='p1':continue
            if re.fullmatch(r'prevstateno\s*=\s*[1-9]\d*',h.get('triggerall','')):continue
            when=time(h.get('trigger1',''),clip)
            if when is None or when>duration:continue
            dx,dy=pair(h.get('pos','0,0'))
            try: sc=float(h.get('size.xscale',1))
            except ValueError:continue
            if 0<sc<=4:visit(h.get('stateno'),start+when,1,x+dx,y+dy,sc,depth+1,seen)
        for h in ctrls:
            if h.get('type')!='explod' or h.get('postype','p1')!='p1' or len(tracks)>=20:continue
            when=time(h.get('trigger1',''),clip)
            a=num(h.get('anim'),-1)
            if when is None or a not in clips or a==7400:continue
            dx,dy=pair(h.get('pos','0,0'))
            try:
                sc=float(h.get('scale','1').split(',')[0])
                if not 0<sc<=3:continue
                pos,cnt=pictures(a,sc,False)
            except (ValueError,IndexError,KeyError,OSError,StopIteration):continue
            length=sum(max(1,c[3]) for c in clips[a])
            tracks.append(pack(0,0,0,a,2,start+when,max(1,min(180,length)),x+dx,y+dy,0,pos,cnt,*([0]*9)))
    data.extend(bytes(4))
    for n,cost,key,label in sorted(command_list(folder),key=lambda e:('susano' not in e[3],e[2])):
        if key in used or not 0<cost<=9000:continue
        tracks=[];sounds=[]
        save=len(data);old=cache.copy()
        visit(str(n),0,0,0,0,1,0,set())
        if 'susano' in label: print(folder.name,label,len(data),[struct.unpack('>21i',t)[3:7]+(t[-1],) for t in tracks],file=sys.stderr)
        if not tracks or not any(t[-1] for t in tracks) or len(data)>9000000:
            print(index,folder.name,n,key,label,'pendente',sep='\t',file=report)
            del data[save:];cache=old
            continue
        used.add(key)
        print(index,folder.name,n,key,label,cost,','.join(str(struct.unpack_from('>i',t,12)[0]) for t in tracks),sep='\t',file=report)
        moves.append(pack(n,key,cost,len(tracks),len(sounds))+b''.join(tracks+sounds))
    return zlib.compress(pack(len(moves),len(data))+b''.join(moves)+data,5)

if __name__=='__main__':
    root,out=map(Path,sys.argv[1:])
    with (out/'tech.bin').open('wb') as bankfile:
        bankfile.write(bytes(134*8))
        for i,line in enumerate(sys.stdin.read().splitlines()[:134]):
            folder=root/'chars'/line.split('\t')[1]
            try: blob=compile_book(folder,sys.stdout,i)
            except Exception as e:
                print(i,folder.name,repr(e),file=sys.stderr);raise
            pos=bankfile.tell();bankfile.seek(8*i);bankfile.write(pack(pos,len(blob)));bankfile.seek(pos);bankfile.write(blob)
            sys.stdout.flush()
