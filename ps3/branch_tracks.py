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
        if 'triggerall' in c:
            if c.get('type')=='posadd' and 'y' not in c:
                span=re.fullmatch(r'p2bodydistx=\[(-?\d+),(-?\d+)\]',compact(c['triggerall']))
                minimum=re.fullmatch(r'p2bodydistx>=(-?\d+)',compact(c['triggerall']))
                dx=re.fullmatch(r'p2bodydistx([+-]\d+)',compact(c.get('x','')))
                at=time(c.get('trigger1',''),clip)
                if minimum and dx and at is not None:
                    yield BODY_MIN,at,1,int(dx[1]),0,int(minimum[1])
                if span and dx and at is not None:
                    yield BODY_SHIFT,at,1,int(dx[1]),int(span[2]),int(span[1])
            continue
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

# HitOverride tests an incoming strike against Clsn2. ReversalDef instead
# compares both Clsn1 sets, so keep their executable operations distinct.
OVERRIDE,VICTIM_LIFE,BODY_SHIFT,RELEASE=11,12,13,14

def hit_override(body,duration):
    for raw in re.split(r'(?m)^\s*\[state\b',body)[1:]:
        pairs=re.findall(r'(?m)^\s*([\w.]+)\s*=([^\n]*)',raw)
        h={k:compact(v) for k,v in pairs}
        if h.get('type')!='hitoverride' or h.get('time','1')!='1':continue
        attrs=h.get('attr','').split(',')
        if attrs[0]!='sca' or not ('aa' in attrs or {'na','sa','ha'}<=set(attrs)):continue
        if not h.get('stateno','').isdigit() or h.get('forceair','0')!='0':continue
        lo,hi,dist=0,duration,0
        for k,v in pairs:
            if not k.startswith('trigger'):continue
            if k not in ('triggerall','trigger1'):return
            for term in compact(v).split('&&'):
                if term=='1':continue
                if m:=re.fullmatch(r'p2bodydistx<(\d+)',term):dist=int(m[1])
                elif m:=re.fullmatch(r'time>=(\d+)',term):lo=max(lo,int(m[1]))
                elif m:=re.fullmatch(r'time<(\d+)',term):hi=min(hi,int(m[1]))
                else:return
        if hi>lo and dist<=1000:
            return int(h['stateno']),(OVERRIDE,lo,hi-lo,dist,int('ap' in attrs or {'np','sp','hp'}<=set(attrs)),0)

VICTIM_POWER,DEFER_COST=15,16

def effect_loop(effect,ctrls,when,period):
    """Only an explicit matching RemoveExplod may extend a looping AIR."""
    ident=effect.get('id','')
    if (effect.get('removetime')!='-1' or not ident.isdigit() or
            not 0<period<=480 or 'triggerall' in effect):return 0
    stops=[]
    for c in ctrls:
        if c.get('type')!='removeexplod' or c.get('id', '-1') not in (ident,'-1'):continue
        if [k for k in c if k.startswith('trigger')]!=['trigger1']:return 0
        end=re.fullmatch(r'time=(\d+)',compact(c['trigger1']))
        if not end:return 0
        if int(end[1])>when:stops.append(int(end[1])-when)
    return min(stops) if stops and min(stops)<=480 else 0

def victim_life(body,controller='lifeadd'):
    """Extract complete literal LifeAdd schedules for the captured target."""
    result=[]
    for raw in re.split(r'(?m)^\s*\[state\b',body)[1:]:
        pairs=re.findall(r'(?m)^\s*([\w.]+)\s*=([^\n]*)',raw)
        h={k:compact(v) for k,v in pairs}
        if h.get('type')!=controller:continue
        if not re.fullmatch(r'-[1-9]\d{0,2}',h.get('value','')) or h.get('kill','1') not in ('0','1'):return []
        terms=[(k,compact(v)) for k,v in pairs if k.startswith('trigger')]
        if len([k for k,v in terms if k=='trigger1'])!=1:return []
        lo,hi,every=0,480,0
        for k,v in terms:
            if k not in ('trigger1','triggerall'):return []
            if m:=re.fullmatch(r'time=(\d+)',v):
                lo=max(lo,int(m[1]));hi=min(hi,int(m[1]))
            elif m:=re.fullmatch(r'time>(\d+)',v):lo=max(lo,int(m[1])+1)
            elif m:=re.fullmatch(r'time<=(\d+)',v):hi=min(hi,int(m[1]))
            elif m:=re.fullmatch(r'time%([1-9]\d?)=0',v):every=int(m[1])
            else:return []
        if every:lo+=(-lo)%every
        if lo>hi or not lo or hi>=480 or (not every and hi!=lo):return []
        result.append((VICTIM_POWER if controller=="poweradd" else VICTIM_LIFE,lo,hi-lo+1,-int(h['value']),int(h.get('kill','1')),every))
    return result

PULSE,MISS,BODY_MIN,WINDOW=18,19,20,21

# P2BodyDist gates are evaluated on the original position, before PosAdd.
RANGE_POS,TRACK_VEL=28,29

def range_positions(body):
    for raw in re.split(r'(?m)^\s*\[state\b',body)[1:]:
        pairs=re.findall(r'(?m)^[ \t]*([\w.]+)[ \t]*=([^\n]*)',raw)
        h={k:compact(v) for k,v in pairs}
        if h.get('type')!='posadd':continue
        gates=[compact(v) for k,v in pairs if k.startswith('trigger')]
        if len(gates)!=2 or not re.fullmatch('time=[0-9]+',gates[1]):continue
        at=int(gates[1][5:])
        interval=re.fullmatch(r'p2bodydistx=\[(-?\d+),(-?\d+)\]',gates[0])
        bound=re.fullmatch(r'p2bodydistx([<>])(-?\d+)',gates[0])
        if interval:
            lo,hi=map(int,interval.groups())
            x=re.fullmatch(r'p2bodydistx([+-]\d+)',h.get('x',''))
            y=re.fullmatch(r'p2bodydisty([+-]\d+)',h.get('y',''))
            if x and y:yield RANGE_POS,at,2,int(x[1]),int(y[1]),lo,hi
        elif bound and all(re.fullmatch(r'-?\d+',h.get(k,'')) for k in ('x','y')):
            edge=int(bound[2])
            lo,hi=(-4096,edge-1) if bound[1]=='<' else (edge+1,4096)
            yield RANGE_POS,at,1,int(h['x']),int(h['y']),lo,hi
