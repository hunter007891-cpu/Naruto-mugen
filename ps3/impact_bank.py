"""Export HitDef colour, sparks and target-bound contact Explods for the installed banks."""
from pathlib import Path
import math, re, struct, sys, zlib
from PIL import Image
from capture_pose import sequence, victim_frame
from techniques import controls, definition, field, sources, actions, SFF, FORMS, pack
from patch_banks import groups, write_record

def compact(v):
    return ''.join(v.split())

def numbers(v,n,low=-1024,high=1024):
    parts=compact(v).split(',')
    if len(parts)!=n or not all(re.fullmatch(r'[+-]?\d+',p) for p in parts):raise ValueError(v)
    result=list(map(int,parts))
    if min(result)<low or max(result)>high:raise ValueError(v)
    return result

def palette(c):
    duration=compact(c.get('palfx.time','0'))
    delay=0
    expr=re.fullmatch(r'ifelse\(time>(\d+),(\d+),0\)',duration)
    if expr:delay=int(expr[1])+1;duration=expr[2]
    return [*numbers(duration,1,0,3600),*numbers(c.get('palfx.add','0,0,0'),3),
            *numbers(c.get('palfx.mul','256,256,256'),3,0),
            *numbers(c.get('palfx.sinadd','0,0,0,0'),4),
            *numbers(c.get('palfx.invertall','0'),1,0,1),
            *numbers(c.get('palfx.color','256'),1,0,256),delay]

def timed_launch(hit):
    # Only re-arm a literal, unconditional HitDef with a matching exit velocity.
    vel=compact(hit.get('ground.velocity',''))
    m=re.fullmatch(r'(-?\d+),ifelse\(time>=(\d+),(-?\d+),0\)',vel)
    if (not m or compact(hit.get('air.velocity',''))!=vel or
        compact(hit.get('fall',''))!='ifelse(time>='+m[2]+',1,0)' or
        hit.get('fall.recover')!='0' or hit.get('trigger1')!='1' or
        hit.get('hitonce','0')!='0' or 'triggerall' in hit):return [0]*3
    return [int(m[2]),int(m[1]),int(m[3])]

def compile_profile(folder,ids,profile,additional=None):
    _,text=sources(folder)
    sections=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*(?:,[^\]\n]*)?\]',text)
    states={}
    for k,v in zip(sections[1::2],sections[2::2]):states.setdefault(int(k),v)
    files,d=definition(folder)
    def resource(key):return files[field(d,key).strip('"')]
    modes={}
    clips=actions(resource('anim'),True,blend_flags=modes,first=True)
    sff=SFF(resource('sprite'))
    pictures={};data=bytearray();frames=[];animations={};table=[];rows=[]
    def get_anim(a,scale=1.0,life=480):
        # Cache identical cropped frames. Bound effects can only display
        # elements before their explicit RemoveTime, including the final partial one.
        if (a,scale,life) in animations:return animations[a,scale,life]
        if not a in clips:
            print(profile,'missing AIR',a,file=sys.stderr)
            return 0
        for cap in (512,160,120,96,72,56):
            start,used=len(frames),len(data)
            elapsed=0
            try:
                for j,(key,dx,dy,t,flip,*_) in enumerate(clips[a]):
                    if elapsed>=life:break
                    if not 1<=t<=480:raise ValueError('AIR element')
                    elapsed+=t
                    # Reuse a texture sampled at a different CNS scale if
                    # another effect uses the exact same local SFF key.
                    ident=next((k for k in pictures if k[0]==key and k[3]==flip), (key,scale,cap,flip))
                    if ident not in pictures:
                        if key[0]<0:im,x,y=Image.new('RGBA',(1,1)),0,0
                        else:im,x,y=sff.sprite(key)
                        bounds=im.getbbox()
                        if not bounds:
                            im=Image.new('RGBA',(1,1));x=y=0
                        else:
                            x-=bounds[0];y-=bounds[1];im=im.crop(bounds)
                        if flip:
                            x=im.width-x
                            im=im.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
                        ratio=min(scale,cap/max(im.size))
                        size=tuple(max(1,round(v*ratio)) for v in im.size)
                        if size!=im.size:im=im.resize(size,Image.Resampling.LANCZOS)
                        pictures[ident]=len(data),*size,x,y,round(scale/ratio*1000)
                        data.extend(im.tobytes())
                    off,w,h,u,v,ratio=pictures[ident]
                    ratio=round(ratio*scale/ident[1])
                    frames.append(pack(off,w,h,round((dx-u)*scale*4),round((dy-v)*scale*4),t,modes.get((a,j),0),ratio))
                n=len(frames)-start
                if not 0<n<=128 or len(frames)>512:raise ValueError('too many frames')
                if len(data)<=2097152:
                    if cap<512:print(profile,'resampled',a,cap,file=sys.stderr)
                    animations[a,scale,life]=start+1+(n<<10)
                    return animations[a,scale,life]
            except (KeyError,ValueError,IndexError,OSError) as err:
                print(profile,'unavailable',a,err,file=sys.stderr)
                cap=56
            del frames[start:];del data[used:]
            for k in list(pictures):
                if pictures[k][0]>=used:del pictures[k]
            if cap==56:break
        print(profile,'omitted',a,file=sys.stderr)
        return 0
    if additional is not None:
        return [get_anim(anim,scale) for anim,scale in additional],frames,data
    for n in sorted(ids):
        cs=controls(states.get(n,''))
        hits=[c for c in cs if c.get('type')=='hitdef']
        if not hits:continue
        c=hits[0]
        try:pal=palette(c)
        except ValueError as e:
            print(profile,n,'invalid palette',e,file=sys.stderr)
            pal=palette({})
        try:xy=numbers(c.get('sparkxy','0,0'),2)
        except ValueError:xy=None
        def spark(key):
            match=re.fullmatch(r's(\d+)',compact(c.get(key,'')))
            return get_anim(int(match[1])) if match and xy else 0
        hit,guard=spark('sparkno'),spark('guard.sparkno')
        bound=[0]*6
        for e in cs:
            if e.get('type')!='explod' or e.get('postype')!='p2' or e.get('bindtime')!='-1':continue
            if compact(e.get('trigger1',''))!='movehit=1' or not e.get('id','').isdigit():continue
            if compact(e.get('triggerall',''))!='numexplod('+e['id']+')=0':continue
            if e.get('removeongethit','0')!='0' or e.get('ownpal')!='1':continue
            try:
                sx,sy=map(float,e.get('scale','1,1').split(','))
                if not 0<sx<=1 or sy!=sx:continue
                x,y=numbers(e.get('pos','0,0'),2)
                face=int(e.get('facing','1'))
                lifetime=compact(e['removetime'])
                match=re.fullmatch(r'ifelse\(movehit,(\d+),\d+\)',lifetime)
                life=int(match[1] if match else lifetime)
                if abs(face)!=1 or not 0<life<=480:continue
                ref=get_anim(int(e['anim']),sx,life)
                if ref:bound=[ref,int(e['id']),x,y,face,life];break
            except (ValueError,KeyError):continue
        try:stop=numbers(c['guard.pausetime'],2,0,90)
        except (KeyError,ValueError):stop=[-1,-1]
        launch=timed_launch(c)
        if not (pal[0] or hit or guard or bound[0] or stop[0]>=0 or launch[0]):continue
        table.append(pack(n,*pal,hit,guard,*(xy or (0,0)),*bound,*stop,*launch))
        rows.append((profile,folder.name,n,pal[0],c['sparkno'] if hit else '-',
                     c['guard.sparkno'] if guard else '-',bound[1],stop[0],launch[0]))
    assert len(table)<=128 and all(len(row)==30*4 for row in table)
    grab=sequence(states,ids,controls,compact)
    victim=victim_frame(folder,profile,clips,sff,data)
    if grab[0]:print('capture',profile,*grab,file=sys.stderr)
    if victim[1]:print('pose',profile,*victim[:6],file=sys.stderr)
    raw=pack(profile,len(table),len(frames),*grab,*victim)+b''.join(table+frames)+data
    return zlib.compress(raw,6),rows,len(data)

def main(root,base,tech,out):
    slots=sys.stdin.read().splitlines()
    rows=groups(tech.read_text().splitlines())
    crc=[];peak=0
    print('id','folder','state','palfx','spark','guard','explod','guardPause','rearmAt',sep='\t')
    with (out/'impact3911.bin').open('wb') as bank:
        bank.write(bytes(139*8))
        for i in range(139):
            k=i if i<134 else FORMS[i-134][0]
            folder=root/'chars'/slots[k].split('\t')[1]
            ids=set(struct.unpack_from('>13i',(base/f'm{k}.bin').read_bytes(),252))
            for r in rows[i]:
                if r[5].isdigit():ids.update(map(int,r[6].split(',')))
            blob,log,size=compile_profile(folder,ids,i)
            for r in log:print(*r,sep='\t')
            peak=max(peak,size)
            write_record(bank,i,blob)
            crc.append(zlib.crc32(blob))
    print('max bytes',peak,file=sys.stderr)
    with (out/'impact_ids.h').open('w') as f:
        print('// Generated from the PC DEF/CNS/AIR/SFF dependencies by impact_bank.py.',file=f)
        print('static const unsigned impactCRC[139]={',file=f)
        for i in range(0,139,8):print(','.join('0x%08x'%x for x in crc[i:i+8])+',',file=f)
        print('};',file=f)
        print('static const short impactSin[1025]={',file=f)
        for j in range(0,1025,16):
            print(','.join(str(round(32767*math.sin(math.pi*x/2048))) for x in range(j,min(j+16,1025)))+',',file=f)
        print('};',file=f)
if __name__=='__main__':main(*map(Path,sys.argv[1:]))
