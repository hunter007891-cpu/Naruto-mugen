"""Closed subset of CNS expressions for motion, repeated helpers and HitDef."""
import re
MAX_PARTS=128

def spawn_times(h,duration,time,clip):
    expr=h.get('trigger1','')
    expr=re.sub(r"^time *% *([0-9]+) *= *0(?= *&&|$)",r"timemod=\1,0",expr)
    # A disjunction of literal event times fires once for each distinct tick.
    # Reject the whole set if any alternative depends on an unknown condition.
    if '||' in expr:
        parts=[s.strip() for s in expr.split('||')]
        if not all(re.fullmatch(r'(?:time|animelem)\s*=\s*\d+',s) for s in parts):return []
        return sorted({t for s in parts if (t:=time(s,clip)) is not None and t<=duration})[:96]
    def boundary(m):
        tick=time('animelem='+m[1],clip)
        return 'time'+m[2]+str(tick)
    expr=re.sub(r'animelemtime\((\d+)\)\s*(>=|<)\s*0\b',boundary,expr)
    tick=time(expr,clip)
    if tick is not None:return [tick] if 0<=tick<=duration else []
    # Only unroll bounded windows. Never turn a conditional helper into a loop.
    expr=re.sub(r'\s+','',expr+'&&'+h.get('triggerall','')).strip('&')
    interval=0;lo=0;hi=min(480,duration);phase=0
    for term in expr.split('&&'):
        if m:=re.fullmatch(r'timemod=(\d+),(\d+)',term):
            interval,phase=map(int,m.groups())
        elif m:=re.fullmatch(r'time=\[(\d+),(\d+)\]',term):
            lo=max(lo,int(m[1]));hi=min(hi,int(m[2]))
        elif m:=re.fullmatch(r'time([<>]=?)(\d+)',term):
            if m[1][0]=='>':lo=max(lo,int(m[2])+(m[1]=='>'))
            else:hi=min(hi,int(m[2])-(m[1]=='<'))
        else:return []
    if not interval:return []
    return [t for t in range(lo,hi+1) if t%interval==phase][:96]

def coordinate(expr,tick):
    # Return base and signed random modulus, kept for the runtime RNG.
    s=re.sub(r'[\s()]','',expr)
    m=re.fullmatch(r'(-?\d+)(?:([+-])time\*(\d+))?(?:([+-])random%(\d+))?',s)
    if not m:return 0,0
    x=int(m[1])+(-1 if m[2]=='-' else 1)*tick*int(m[3] or 0)
    return x,(-1 if m[4]=='-' else 1)*min(1000,int(m[5] or 0))

def fall_time(h,y,vy):
    if vy<=0:return
    expr=re.sub(r'\s+','',h.get('trigger1',''))
    if m:=re.fullmatch(r'posy(>=|>)(-?\d+)',expr):
        distance=4000*(int(m[2])-y)+(m[1]=='>')
        return max(1,(distance+vy-1)//vy)

def super_pause(ctrls):
    for h in ctrls:
        if h.get('type')!='superpause' or re.sub(r'\s+','',h.get('trigger1','')) not in ('time=0','!time'):continue
        ticks=h.get('time','0');move=h.get('movetime','0')
        if ticks.isdigit() and move.isdigit() and int(ticks)<=480:
            return int(ticks),min(int(move),int(ticks)),int(h.get('unhittable','1')!='0'),int(h.get('darken','1')!='0')
    return 0,0,0,0

def dynamic_damage(expr):
    m=re.fullmatch(r'(\d+)\+random%(\d+)(?:,(\d+))?',re.sub(r'[\s()]','',expr))
    if m and 0<int(m[1])<=999 and 0<int(m[2])<=1000:
        return int(m[1]),int(m[3] or '0'),int(m[2])
    return 0,0,0

def base_expressions(text,name):
    # Only replace known startup variables, no evaluation of arbitrary scripts.
    if name=='G6_Tsunade':
        text=re.sub(r'(?m)^(\s*anim\s*=\s*\d+)\s*\+\s*var\(11\)\s*$',r'\1',text)
    if name=='Nagato':
        text=re.sub(r'ifelse\(\s*(?:root,\s*)?var\(2\)\s*=\s*1\s*,\s*\d+\s*,\s*(\d+)\s*\)',r'\1',text)
        text=text.replace('ifelse(var(2) = 1,timemod = 3,0,timemod = 6,0)','timemod = 6,0')
    return text

def background_fx(ctrls):
    # A common authored BGPalFX uses the same variable for all RGB channels.
    for h in ctrls:
        if h.get('type')!='bgpalfx':continue
        parts=[x.strip() for x in h.get('add','').split(',')]
        if len(parts)!=3 or len(set(parts))!=1:continue
        v=re.fullmatch(r'var\((\d+)\)',parts[0])
        if not v:continue
        initial=step=at=0
        for c in ctrls:
            if c.get('v')!=v[1]:continue
            tick=re.sub(r'\s+','',c.get('trigger1',''))
            value=c.get('value','')
            if not re.fullmatch('-?[0-9]+',value):continue
            if c.get('type')=='varset' and tick=='time=0':initial=int(value)
            if c.get('type')=='varadd' and (m:=re.fullmatch(r'time>=(\d+)&&var\(\d+\)<0',tick)):
                step=int(value);at=int(m[1])
        if -255<=initial<0 and 0<step<=255 and at<=480:return -initial,at,step
    return 0,0,0
