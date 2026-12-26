"""Compile linked P1/P2 states without substituting a fallback attack."""
import re
from tech_timing import spawn_times, coordinate

# Passive layers only. Keep outside the type range used for moving hitboxes.
BACKDROP, SCREEN, TARGET = 50, 34, 18

def scene_length(ctrls, victim, time):
    """Only admit a complete, timed sequence with its own screen art."""
    flags={h.get('flag') for h in ctrls if h.get('type')=='assertspecial'}
    if not {'nomusic','nobardisplay'}<=flags:return 0
    if not any(h.get('type')=='posset' and h.get('trigger1')=='1' and
               h.get('x')==h.get('y')=='0' for h in victim):return 0
    for h in ctrls:
        if h.get('type')!='changestate' or h.get('value')!='0' or 'triggerall' in h:continue
        end=time(h.get('trigger1',''),[])
        if end and 0<end<=480 and any(c.get('type')=='explod' and c.get('postype')=='back'
                and c.get('removetime')==str(end) and time(c.get('trigger1',''),[])==0 for c in ctrls):
            return end
    return 0

def layers(ctrls, start, length, clips, pictures, pack, time, pair, speed):
    """Schedule literal and periodic Explods relative to the screen or P2."""
    result=[]
    for h in ctrls:
        origin=h.get('postype','p1')
        if h.get('type')!='explod' or origin not in ('back','p2'):continue
        if not h.get('anim','').isdigit() or 'triggerall' in h:continue
        a=int(h['anim'])
        if a not in clips:continue
        try:
            scale=float(h.get('scale','1').split(',')[0])
            if not 0<scale<=3:continue
            off,count=pictures(a,scale,False)
            vx,vy=map(speed,h.get('vel','0,0').split(','))
            x,y=h.get('pos','0,0').split(',')
            rx,ry=pair(h.get('random','0,0'))
            duration=int(h.get('removetime','-2'))
            priority=int(h.get('sprpriority','0'))
        except (ValueError,IndexError,KeyError,OSError,StopIteration):continue
        kind=TARGET if origin=='p2' else BACKDROP if priority<0 else SCREEN
        if h.get('facing')=='-1':kind|=8
        cycle=sum(max(1,f[3]) for f in clips[a])
        for tick in spawn_times(h,length,time,[]):
            span=min(length-tick,cycle if duration==-2 else duration)
            if not 0<span<=480 or start+tick>960:continue
            dx,jx=coordinate(x,tick);dy,jy=coordinate(y,tick)
            if rx:dx-=rx//2;jx=rx
            if ry:dy-=ry//2;jy+=ry
            if max(abs(jx),abs(jy))>1000:continue
            result.append(pack(cycle,0,0,a,kind,start+tick,span,dx,dy,vx,off,count,
                               *([0]*8),vy,jx,jy,*([0]*18)))
    return result

def bound_attack(ctrls, states, controls, clips, fields, time, anim):
    """A repeated ChangeAnim waits for the specified damaging helper."""
    for c in ctrls:
        if c.get('type')!='changeanim' or not c.get('elem','').isdigit():continue
        if c.get('value')!=str(anim):continue
        expr=''.join(c.get('trigger1','').split())
        # Normalize the inclusive starting tick of a single live helper.
        exact=re.fullmatch(r'time>=(\d+)&&numhelper\((\d+)\)=1',expr)
        if exact and int(exact[1])>0:
            expr=f'time>{int(exact[1])-1}&&numhelper({exact[2]})>0'
        m=re.fullmatch(r'time>(\d+)&&(?:numhelper\((\d+)\)>0|helper\((\d+)\),stateno=\3)',expr)
        if not m:continue
        ref=m[2] or m[3]
        if ref not in states:continue
        clip=clips.get(anim,[])
        spawn=next((time(h.get('trigger1',''),clip) for h in ctrls if h.get('type')=='helper'
                    and h.get('stateno')==ref and not h.get('triggerall')),None)
        if spawn is None:continue
        child=controls(states[ref])
        if not any(h.get('type')=='hitdef' and re.match(r'[1-9]',h.get('damage','')) for h in child):continue
        end=next((time(h.get('trigger1',''),[]) for h in child if h.get('type')=='changestate'
                  and not h.get('triggerall') and re.fullmatch(r'time\s*=\s*\d+',h.get('trigger1',''))),None)
        if not end:
            air=fields(states[ref].split('[')[0]).get('anim','')
            if not air.isdigit() or not any(h.get('type')=='destroyself' and
                 ''.join(h.get('trigger1','').split())=='animtime=0' for h in child):continue
            end=sum(max(1,r[3]) for r in clips.get(int(air),[]))
        cond=''.join(c.get('triggerall','').split())
        if cond and cond!='numhelper('+ref+')>0':
            stop=re.fullmatch(r'time<(\d+)',cond)
            if not stop:continue
            end=min(end,int(stop[1])-spawn)
        elem=int(c['elem'])-1
        if end and 0<=elem<len(clip) and int(m[1])<spawn+end<=400:
            return elem,int(m[1])+1,spawn+end

def landing(ctrls, states, controls, time, clip=()):
    """Require a timed jump and an explicit ground reset by the next state."""
    for c in ctrls:
        if c.get('type')!='changestate' or 'trigger2' in c:continue
        pos=re.fullmatch(r'posy>=(-?\d+)',''.join(c.get('trigger1','').split()))
        gate=re.fullmatch(r'time>=(\d+)',''.join(c.get('triggerall','').split()))
        target=c.get('value','')
        combined=re.fullmatch(r'time>(\d+)&&posy>=(-?\d+)',''.join(c.get('trigger1','').split()))
        if combined and 'triggerall' not in c and clip:
            lo,height=int(combined[1])+1,int(combined[2])
        elif pos and gate:
            lo,height=int(gate[1]),int(pos[1])
        else:continue
        if target not in states or not -250<=height<=0 or not 0<lo<100:continue
        if not any(h.get('type')=='posset' and h.get('y')=='0' and time(h.get('trigger1',''),[])==0
                   for h in controls(states[target])):continue
        for h in ctrls:
            if h.get('type')!='velset' or not re.fullmatch(r'-\d+',h.get('y','')) or 'triggerall' in h:continue
            tick=time(h.get('trigger1',''),clip)
            if tick and tick<lo:return lo,height,int(target),tick,h['y']

def resolve_loops(ctrls, zero_offsets):
    """An AIR offset can be omitted only for an unassigned startup variable."""
    out=[]
    for c in ctrls:
        m=re.fullmatch(r'(\d+)\+var\((\d+)\)',''.join(c.get('value','').split()))
        if c.get('type')=='changeanim' and m and int(m[2]) in zero_offsets:
            c={**c,'value':m[1]}
        out.append(c)
    return out


def jump_clip(ctrls, anim, clip):
    """ChangeAnim can hold a particular AIR element over a range of ticks."""
    spans = []
    for c in ctrls:
        if c.get('type') != 'changeanim' or c.get('value') != str(anim) or 'triggerall' in c:
            continue
        trigger = ''.join(c.get('trigger1', '').split())
        m = re.fullmatch(r'time=(?:\[(\d+),(\d+)\]|(\d+))', trigger)
        if not m or c.get('elem') != str(len(spans)+1):
            return clip
        spans.append((int(m[1] or m[3]), int(m[2]) if m[2] else None))
    if not clip or len(spans) != len(clip) or spans[0][0] != 0:
        return clip
    out = []
    for j, (start, stop) in enumerate(spans[:-1]):
        end = spans[j+1][0]
        if end <= start or (stop is not None and stop != end-1):
            raise ValueError('nonconsecutive ChangeAnim')
        out.append((*clip[j][:3], end-start, *clip[j][4:]))
    return out + [clip[-1]]


def jump_ops(ctrls, clip, time, duration, start, head, cost):
    """Compile the authored mid-air controllers independently of animation age."""
    for c in ctrls:
        if 'triggerall' in c:
            continue
        trigger = c.get('trigger1','')
        at = time(trigger, clip)
        if at is None or at >= duration:
            continue
        span = duration-at if '>=' in trigger or trigger == '1' else 1
        if c.get('type') == 'playerpush' and c.get('value') == '0':
            yield 24, start+at, span, 0, 0, 0
        if c.get('type') != 'velset':
            continue
        x = ''.join(c.get('x','').split())
        match = re.fullmatch(r'ifelse\(p2bodydistx(<=?)(\d+),([\d.]+),([\d.]+)\)', x)
        if match:
            threshold = int(match[2])*4 - int(match[1]=='<')
            yield 22, start+at, 1, round(float(match[3])*1000), round(float(match[4])*1000), threshold
        if re.fullmatch(r'[1-9]\d*',c.get('y','')):
            yield 23, start+at, span, int(c['y']), 0, 0
    delta = int(head.get('poweradd','0'))
    if not start and delta and delta > -cost:
        yield 25, 0, 1, cost+delta, 0, 0
