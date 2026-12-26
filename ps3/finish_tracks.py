"""Lower supplied CNS controller graphs into bounded big-endian tracks."""
import re,sys,zlib
from pathlib import Path
from struct import pack,pack_into,unpack_from
from PIL import Image
from combat_assets import SFF,actions
from cancels import definition,field,sources
from techniques import command_list,controls,fields,pair,time,compile_book,StringIO
from costume_tracks import latest
from tech_timing import background_fx
from tech_timing import super_pause,dynamic_damage
from branch_tracks import compact
from linked_routes import compact_book
from add_summons import merge_book,merge_cues
from bank_ids import record
from patch_banks import write_record
from combat_cues import compile_actor,bank
from normal_routes import transitions
from verify_overlay import decode

class Export:
    def __init__(self,folder):
        self.folder=folder
        files,d=definition(folder)
        self.sff=SFF(files[field(d,'sprite')])
        self.flags={}
        self.clips=actions(files[field(d,'anim')],True,first=True,blend_flags=self.flags)
        blocks=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*\]',sources(folder)[1])
        self.states=dict(zip(blocks[1::2],blocks[2::2]))
        self.parts=[]
        self.data=bytearray(4)
        self.cache={}
        self.ids=set()

    def head(self,n):
        return fields(self.states[str(n)].split('[')[0])

    def get(self,n,kind):
        return [c for c in controls(self.states[str(n)]) if c.get('type')==kind]

    def anim(self,n):
        return int(self.head(n)['anim'])

    def duration(self,anim):
        return sum(r[3] for r in self.clips[anim])

    def frame(self,anim,j,scale,cap,blend):
        key,x,y,t,flip,hit,hurt=self.clips[anim][j]
        if min(key)<0:
            off,w,h,ax,ay,ratio=0,1,1,0,0,1000
        else:
            cache=key,scale,cap
            if cache not in self.cache:
                im,ax,ay=self.sff.sprite(key)
                box=im.getbbox()
                assert box,key
                im=im.crop(box)
                fac=min(scale,cap/max(im.size))
                w,h=[max(1,round(v*fac)) for v in im.size]
                self.cache[cache]=len(self.data),w,h,round((ax-box[0])*scale),round((ay-box[1])*scale),round(1000*scale/fac)
                self.data.extend(im.resize((w,h),Image.Resampling.LANCZOS).tobytes())
            off,w,h,ax,ay,ratio=self.cache[cache]
        flags=int(flip)|(blend or self.flags.get((anim,j),0))
        boxes=b''.join(pack('>4i',*r) for r in hit+hurt)
        return pack('>10i',off,w,h,round(x*scale)+(ax-round(w*ratio/1000) if flip else -ax),
                    round(y*scale)-ay,ratio,flags,max(t,1),len(hit),len(hurt))+boxes

    def track(self,n,kind,start,duration,xy=(0,0),vel=(0,0),anim=None,scale=1,cap=100,blend=0,repeat=None):
        if anim is None:anim=self.anim(n)
        seq=list(range(len(self.clips[anim])))
        if repeat is not None:
            tail=seq[repeat:]
            span=sum(self.clips[anim][j][3] for j in tail)
            assert span>0
            seq+=tail*max(0,(duration-self.duration(anim)+span-1)//span)
        assert len(seq)<=256 and 0<duration<=700
        frames=b''.join(self.frame(anim,j,scale,cap,blend) for j in seq)
        part=[0,0,0,n,kind,start,duration,*xy,vel[0]*4000,len(self.data),len(seq)]+[0]*29
        for k in range(28,40,3):part[k]=-1
        part[20]=vel[1]*4000
        self.data.extend(frames)
        self.parts.append(part)
        if kind in (0,1,33,37,49):self.ids.add(n)
        return part

    def hit(self,part,attack=1):
        c,=self.get(part[3],'hitdef')
        raw=compact(c['damage'])
        if 'random' in raw:
            part[12],part[13],part[24]=dynamic_damage(raw)
        else:part[12:14]=pair(raw)
        part[14],part[25]=pair(c['pausetime'])
        part[15]=int(c.get('ground.hittime',0))
        vx,vy=pair(c.get('ground.velocity','0'))
        part[16:18]=[vx*4000,vy*4000]
        part[40]=attack
        return c

    def event(self,n,op,start,duration,x=0,y=0,far=0,limit=0):
        p=self.parts[0].copy()
        p[:10]=[op,far,limit,n,54,start,duration,x,y,0]
        p[12:]=[0]*29
        p[27]=1
        self.parts.append(p)

    def result(self,n,k,cost):
        pause=super_pause(controls(self.states[str(n)]))
        assert len(self.parts)<=128
        meta=pack('>12i',n,k,cost,len(self.parts),0,*pause,*background_fx(controls(self.states[str(n)])))
        data=pack('>4i',1,len(self.data),0,0)+meta+b''.join(pack('>41i',*p) for p in self.parts)+self.data
        return zlib.compress(data)

def chant(e):
    n,cost,key,title=next(r for r in command_list(e.folder) if r[0]==18100)
    assert cost==-int(e.head(n)['poweradd']) and key==8
    follow,ai,stop=e.get(n,'changestate')
    dest=int(follow['value'])
    assert dest==18190 and 'triggerall=time>=300&&time<700' in compact(e.states[str(n)])
    assert 'triggerall=power>=500' in compact(e.states[str(n)]) and compact(follow['trigger1'])=='command="hold_b"'
    assert compact(ai['trigger1'])=='time=600' and compact(stop['trigger1'])=='time=700'
    end=700
    e.track(n,0,0,end,repeat=3)
    # Two independent collision-only AIRs per loop. Reuse a slot only after
    # 256 - age*2.5 is non-positive. Each spawn arms exactly one HitDef.
    left,right,dust=e.get(n,'helper')
    cycle=sum(v[3] for v in e.clips[n][3:])
    first=time('animelem=4',e.clips[n])+1
    assert (first,cycle)==(44,10)
    for h in (left,right):
        child=int(h['stateno'])
        assert compact(h['trigger1']).startswith('animelemtime(4)=1') and child==18150
        assert compact(e.get(child,'destroyself')[0]['trigger1'])=='256-(time*2.5)<=0'
        for j in range(11):
            p=e.track(child,49,first+cycle*j,103,pair(h['pos']),pair(e.head(child)['velset']))
            p[0:2]=[cycle*11,end]
            e.hit(p)
    # TimeMod controllers with duplicate trigger1 lines require both predicates.
    assert 'trigger1=time>75trigger1=timemod=8,0' in compact(e.states[str(n)])
    anim=e.anim(int(dust['stateno']))
    assert all(not f[5] for f in e.clips[anim])
    for j in range(13):
        a=e.track(anim,58,80+j*8,103,pair(dust['pos']),(6,0),anim,scale=.2)
        a[0:2]=[e.duration(anim),end]
        a[19]=104
    flash,wave=e.get(n,'explod')
    for fx in (flash,wave):
        anim=int(fx['anim'])
        scale=float(fx['scale'].split(',')[0])
        if fx is flash:e.track(anim,2,0,e.duration(anim),pair(fx['pos']),anim=anim,scale=scale,cap=64)
        else:
            assert 'trigger1=time>35trigger1=timemod=70,0' in compact(e.states[str(n)])
            for j in range(3):
                a=e.track(anim,58,70+j*70,int(fx['removetime']),pair(fx['pos']),anim=anim,scale=scale,cap=80)
                a[0:2]=[e.duration(anim),end]
                a[19]=210
    # Only the gated ChangeState can enter the second body.
    pause=super_pause(controls(e.states[str(dest)]))
    e.event(n,30,300,end-300,-int(e.head(dest)['poweradd']),pause[0],end,600)
    anim=e.anim(dest)
    duration=e.duration(anim)
    body=e.track(dest,0,end,duration)
    e.hit(body)
    assert compact(e.get(dest,'posadd')[0]['x'])=='p2distx-0'
    e.event(dest,2,end+65,1,0,-150,2)
    e.event(dest,24,end+65,10)
    e.event(dest,29,end+65,5)
    e.event(dest,23,end+70,5,int(e.get(dest,'velset')[0]['y']))
    e.event(dest,29,end+75,duration-75)
    e.event(dest,31,end+70,5,-int(e.get(dest,'targetpoweradd')[0]['value']),130)
    for h in e.get(dest,'helper')[:2]:
        child=int(h['stateno'])
        at=time(h['trigger1'],e.clips[anim])
        e.track(child,2,end+at,e.duration(e.anim(child)),pair(h['pos']),pair(e.head(child)['velset']),scale=float(h['size.xscale']))
    for fx in e.get(dest,'explod'):
        fxid=int(fx['anim'])
        if fxid not in e.clips:print("missing AIR",fxid);continue
        if fxid in (315,9023):
            e.track(fxid,2,end+74,e.duration(fxid),pair(fx['pos']),anim=fxid,scale=float(fx['scale'].split(',')[0]),cap=64)
    assert e.get(dest,'changestate')[0]['value']=='2070'
    e.event(dest,32,end+duration-1,1)
    return e.result(n,key,cost),[(n,key,title)]

def sphere(e):
    # TargetBind belongs to the helper, not the airborne root.
    h,=e.get(2620,'helper')
    child=int(h['stateno'])
    at=time(h['trigger1'],e.clips[2620])
    assert child==2625 and at==5
    entry=e.track(2620,0,0,37,vel=pair(e.head(2620)['velset']),repeat=2)
    e.event(2620,25,0,1,int(e.head(2620)['poweradd']))
    e.event(2620,29,1,36,entry[9],entry[20])
    p=e.track(child,33,at,20,pair(h['pos']),pair(e.head(child)['velset']),blend=6)
    hit=e.hit(p,32|16)
    assert 'flag2=unguardable' in compact(e.states[str(child)])
    finish=int(hit['p1stateno'])
    assert (finish,int(hit['p2stateno']))==(2628,2629)
    assert e.get(child,'changestate')[0]['value']=='2626'
    # The whiff changes state without a new anim, keeping the last element.
    e.track(2626,2,25,10,anim=child,blend=6)[27]=1
    bind,=e.get(finish,'targetbind')
    span=int(compact(bind['trigger1']).split('<')[1])
    duration=e.duration(e.anim(finish))
    final=e.track(finish,33,25,duration,vel=pair(e.head(finish)['velset']),blend=6)
    e.hit(final,1|4)
    assert span==time(e.get(finish,'velset')[0]['trigger1'],e.clips[e.anim(finish)])==20
    final[28:34]=[span,0,0,span,0,2]
    e.event(child,33,at,20,*pair(bind['pos']),finish,span)
    e.event(2620,29,37,25,entry[9],entry[20])
    light=e.get(finish,'helper')[0]
    child=int(light['stateno'])
    e.track(child,6,25+span,20,pair(light['pos']),anim=e.anim(child),scale=.1)
    return e.result(2620,24,0),[]

def charge_flash(e,n):
    flash=next(c for c in e.get(n,'explod') if c.get('anim')=='7400')
    e.track(7400,2,0,e.duration(7400),pair(flash['pos']),anim=7400,
            scale=float(flash['scale'].split(',')[0]),cap=64)

def marsh(e):
    n,cost,key,title=next(r for r in command_list(e.folder) if r[0]==1500)
    h,=e.get(n,'helper')
    assert h['postype']=='p2' and h['stateno']=='1550'
    born=time(h['trigger1'],e.clips[e.anim(n)])
    end=int(compact(e.get(n,'changestate')[0]['trigger1']).split('>=')[1])
    e.track(n,0,0,end)
    charge_flash(e,n)
    child=int(h['stateno'])
    a=e.anim(child)
    p=e.track(child,37,born,e.duration(a),pair(h['pos']),cap=74)
    hit=e.hit(p,8|16)
    target=int(hit['p2stateno'])
    assert target==1551 and any(c.get('flag')=='unguardable' for c in e.get(child,'assertspecial'))
    on,off=e.get(child,'statetypeset')
    assert on['movetype']=='a' and off['movetype']=='i'
    def when(c):
        match=re.fullmatch(r'animelemtime\((\d+)\)>=0',compact(c['trigger1']))
        return time('animelem='+match[1],e.clips[a])
    p[18]=when(on);p[1]=when(off)
    p[2]=1
    loss,=e.get(target,'lifeadd')
    bind,=e.get(child,'targetbind')
    assert compact(loss['trigger1'])=='time=40' and bind['time']=='65'
    assert compact(e.get(target,'velset')[-1]['trigger1'])=='time=65'
    p[15]=int(compact(e.get(target,'selfstate')[0]['trigger1']).split('>=')[1])
    # State 1551 advances on target time, after its own HitPause.
    e.event(child,34,born,when(off)+p[25]+p[15],-int(loss['value']),int(bind['time']),40,int(e.get(target,'velset')[-1]['y']))
    return e.result(n,key,cost),[(n,key,title)]

def water(e):
    n,cost,key,title=next(r for r in command_list(e.folder) if r[0]==3000)
    h,=e.get(n,'helper')
    assert h['postype']=='left' and h['stateno']=='2771'
    born=time(h['trigger1'],[])
    child=int(e.get(2771,'helper')[0]['stateno'])
    a=e.anim(child)
    length=e.duration(a)
    assert child==2770 and 'trigger1=time>=30value=500elem=2' in compact(e.states[str(n)])
    root=e.track(n,0,0,born+length)
    # ChangeAnim elem=2 re-applies while the helper exists.
    first,second,last=e.clips[e.anim(n)]
    assert second[3]==5
    pos=root[10]+40+16*(len(first[5])+len(first[6]))
    pack_into('>i',e.data,pos+28,born+length-first[3])
    charge_flash(e,n)
    draw,=e.get(child,'angledraw')
    assert draw['value']=='-25' and draw['scale']=='3,3'
    x,y=pair(h["pos"])
    p=e.track(child,1,born,length,(0,y),anim=a,cap=70,scale=3,blend=2)
    hit=e.hit(p,1|4)
    assert compact(hit['triggerall'])=='time=[20,130]' and compact(hit['trigger1'])=='timemod=4,0'
    p[18:20]=[20,4]
    p[2]=28
    e.event(child,35,born,1,x)
    e.event(child,21,born,131)
    return e.result(n,key,cost),[(n,key,title)]

def build(root,base,out,slots):
    out.mkdir(parents=True,exist_ok=True)
    titles=bytearray((base/'guide.bin').read_bytes())
    with (out/'tech3920.bin').open('wb') as tech,(out/'cues3920.bin').open('wb') as cues:
        for file in (tech,cues):file.write(bytes(139*8))
        for name,export in [('G6_Jiraiya_Sennin',chant),('G6_Obito_Rikudou',sphere),('G6_Jiraiya',marsh),('G6_Zabuza',water)]:
            i=slots.index(name)
            e=Export(root/'chars'/name)
            extra,labels=export(e)
            with (base/'tech3919.bin').open('rb') as f:old=record(f,i)
            if not old:old=latest(base,'tech',i)
            merged=merge_book(compact_book(old),extra)
            if export==marsh:
                log=StringIO()
                extra=compile_book(e.folder,log,i,side=80,linked=[(3200,9)],capture_set={3200})
                row=log.getvalue().strip().split('\t')
                assert int(row[5])==3000
                labels.append((3200,9,row[4]))
                e.ids.update(map(int,row[6].split(',')))
                merged=merge_book(merged,extra)
            assert merged
            if export==sphere:
                raw=zlib.decompress(merged)
                rows=transitions(e.states,[2610])
                new=[r for r in rows if r[:2]==(2610,2620)]
                assert len(new)==1
                nr=unpack_from('>i',raw,8)[0]
                # Conditional contact OR a helper which is no longer alive.
                assert compact(e.states['2420']).count('time>10&&numhelper(2405)=0')==2
                for j in range(nr):
                    a,b,helper,mask,gate,age=unpack_from('>3H3B',raw,12+9*j)
                    if a==2420:new.append((a,b,helper,mask,4,11))
                assert len(new)==3
                pos=12+9*nr
                merged=zlib.compress(raw[:8]+pack('>i',nr+len(new))+raw[12:pos]+b''.join(pack('>3H3B',*r) for r in new)+raw[pos:])
            before=decode(old)[1]
            after=decode(merged)[1]
            assert all(after[k]==v for k,v in before.items())
            for n,k,label in labels:
                j=next(j for j in range(24) if not any(titles[(24*i+j)*56:(24*i+j+1)*56]))
                pack_into('>ii48s',titles,(24*i+j)*56,n,k,label.encode('ascii')[:47])
            with (base/'cues3919.bin').open('rb') as f:sound=record(f,i)
            if not sound:sound=latest(base,'cues',i)
            events,_,_,missing=compile_actor((i,e.folder,e.ids,bank(root/'data/common.snd')),texture_scale=.32,random_states=e.ids)
            assert not missing
            result=merge_cues(sound,events,e.ids,True)
            print(i,'parts',len(e.parts),'states',sorted(e.ids),'book',len(zlib.decompress(merged)),'cues',len(zlib.decompress(result)))
            write_record(tech,i,merged)
            write_record(cues,i,result)
    (out/'guide.bin').write_bytes(titles)

if __name__=='__main__':
    build(*map(Path,sys.argv[1:]),[r.split('\t')[1] for r in sys.stdin.read().splitlines()[:134]])
