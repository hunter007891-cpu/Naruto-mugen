"""Literal CNS controllers stored as non-rendering records in a technique.

The emitter never evaluates arbitrary program text. Only complete, supported
trigger forms are lowered to native operations. Offsets are in MUGEN units.
"""
import re

# Shared with branch_runtime.h, in the 'near' field of a hidden record.
HEAL,TURN_MOVE,REARM,FINISH,BOUNCE,REVERSAL,REPEAT,CHARGE,SHIFT,CHASE=range(1,11)
EVENT=54

def compact(s):
    return ''.join(s.split())

def time_window(term,duration):
    term=compact(term)
    if term=='1':return 0,duration
    if m:=re.fullmatch(r'time=\[(\d+),(\d+)\]',term):
        return int(m[1]),min(duration,int(m[2])+1)
    if m:=re.fullmatch(r'time(>=|=)(\d+)',term):
        t=int(m[2])
        return t,duration if m[1]=='>=' else min(t+1,duration)
    return None

def medical(ctrls,duration):
    for c in ctrls:
        if c.get('type')!='lifeadd' or 'triggerall' in c or 'trigger2' in c:continue
        value=compact(c.get('value',''))
        m=re.fullmatch(r'(lifemax/)?([1-9]\d{0,2})',value)
        span=time_window(c.get('trigger1',''),duration)
        if not m or not span:continue
        lo,hi=span
        if hi>lo:yield HEAL,lo,hi-lo,int(m[2]),int(bool(m[1])),0

def counter(ctrls,duration):
    for c in ctrls:
        if c.get('type')!='reversaldef':continue
        attrs=compact(c.get('reversal.attr','')).split(',')
        if attrs[0]!='sca' or not {'na','sa','ha'}.issubset(attrs):continue
        t=time_window(c.get('trigger1',''),duration)
        gate=time_window(c.get('triggerall','1'),duration)
        target=c.get('p1stateno','')
        if t and gate and target.isdigit() and 'trigger2' not in c:
            lo,hi=max(t[0],gate[0]),min(t[1],gate[1])
            if hi>lo:return int(target),(REVERSAL,lo,hi-lo,0,0,0)

def release(ctrls):
    """Map each allowed release tick to a literal destination state."""
    def choose(s,t):
        if s.isdigit():return int(s)
        m=re.fullmatch(r'ifelse\(time(>=|>|<|<=)(\d+),(\d+),(.+)\)',s)
        if not m:return None
        n=int(m[2])
        if {'>=':t>=n,'>':t>n,'<':t<n,'<=':t<=n}[m[1]]:return int(m[3])
        return choose(m[4],t)
    for c in ctrls:
        if c.get('type')!='changestate':continue
        lo=re.fullmatch(r'time>=(\d+)',compact(c.get('triggerall','')))
        button=re.fullmatch(r'command!="hold_([abc])"',compact(c.get('trigger1','')))
        hi=re.fullmatch(r'time=(\d+)',compact(c.get('trigger2','')))
        if not lo or not hi or not button or not 0<int(lo[1])<int(hi[1])<=240:continue
        paths={}
        for tick in range(int(lo[1]),int(hi[1])+1):
            target=choose(compact(c['value']),tick)
            if not target:break
            paths.setdefault(target,tick)
        else:
            if 1<len(paths)<=3:return int(lo[1]),int(hi[1]),'abc'.index(button[1]),paths

def motion_events(ctrls,clip,time):
    for c in ctrls:
        if 'triggerall' in c:continue
        trigger=c.get('trigger1','')
        at=time(trigger,clip)
        if at is not None and c.get('type')=='turn' and not any(
                a.get('type')=='posadd' and 'p2bodydist' in a.get('x','') and a.get('trigger1')==trigger for a in ctrls):
            yield SHIFT,at,1,0,0,1
        if c.get('type')=='posadd' and at is not None:
            if re.fullmatch(r'-?\d+',c.get('x','')) and not c.get('y'):
                yield SHIFT,at,1,int(c['x']),0,0
            x=re.fullmatch(r'p2bodydistx([+-]\d+)?',compact(c.get('x','')))
            y=re.fullmatch(r'p2bodydisty([+-]\d+)?',compact(c.get('y','')))
            turn=any(a.get('type')=='turn' and a.get('trigger1')==trigger for a in ctrls)
            if x and ('y' not in c or y):
                yield TURN_MOVE,at,1,int(x[1] or 0),int(y[1] or 0) if y else 0,int(turn)+2*bool(y)
        if c.get('type')=='velset' and compact(trigger) in ('movehit=1','movecontact=1'):
            if all(re.fullmatch(r'-?\d+',c.get(k,'')) for k in ('x','y')):
                yield BOUNCE,0,1,int(c['x']),int(c['y']),0

def repeat_events(ctrls,clip,time):
    # A ChangeAnim at tick T resets the animation clock to the specified
    # AIR element. Enumerate actual re-arm ticks, including trigger2.
    for c in ctrls:
        if c.get('type')!='changeanim' or 'triggerall' in c or 'elem' not in c:continue
        times=[time(v,clip) for k,v in c.items() if k.startswith('trigger')]
        if len(times)<2 or None in times or not c['elem'].isdigit():continue
        offset=time('animelem='+c['elem'],clip)
        for t in times:
            yield REPEAT,t,1,offset,0,0
        for h in ctrls:
            if h.get('type')!='hitdef':continue
            for k,v in h.items():
                if not k.startswith('trigger') or not v.startswith('animelem'):continue
                point=time(v,clip)
                if point is None or point<offset:continue
                for origin in [offset,*times]:
                    tick=origin+point-offset
                    pause=compact(h.get('pausetime',''))
                    m=re.fullmatch(r'\d+,ifelse\(time>(\d+),(\d+),(\d+)\)',pause)
                    if m:yield REARM,tick,1,int(m[2] if tick>int(m[1]) else m[3]),0,0
