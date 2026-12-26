"""Compile literal parent-bound effects and timed hits without evaluating CNS."""
import math
import re
from PIL import Image

def resolve_form(body,powered):
    number=r'(-?(?:\d+(?:\.\d*)?|\.\d+))'
    return re.sub(r'ifelse\(\s*parent,\s*var\(2\)\s*=\s*1\s*,\s*'+number+r'\s*,\s*'+number+r'\s*\)',
                  lambda m:m[1 if powered else 2],body)

def compact(v):
    return re.sub(r'\s+','',v)

def pulse(hit):
    """Require a shared phase boundary for launch, fall and victim pause."""
    period=re.fullmatch(r'time%([1-9]\d*)=0',compact(hit.get('trigger1','')))
    if not period or compact(hit.get('trigger2',''))!='time=0' or 'triggerall' in hit:return
    test=r'ifelse\(parent,time>=(\d+),'
    vel=compact(hit.get('ground.velocity',''))
    if vel!=compact(hit.get('air.velocity','')):return
    xy=re.fullmatch(test+r'(-?\d+),0\),'+test+r'(-?\d+),0\)',vel)
    stop=re.fullmatch(r'(\d+),'+test+r'(\d+),(\d+)\)',compact(hit.get('pausetime','')))
    fall=re.fullmatch(test+r'1,0\)',compact(hit.get('fall','')))
    if not xy or not stop or not fall or not xy[1]==xy[3]==stop[2]==fall[1]:return
    if hit.get('fall.recover')!='0':return
    return tuple(map(int,(period[1],xy[1],xy[2],xy[4],stop[3],stop[4])))

def early_exit(c):
    if c.get('type')!='changestate' or 'triggerall' in c:return
    m=re.fullmatch(r'helper\((\d+)\),movecontact=0&&time>=(\d+)',compact(c.get('trigger2','')))
    if m:return tuple(map(int,m.groups()))

def spin(ctrls):
    # A rotating sprite and its collision sibling have different origins.
    if not any(c.get('type')=='trans' and c.get('trans')=='add' and c.get('trigger1')=='1' for c in ctrls):return
    for c in ctrls:
        if c.get('type')!='angledraw' or c.get('trigger1')!='1':continue
        scale=compact(c.get('scale','')).split(',')
        angle=re.fullmatch(r'(-?\d+)([+-])\(time\*(\d+)\)',compact(c.get('value','')))
        if angle and len(scale)==2 and scale[0]==scale[1] and re.fullmatch(r'\d*\.?\d+',scale[0]):
            return float(scale[0]),int(angle[1]),int(angle[2]+angle[3])

def rotations(sff,key,scale,start,step,duration):
    """Rotate around the SFF axis once at compile time. Share repeated phases."""
    src,x,y=sff.sprite(key)
    radius=math.ceil(scale*math.hypot(max(x,src.width-x),max(y,src.height-y)))
    if not 0<radius<=128 or not 0<duration<=256:raise ValueError('rotation budget')
    side=2*radius
    for tick in range(duration):
        angle=(start+step*tick)%360
        c=math.cos(math.radians(angle))/scale
        s=math.sin(math.radians(angle))/scale
        transform=(c,-s,x-radius*(c-s),s,c,y-radius*(c+s))
        yield angle,side,lambda t=transform:src.transform((side,side),Image.Transform.AFFINE,t,Image.Resampling.BICUBIC).tobytes()

def repeat_tail(ctrls,anim,clip,states,controls):
    """ChangeAnim loops a suffix while a timed helper is in its first state."""
    for c in ctrls:
        if c.get('type')!='changeanim' or c.get('value')!=str(anim):continue
        m=re.fullmatch(r'time>(\d+)&&timemod=(\d+),0&&helper\((\d+)\),stateno=\3',compact(c.get('trigger1','')))
        if not m or compact(c.get('triggerall',''))!='numhelper('+m[3]+')>0':continue
        child=m[3]
        spawn=next((compact(h.get('trigger1','')) for h in ctrls if h.get('type')=='helper'
                    and h.get('stateno')==child and h.get('id',child)==child),'')
        ticks=next((compact(h.get('trigger1','')) for h in controls(states.get(child,'')) if h.get('type')=='changestate'),'')
        if not all(re.fullmatch('time=[0-9]+',t) for t in (spawn,ticks)):continue
        if not c.get('elem','').isdigit():continue
        elem=int(c['elem'])-1
        step=int(m[2])
        if not step or not 0<=elem<len(clip) or sum(f[3] for f in clip[elem:])!=step:continue
        start=int(spawn[5:])
        first=((max(int(m[1])+1,start)+step-1)//step)*step
        stop=start+int(ticks[5:])
        if not 0<first<sum(f[3] for f in clip) or not first<stop<=470:continue
        frames=[]
        t=0
        for j,f in enumerate(clip):
            if t>=first:break
            frames.append((j,min(f[3],first-t)))
            t+=f[3]
        for _ in range(first,stop,step):
            frames.extend((j,clip[j][3]) for j in range(elem,len(clip)))
        if len(frames)<=256:return frames
