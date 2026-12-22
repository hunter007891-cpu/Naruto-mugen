"""Narrow compiler for TargetState/PlayerPush rebounds and timed helper sparks."""
import re
from impact_bank import compact,compile_profile
from techniques import controls


def blocks(body, kind):
    for section in re.split(r'(?m)^\s*\[state\b',body)[1:]:
        if re.search(r'(?m)^\s*type\s*=\s*'+kind+r'\s*$',section):
            row=controls('[state '+section)[0]
            tests=[compact(s) for s in re.findall(r'(?m)^\s*triggerall\s*=\s*([^\n]*)',section)]
            yield row,tests


def follow(states,state,c,element):
    """Read both states, including the victim's release and LifeAdd."""
    body=states[state]
    unblock=any(row.get('flag')=='unguardable' and row.get('trigger1')=='1' and
                gates==['animelem='+str(element)] for row,gates in blocks(body,'assertspecial'))
    target=c.get('p2stateno','')
    after=0
    for row,gates in blocks(body,'targetstate'):
        if compact(row.get('trigger1',''))!='movehit=1' or len(gates)!=2:continue
        test=re.fullmatch(r'time>(\d+)',gates[0])
        if test and gates[1]=='enemy,stateno!=[435,436]':
            after=int(test[1])+1
            target=row['value']
    if not target.isdigit():return [int(unblock)]+[0]*11
    source=states[int(target)]
    change,=blocks(source,'changestate')
    gate=change[0]
    first=compact(gate['trigger1'])
    second=compact(gate['trigger2'])
    third=compact(gate['trigger3'])
    edge=int(first.split('backedgebodydist<')[1])
    distance=int(second.split('p2bodydistx>=')[1])
    maximum=int(third.split('time>=')[1])
    xy={compact(r['trigger1']):r for r,_ in blocks(source,'velset')}
    x=re.fullmatch(r'(-?\d+)-ifelse\(enemy,var\((\d+)\)=1,(\d+),0\)',compact(xy['1']['x']))
    assert x and int(x[2])==2
    nextbody=states[int(gate['value'])]
    end,=blocks(nextbody,'velset')
    life,=blocks(nextbody,'lifeadd')
    assert compact(life[0]['trigger1'])==compact(end[0]['trigger1'])=='time=0'
    assert any(r.get('value')=='5050' and compact(r['trigger1'])=='time=1'
               for r,_ in blocks(nextbody,'selfstate'))
    return [int(unblock),int(target),after,edge,distance,maximum,int(x[1]),int(x[3]),
            int(xy['time=0']['y']),int(end[0]['x']),int(end[0]['y']),-int(life[0]['value'])]


def sparks(folder,i,states,ids):
    for state in sorted(ids):
        for row,gates in blocks(states[state],'helper'):
            if compact(row.get('trigger1',''))!='movehit=1' or row.get('postype')!='p2':continue
            child=row.get('stateno','')
            if not child.isdigit() or len(gates)!=2 or gates[0]!='numhelper('+child+')<2':continue
            after=re.fullmatch(r'time>(\d+)',gates[1])
            if not after:continue
            items=controls(states.get(int(child),''))
            for e in items:
                if e.get('type')!='explod' or e.get('postype')!='p2' or e.get('bindtime')!='-1':continue
                anim=re.fullmatch(r'(\d+)\+\(random%4\)',compact(e.get('anim','')))
                period=re.fullmatch(r'timemod=(\d+),0',compact(e.get('trigger1','')))
                pos=re.fullmatch(r'(-?\d+)\+\(random%(\d+)\),(-?\d+)-\(random%(\d+)\)',compact(e.get('pos','')))
                if not (anim and period and pos):continue
                destroy=next(r for r in items if r['type']=='destroyself')
                life=int(compact(destroy['trigger1']).split('time=')[1])
                scale,sy=map(float,e['scale'].split(','))
                assert scale==sy and e.get('removetime')=='-2'
                refs,frames,data=compile_profile(folder,set(),i,[(int(anim[1])+j,scale) for j in range(4)])
                assert all(refs)
                return [state,int(after[1])+1,int(period[1]),life,*map(int,pos.groups()),*refs],frames,data
    return [0]*12,[],b''
