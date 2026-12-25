"""Compile shared KageBunshin controllers from the fighter's own CNS and AIR.
Template parts never extend the caster's animation or hit the opponent by themselves.
"""
import re
from motion import fields,hit_values,impact,reaction
from tech_timing import dynamic_damage,spawn_times

def helpers(states,root,clips,pictures,controls,pack,time,pair,speed,extended=False):
    def group(n,k):
        return [h for h in controls(states.get(str(n),'')) if h.get('type')==k]
    seeds=[h for h in group(root,'helper') if h.get('stateno')=='15002']
    waves=[h for h in group(root,'helper') if h.get('stateno') in ('3050','3150','3250') and h.get('postype')=='left']
    if not seeds and not waves:return []
    def head(n):return fields(states[str(n)].split('[')[0])
    def part(n,anim,kind=64,at=0,pos=(0,0),element=1,scale=1,window=(0,0),policy=(0,0,0),life=0,span=0):
        clip=clips[anim][element-1:]
        off,count=pictures(anim,scale,kind in (67,68),element-1)
        length=span or sum(max(1,c[3]) for c in clip)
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
        return pack(*window,1,n,kind,at,length,*pos,vx,off,count,*vals,push,lift,0,life,vy,*policy,delta,pause,0,0,*ev,int(bool(vals[0])))
    if extended and seeds:
        from summon_rules import compile_summon
        return compile_summon(group,head,part,seeds,time,pair)
    if extended and waves and not group(15001,'explod'):
        # Some folders only have an entry Explod on the airborne attacker.
        smoke=next(c for c in group(waves[0]['stateno'],'explod') if
                   c.get('postype')=='p1' and time(c.get('trigger1',''),[])==0)
    else:
        smoke=group(15001,'explod')[0]
    if extended and '15001' not in states:
        out=[part(int(waves[0]['stateno']),int(smoke['anim']),66,pos=pair(smoke['pos']),
                  scale=float(smoke['scale'].split(',')[0]),window=(-1,0))]
    else:
        out=[part(15001,int(smoke['anim']),66,pos=pair(smoke['pos']),scale=float(smoke['scale'].split(',')[0]))]
    if waves:
        wave=int(waves[0]['stateno'])
        expr=re.sub(r'\s+','',head(wave)['anim'])
        choice=re.fullmatch(r'ifelse\(random<500,(\d+),ifelse\(random<50,(\d+),ifelse\(random<500,(\d+),(\d+)\)\)\)',expr)
        if not choice or len(waves)!=2 or waves[1]['stateno']!=str(wave):return []
        if {h['facing'] for h in waves}!={'1','-1'}:return []
        for h in waves:
            if spawn_times(h,320,time,[])!=list(range(30,300,5)):return []
        for anim in choice.groups():out.append(part(wave,int(anim),68,30,window=(300,5)))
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

def shuriken(states,text,root,pictures,controls,pack,pair,speed):
    """Resolve the parent-time dispatch in IA.cns, including the invisible
    trampoline state. Each actor uses its own HitDef, AIR and SND references."""
    triggers={}
    for c in controls(text):
        if re.sub(r'\s+','',c.get('trigger1',''))==f'parent,stateno={root}&&parent,time=8':
            triggers[c['type']]=c
    target=triggers['changestate']['value']
    scale=vertical=1.
    if target=='1254':
        spawn=next(x for x in controls(states[target]) if x['type']=='helper')
        target=spawn['stateno']
        scale=float(spawn.get('size.xscale',1))
        vertical=float(spawn.get('size.yscale',scale))
    if target!='1255' or not 0<scale<=4 or not 0<vertical<=4:raise ValueError
    body=states[target]
    ctrls=controls(body)
    hit=next(c for c in ctrls if c.get('type')=='hitdef')
    period=int(re.fullmatch(r'timemod\s*=\s*(\d+),\s*0',hit['trigger1'])[1])
    limit=int(re.fullmatch(r'hitcount\s*<\s*(\d+)',hit['triggerall'])[1])
    vx=next(speed(c['x']) for c in ctrls if c.get('type')=='velset' and c.get('trigger1')=='1')
    dy=int(triggers['posadd']['y'])
    vals=hit_values(body,False)
    if not vals[0] or not 0<limit<=99 or not 0<period<=60:raise ValueError
    smoke=triggers['explod']
    pos=pair(smoke['pos'])
    off,count=pictures(int(smoke['anim']),float(smoke['scale'].split(',')[0]),False)
    parts=[pack(0,0,0,15001,66,0,15,*pos,0,off,count,*([0]*29))]
    anim=int(fields(body.split('[')[0])['anim'])
    off,count=pictures(anim,scale,True)
    pause=int(hit['pausetime'].split(',')[1])
    parts.append(pack(round(vertical*1000/scale),0,limit,1255,69,8,480,0,dy,vx,off,count,*vals,
                      impact(body)[0],reaction(body,0)[2],0,period,0,0,0,0,0,pause,0,0,*([-1,0,0]*4),1))
    parts.append(pack(round(vertical*1000/scale),0,0,1256,70,0,20,0,0,0,off,count,*([0]*29)))
    return parts,[(8,triggers['playsnd']['value']),(8,'s5,5'),(16,'s5,5')]
