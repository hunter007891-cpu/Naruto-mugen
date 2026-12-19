"""Compile shared KageBunshin controllers from the fighter's own CNS and AIR.
Template parts never extend the caster's animation or hit the opponent by themselves.
"""
import re
from motion import fields,hit_values,impact,reaction
from tech_timing import dynamic_damage,spawn_times

def helpers(states,root,clips,pictures,controls,pack,time,pair,speed):
    def group(n,k):
        return [h for h in controls(states.get(str(n),'')) if h.get('type')==k]
    seeds=[h for h in group(root,'helper') if h.get('stateno')=='15002']
    waves=[h for h in group(root,'helper') if h.get('stateno')=='3250' and h.get('postype')=='left']
    if not seeds and not waves:return []
    def head(n):return fields(states[str(n)].split('[')[0])
    def part(n,anim,kind=64,at=0,pos=(0,0),element=1,scale=1,window=(0,0)):
        clip=clips[anim][element-1:]
        off,count=pictures(anim,scale,kind in (67,68),element-1)
        length=sum(max(1,c[3]) for c in clip)
        if not 0<length<=480:raise ValueError
        vx,vy=map(speed,(head(n).get('velset','0,0')+',0').split(',')[:2])
        events=[]
        for c in group(n,'velset'):
            t=time(c.get('trigger1',''),clip)
            if t is None:continue
            for axis in ('x','y'):
                if axis not in c:continue
                v=speed(c[axis])
                if t:events.append([t,v,2 if axis=='y' else 0])
                elif axis=='x':vx=v
                else:vy=v
        vals=(0,0,0,0)
        push=lift=delta=pause=0
        if kind in (67,68):
            body=states[str(n)]
            hit=group(n,'hitdef')[0]
            vals=hit_values(body,False)
            if not vals[0]:
                dmg,chip,delta=dynamic_damage(hit['damage'])
                vals=(dmg,chip,*vals[2:])
            if not vals[0] or not any(c[5] for c in clip):raise ValueError
            push=impact(body)[0];lift=reaction(body,0)[2]
            pause=int(hit['pausetime'].split(',')[1])
        ev=[v for row in (events+[[-1,0,0]]*4)[:4] for v in row]
        return pack(*window,1,n,kind,at,length,*pos,vx,off,count,*vals,push,lift,0,0,vy,0,0,0,delta,pause,0,0,*ev,int(bool(vals[0])))
    smoke=group(15001,'explod')[0]
    out=[part(15001,int(smoke['anim']),66,pos=pair(smoke['pos']),scale=float(smoke['scale'].split(',')[0]))]
    if waves:
        expr=re.sub(r'\s+','',head(3250)['anim'])
        if expr!='ifelse(random<500,650,ifelse(random<50,630,ifelse(random<500,640,650)))':return []
        if {h['facing'] for h in waves}!={'1','-1'}:return []
        for h in waves:
            if spawn_times(h,320,time,[])!=list(range(30,300,5)):return []
        for anim in (650,630,640):out.append(part(3250,anim,68,30,window=(300,5)))
        return out
    if not group(15000,'hitoverride'):return []
    change=group(15002,'changeanim')[0]
    for h in seeds:
        at=time(h['trigger1'],[])
        if not at or h.get('postype','p1')!='p1':return []
        out.append(part(15002,int(change['value']),65,at,pair(h['pos']),int(change['elem'])))
    out.append(part(15000,0))
    for n in (15020,15040,15105,15106):
        out.append(part(n,int(head(n)['anim'])))
    for h in group(15000,'changestate'):
        n=int(h['value'])
        if n<=15105 or not group(n,'hitdef'):continue
        anim=head(n).get('anim') or group(n,'changeanim')[0]['value']
        alt=re.fullmatch(r'ifelse\(random\s*<\s*500,(\d+),(\d+)\)',anim)
        chance=re.search(r'random\s*=\s*\[(\d+),\s*(\d+)\]',h['trigger1'])
        if not chance:continue
        for a in alt.groups() if alt else [anim]:
            out.append(part(n,int(a),67,window=tuple(map(int,chance.groups()))))
    return out
