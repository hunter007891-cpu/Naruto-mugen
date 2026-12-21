"""Build the B,B movement bank from the selected DEF, common states, AIR and SND."""
from pathlib import Path
import re,struct,sys,zlib
from collections import Counter
from combat_assets import SFF,actions
from combat_cues import samples
from hud import bank
from movement import loop_points
from cancels import definition,field,blocks,read,sources
from techniques import controls,time
from form_rules import form_matches

def require(ok,why):
    if not ok:raise ValueError(why)

def frames(air,nums,sff,fxscale):
    flags={}
    clips=actions(air,True,blend_flags=flags,first=True)
    loops=loop_points(air.read_text('latin1'))
    data=bytearray()
    index=bytearray()
    rows=[]
    cache={}
    for slot,anim in enumerate(nums):
        clip=clips.get(anim,[])
        require(0<len(clip)<=32,'AIR '+str(anim))
        loop=loops.get(anim,0)
        for j,(key,x,y,t,flip,_,hurt) in enumerate(clip):
            if min(key)<0:
                # AIR group -1 deliberately has no sprite, but still has duration and Clsn.
                if None not in cache:
                    cache[None]=len(data),1,1,0,0
                    data.extend(bytes(4))
                key=None
            if key not in cache:
                im,ax,ay=sff.sprite(key)
                box=im.getbbox()
                require(box,'empty '+str(key))
                im=im.crop(box)
                ax-=box[0];ay-=box[1]
                if slot==2 and fxscale!=(1000,1000):
                    mx,my=[v/1000 for v in fxscale]
                    im=im.resize((max(1,round(im.width*mx)),max(1,round(im.height*my))),3)
                    ax=round(ax*mx);ay=round(ay*my)
                cache[key]=len(data),im.width,im.height,ax,ay
                data.extend(im.tobytes())
            at,w,h,ax,ay=cache[key]
            boxes=[v for l,u,r,b in hurt for v in (min(l,r),min(u,b),max(l,r),max(u,b))]
            require(len(boxes)<=64,'Clsn2')
            mode=flags.get((anim,j),0) if slot==2 else 0
            rows.append(struct.pack('>I8h128x64h',at,w,h,x+(ax-w if flip else -ax),y-ay,
                         max(1,t),int(flip)|mode,0,len(hurt),*(boxes+[0]*(64-len(boxes)))))
            if t<0:
                require(j==len(clip)-1,'infinite frame')
                loop=j
        index.extend([len(clip),loop])
    return bytes(index)+b''.join(rows)+data,clips[nums[0]],len(data)

def compile_dash(folder,room):
    files,d=definition(folder)
    def file(k):return files[field(d,k).strip('"')]
    cmd,cns=sources(folder)
    common=read(file('stcommon'))
    windows=[int(field(b,'time')) for b in re.split(r'(?m)^\s*\[command\]',cmd)[1:]
             if field(b,'name')=='"bb"' and field(b,'command').replace(' ','')=='b,b']
    require(len(windows)==1 and 0<windows[0]<=60,'command')
    choices=[field(b,'value') for b in blocks(cmd) if field(b,'type')=='changestate'
             and re.search(r'command\s*=\s*"bb"',b) and form_matches(folder.name,b,0)]
    require(choices and choices[0].isdigit(),'CMD gate')
    state=choices[0]
    found=re.search(r'(?ms)^\s*\[statedef\s+'+state+r'\s*\](.*?)(?=^\s*\[statedef|\Z)',cns+'\n'+common)
    require(found,'state '+state)
    body=found[1]
    ctrl=controls(body)
    def of(kind):return [b for b in ctrl if b.get('type')==kind]
    require(all(b.get('type') in ('velset','changeanim','playsnd','ctrlset','statetypeset','changestate','explod') for b in ctrl),'controller '+state)
    def number(v):
        # Startup variant with an unset offset uses the base animation.
        return int(re.sub(r'\s*\+\s*\(?var\(11\)\)?$','',v))
    ground=number(field(body,'anim'))
    air=ground
    for a in of('changeanim'):
        if 'prevstateno' in a.get('triggerall',''):air=number(a['value'])
    speeds=of('velset')
    v=[(b.get('x'),b.get('y'),b['trigger1'].replace(' ','')) for b in speeds]
    if v==[('-6','-2','time=2'),('-5','-4','time=2')]:
        require(any(time(b['trigger1'],[])==2 and b['value']=='1' for b in of('ctrlset')),'ctrl')
        require(any(b['value']=='52' and 'posy>=-1' in b['trigger1'].replace(' ','') for b in of('changestate')),'landing')
        require(any(b['value']=='50' and time(b['trigger1'],[])==15 for b in of('changestate')),'air exit')
        mode=1
    else:
        require(len(v)==3 and v[0][2]=='animelem=2' and v[1]==(None,'-2','animelem=2')
                and v[2]==('-2',None,'animelem=3') and int(v[0][0])<0,'velocity')
        require(any(b['trigger1'].replace(' ','')=='ifelse(statetype=a,time=13,animtime=0)' for b in of('changestate')),'exit')
        mode=2
    effects=of('explod')
    require(1<=len(effects)<=2,'explod')
    fx=effects[0]
    require(all(e['anim']==fx['anim'] and 'triggerall' not in e for e in effects),'conditional fx')
    nums=ground,air,int(fx['anim'])
    sx,sy=[round(float(k)*1000) for k in fx.get('scale','1,1').split(',')]
    require(0<sx<=2000 and 0<sy<=2000,'scale')
    blob,clip,pixels=frames(file('anim'),nums,SFF(file('sprite')),(sx,sy))
    require(pixels<=room,'pixel budget')
    first=time(speeds[0]['trigger1'],clip)
    second=time(speeds[-1]['trigger1'],clip)
    if mode==2:require(first<second and min(f[3] for f in clip)>0,'AIR timing')
    snd=of('playsnd')
    require(len(snd)<=1,'sound gates')
    audio=b'';soundAt=-1
    if snd:
        soundAt=time(snd[0]['trigger1'],clip)
        pair=tuple(map(int,snd[0]['value'].lstrip('s').split(',')))
        audio=samples(bank(file('sound'))[pair])
        require(0<len(audio)<=64000,'sound length')
    meta=[mode,windows[0],first,second,int(v[-1][0])*4000,int(v[0][0])*4000,
          soundAt,len(audio)//2,int(fx.get('facing','1')),int(fx.get('bindtime','1')),sx,sy]
    for e in effects:meta.extend((time(e['trigger1'],clip),*map(int,e.get('pos','0,0').split(','))))
    if len(effects)==1:meta.extend((-1,0,0))
    require(None not in meta,'nonliteral time')
    return struct.pack('>18i',*meta)+audio+blob,(state,*nums,*meta[:8])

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
