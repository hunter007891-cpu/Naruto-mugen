"""Build the B,B movement bank from the selected DEF, common states, AIR and SND."""
from pathlib import Path
import re,struct,sys,zlib
from PIL import Image
from combat_assets import SFF,actions
from combat_cues import samples
from hud import bank
from movement import loop_points
from cancels import definition,field,blocks,read,sources
from techniques import controls,time
from form_rules import form_matches

def require(ok,why):
    if not ok:raise ValueError(why)

def helper_fx(ctrl,states):
    """Render only the bounded, cosmetic, additive or subtractive AngleDraw pattern."""
    match=re.search(r'(?ms)^\s*\[statedef\s+'+str(int(ctrl['stateno']))+r'\s*\](.*?)(?=^\s*\[statedef|\Z)',states)
    require(match and ctrl.get('postype')=='p1' and ctrl.get('keyctrl')=='0','helper origin')
    body=match[1]
    parts=controls(body)
    require([p['type'] for p in parts]==['trans','angledraw','assertspecial','destroyself'],'helper actions')
    trans,angle,flag,end=parts
    require(trans['trans'] in ('sub','add') and flag['flag']=='noshadow' and
            all(p['trigger1']=='1' for p in parts[:-1]),'helper blend')
    require(end['trigger2'].replace(' ','')=='parent,movetype=h','helper end')
    length=time(end['trigger1'],[])
    require(length and 0<length<=32,'helper lifetime')
    def linear(v):
        m=re.fullmatch(r'(-?[.0-9]+)([+-])\(time\*([.0-9]+)\)',v.replace(' ',''))
        require(m,'helper expression')
        return float(m[1]),float(m[2]+m[3])
    terms=[linear(v) for v in [angle['value'],*angle['scale'].split(',')]]
    require(len(terms)==3,'helper scale')
    return dict(ctrl,anim=field(body,'anim'),blend=6 if trans['trans']=='sub' else 2,spin=[[x+dx*t for x,dx in terms] for t in range(length)])

def frames(air,nums,sff,fxscale,effects):
    flags={}
    clips=actions(air,True,blend_flags=flags,first=True)
    loops=loop_points(air.read_text('latin1'))
    data=bytearray()
    index=bytearray()
    rows=[]
    cache={}
    for slot,anim in enumerate(nums):
        if anim is None:
            index.extend([0,0])
            continue
        clip=clips.get(anim,[])
        spin=effects[slot-2].get('spin') if slot>=2 else None
        if spin:
            require(len(clip)==1 and clip[0][3]>=len(spin) and not clip[0][4],'helper AIR')
            clip=[clip[0]]*len(spin)
        require(0<len(clip)<=32,'AIR '+str(anim))
        loop=loops.get(anim,0)
        for j,(key,x,y,t,flip,_,hurt) in enumerate(clip):
            source=key
            if min(key)<0:
                # AIR group -1 deliberately has no sprite, but still has duration and Clsn.
                if None not in cache:
                    cache[None]=len(data),1,1,0,0
                    data.extend(bytes(4))
                key=None
            elif spin:key=(source,slot,j)
            elif slot>=2:key=(source,fxscale)
            if key not in cache:
                im,ax,ay=sff.sprite(source)
                box=im.getbbox()
                require(box,'empty '+str(key))
                im=im.crop(box)
                ax-=box[0];ay-=box[1]
                if spin:
                    # Transform around the original SFF axis including AIR offsets.
                    angle,mx,my=spin[j]
                    require(0<mx<=2 and 0<my<=2,'helper size')
                    cx,cy=ax-x,ay-y
                    radius=max(abs(cx),abs(cy),abs(im.width-cx),abs(im.height-cy))
                    require(0<radius<=512,'helper bounds')
                    layer=Image.new('RGBA',(radius*2,radius*2))
                    layer.paste(im,(radius-cx,radius-cy))
                    w,h=max(1,round(radius*mx)),max(1,round(radius*my))
                    layer=layer.resize((2*w,2*h),Image.Resampling.BICUBIC)
                    layer=layer.rotate(-angle,Image.Resampling.BICUBIC,expand=True)
                    box=layer.getbbox()
                    require(box,'helper coverage')
                    im=layer.crop(box)
                    ax,ay=layer.width//2-box[0],layer.height//2-box[1]
                elif slot>=2 and fxscale!=(1000,1000):
                    mx,my=[v/1000 for v in fxscale]
                    im=im.resize((max(1,round(im.width*mx)),max(1,round(im.height*my))),3)
                    ax=round(ax*mx);ay=round(ay*my)
                cache[key]=len(data),im.width,im.height,ax,ay
                data.extend(im.tobytes())
            at,w,h,ax,ay=cache[key]
            boxes=[v for l,u,r,b in hurt for v in (min(l,r),min(u,b),max(l,r),max(u,b))]
            require(len(boxes)<=64,'Clsn2')
            mode=flags.get((anim,j),0) if slot>=2 else 0
            if spin:x,y,t,mode=0,0,1,effects[slot-2]['blend']
            rows.append(struct.pack('>I8h128x64h',at,w,h,x+(ax-w if flip else -ax),y-ay,
                         max(1,t),int(flip)|mode,0,len(hurt),*(boxes+[0]*(64-len(boxes)))))
            if t<0:
                require(j==len(clip)-1,'infinite frame')
                loop=j
        index.extend([len(clip),loop])
    return bytes(index)+b''.join(rows)+data,clips[nums[0]],len(data)

def compile_dash(folder,room,costume=None):
    files,d=definition(folder)
    def file(k):return files[field(d,k).strip('"')]
    cmd,cns=sources(folder)
    common=field(d,'stcommon').strip('"')
    shared=files.get(common)
    if shared is None and common=='common1.cns':
        shared=folder.parent.parent/'data'/common
    cns+='\n'+read(shared) if shared else ''
    # Form checks apply to triggers. An ifelse in the destination is a
    # selection, not a requirement for the transformed form to be active.
    def destination(value):
        v=re.sub(r'\s+','',value)
        return '70' if v=='ifelse(var(5)=1,2070,70)' else v
    windows=[int(field(b,'time')) for b in re.split(r'(?m)^\s*\[command\]',cmd)[1:]
             if field(b,'name')=='"bb"' and field(b,'command').replace(' ','')=='b,b']
    require(len(windows)==1 and 0<windows[0]<=60,'command')
    def enabled(block):
        gates=re.sub(r'(?m)^\s*value\s*=.*','',block)
        gates=gates.replace('ifelse(var(2) = 1,statetype = s,statetype != c)','statetype != c')
        return form_matches(folder.name,gates,0)
    choices=[b for b in blocks(cmd) if field(b,'type')=='changestate'
             and re.search(r'command\s*=\s*"bb"',b)
             and enabled(b)]
    require(choices,'CMD gate')
    state=destination(field(choices[0],'value'))
    require(state.isdigit(),'conditional state')
    on_ground=int('posy=0' in re.sub(r'\s+','',choices[0]))
    found=re.search(r'(?ms)^\s*\[statedef\s+'+state+r'\s*\](.*?)(?=^\s*\[statedef|\Z)',cns)
    require(found,'state '+state)
    body=found[1]
    ctrl=controls(body)
    # A free BB from idle/walk/jump cannot follow an attack-only controller.
    ctrl=[b for b in ctrl if not re.fullmatch(r'prevstateno=(230|3107)',b.get('triggerall','').replace(' ',''))]
    def of(kind):return [b for b in ctrl if b.get('type')==kind]
    require(all(b.get('type') in ('velset','changeanim','playsnd','ctrlset','statetypeset','changestate','explod','helper','posadd') for b in ctrl),'controller '+state)
    def number(v):
        # Startup variant with an unset offset uses the base animation.
        offset=r'\s*\+\s*\(?var\(11\)\)?$'
        return int(re.sub(offset,'',v))+(costume[1] if costume and re.search(offset,v) else 0)
    ground=number(field(body,'anim'))
    air=ground
    for a in of('changeanim'):
        if 'prevstateno' in a.get('triggerall',''):air=number(a['value'])
    if costume and any(re.sub(r'\s+','',a.get('value','')) in ('anim+var(11)','anim+(var(11))')
                       and re.sub(r'\s+','',a.get('trigger1',''))=='time=0' for a in of('changeanim')):
        available=actions(file('anim'),first=True)
        if ground+costume[1] in available:
            ground+=costume[1]
            air=air+costume[1] if air+costume[1] in available else ground
    speeds=of('velset')
    v=[(b.get('x'),b.get('y'),b['trigger1'].replace(' ','')) for b in speeds]
    if of('posadd'):
        require([b['type'] for b in ctrl]==['statetypeset','posadd','changestate'] and
                ctrl[-1]['trigger1'].replace(' ','')=='animtime=0','posadd')
        speeds=of('posadd')
        vx=int(speeds[0]['x'])
        require(-500<=vx<0,'posadd range')
        mode,ground_x,burst_x=4,0,vx
    elif v==[('-6','-2','time=2'),('-5','-4','time=2')]:
        require(any(time(b['trigger1'],[])==2 and b['value']=='1' for b in of('ctrlset')),'ctrl')
        require(any(b['value']=='52' and 'posy>=-1' in b['trigger1'].replace(' ','') for b in of('changestate')),'landing')
        require(any(b['value']=='50' and time(b['trigger1'],[])==15 for b in of('changestate')),'air exit')
        mode,ground_x,burst_x=1,-5,-6
    else:
        require(len(v) in (2,3) and v[0][2].startswith('animelem=') and v[-1][2].startswith('animelem='),'velocity')
        mode=2 if len(v)==3 else 3
        if mode==2:require(v[1]==(None,'-2',v[0][2]),'vertical')
        else:require(all(y is None for _,y,_ in v),'horizontal')
        x=v[0][0].replace(' ','')
        if x=='-50-ifelse(var(2)=1,20,0)':x='-50' # untransformed
        ground_x,burst_x=int(v[-1][0]),int(x)
        require(-100<=burst_x<0 and -10<=ground_x<=0,'speed')
        exit_tick=13 if mode==2 else 7
        require(any(b['trigger1'].replace(' ','')==f'ifelse(statetype=a,time={exit_tick},animtime=0)' for b in of('changestate')),'exit')
    effects=of('explod')+[helper_fx(c,cns) for c in of('helper')]
    require(len(effects)<=2,'explod')
    fx=effects[0] if effects else {}
    require(all('triggerall' not in e and all(e.get(k)==fx.get(k) for k in ('scale','facing','bindtime')) for e in effects),'conditional fx')
    nums=[ground,air]+[int(e['anim']) for e in effects]+[None]*(2-len(effects))
    sx,sy=[round(float(k)*1000) for k in fx.get('scale','1,1').split(',')]
    require(0<sx<=2000 and 0<sy<=2000,'scale')
    blob,clip,pixels=frames(file('anim'),nums,SFF(file('sprite')),(sx,sy),effects)
    require(pixels<=room,'pixel budget')
    first=time(speeds[0]['trigger1'],clip)
    second=time(speeds[-1]['trigger1'],clip)
    if mode>1:require((mode==4 or first<second) and min(f[3] for f in clip)>0,'AIR timing')
    snd=of('playsnd')
    require(len(snd)<=2 and all(s==snd[0] for s in snd),'sound gates')
    audio=b'';soundAt=-1
    if snd:
        soundAt=time(snd[0]['trigger1'],clip)
        pair=tuple(map(int,snd[0]['value'].lstrip('s').split(',')))
        audio=samples(bank(file('sound'))[pair])
        require(0<len(audio)<=64000,'sound length')
    meta=[mode,windows[0],first,second,ground_x*4000,burst_x*4000,
          soundAt,len(audio)//2,int(fx.get('facing','1')),int(fx.get('bindtime','1')),sx,sy]
    for e in effects:
        pos=e.get('pos','0,0').replace(' ','')
        m=re.fullmatch(r'ifelse\(statetype=a,(-?\d+),(-?\d+)\),(-?\d+)',pos)
        if m:ax,gx,y=map(int,m.groups())
        else:
            gx,y=map(int,pos.split(','))
            ax=gx
        meta.extend((time(e['trigger1'],clip),gx,y,ax))
    meta.extend([-1,0,0,0]*(2-len(effects)))
    meta.extend([on_ground,len(snd)])
    require(None not in meta,'nonliteral time')
    return struct.pack('>22i',*meta)+audio+blob,(state,*nums[:3],*meta[:8],nums[3],on_ground,len(snd))

def main(root,base,out):
    names=[row.split('\t')[1] for row in sys.stdin.read().splitlines()[:134]]
    lines=(root/'data/selectHD.def').read_text('latin1').split('[Characters]')[1].split('randomselect')[0]
    require(names==[s.strip() for s in re.sub(';[^\n]*','',lines).splitlines() if s.strip()],'selection order')
    out.mkdir(exist_ok=True)
    with (out/'retreat.bin').open('wb') as dest, (base/'poses.bin').open('rb') as poses:
        dest.write(bytes(134*12))
        for i,name in enumerate(names):
            poses.seek(i*8)
            off,size=struct.unpack('>II',poses.read(8));poses.seek(off)
            body=zlib.decompress(poses.read(size))
            room=1500000-(len(body)-32-276*sum(body[:32:2]))
            try:data,details=compile_dash(root/'chars'/name,room)
            except (KeyError,IndexError,ValueError,TypeError,OSError,struct.error) as ex:
                print(i,name,'skip',str(ex),sep='\t',flush=True);continue
            blob=zlib.compress(data,6)
            at=dest.tell();dest.seek(i*12)
            dest.write(struct.pack('>III',at,len(blob),zlib.crc32(blob)))
            dest.seek(at);dest.write(blob)
            print(i,name,'ok',*details,sep='\t',flush=True)
if __name__=='__main__':main(*map(Path,sys.argv[1:]))
