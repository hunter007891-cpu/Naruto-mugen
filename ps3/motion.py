"""Import static CNS movement and select grounded attacks with real AIR boxes."""
import re
import struct


def fields(text):
    return {k.strip():v.strip() for k,v in re.findall(r'(?m)^\s*([\w.]+)\s*=([^\n]*)',text)}


def cns(folder):
    data='\n'.join(p.read_text('latin1') for p in sorted(folder.glob('*.[cC][nN][sS]')))
    data=re.sub(';[^\n]*','',data.lower())
    blocks=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*\]',data)
    return data,dict(zip(blocks[1::2],blocks[2::2]))


def motion(folder,clips,serious=False):
    data,states=cns(folder)
    def number(key,default,index=0):
        m=re.search(r'(?m)^\s*'+re.escape(key)+r'\s*=([^\n]*)',data)
        try: return float(m[1].split(',')[index]) if m else default
        except (ValueError,IndexError): return default
    # Local character units to 1280-wide world. Retain fractional movement.
    values=[round(4000*number('xscale',1)),round(4000*number('yscale',1)),
            round(4000*number('walk.fwd',4)),round(4000*abs(number('walk.back',-4))),
            round(4000*number('jump.neu',-9,1)),round(4000*number('yaccel',.44)),
            round(4*number('ground.front',13)),round(4*number('ground.back',13)),
            round(4*number('air.front',13)),round(4*number('air.back',13)),
            round(4*number('height',55))]
    if clips.get(3430) and clips.get(3450):
        jump=re.search(r"(?m)^\s*y\s*=\s*(-[0-9.]+)\s*$",states.get("3440",""))
        if jump: values[4]=round(4000*float(jump[1]))
    eligible={}
    for n,body in states.items():
        head=fields(body.split('[')[0])
        action=head.get('anim','').split('+var(')[0].strip()
        if not action.isdigit() or head.get('movetype')!='a' or head.get('type')!='s': continue
        if not re.search(r'(?m)^\s*type\s*=\s*hitdef\b',body): continue
        if any(row[5] for row in clips.get(int(action),[])[:36]): eligible[int(n)]=int(action)
    selected=[]
    for order in [(200,205,300,3430),(210,215,300,310,301,220,3432)]:
        choices=list(order)+sorted(k for k in eligible if 200<=k<500)
        chosen=next((k for k in choices if k in eligible and k not in selected),None)
        if chosen is None:
            if selected: chosen=selected[0]
            else: raise ValueError('no grounded attack')
        selected.append(chosen)
    from routes import routes,activations,branches,script
    selected,edges,costs,extra=routes(folder,states,clips,selected)
    extra.extend(branches(folder,states,clips,selected))
    if serious:
        selected=[15200,15210,15300,15310,18291,18103]+[0]*7
        eligible.update({15200:15200,15210:15210})
        edges=[2,3,4,0]
        costs=[1000,3000]
        extra=[15300,15310,18213,18104]+[-1]*7
    for i,n in enumerate(selected):
        values.extend(hit_values(states[str(n)],i) if n else [0]*4)
    values.extend(selected)
    values.append(round(1000*min(1,max(0,number('stand.friction',.85)))))
    for n in selected:
        values.extend(impact(states[str(n)]) if n else [0]*4)
    for n in selected:
        # Visual alignment requested for the extended fist only (AIR axis +87).
        anchor=87 if folder.name=='G6_Naruto_Bijuu' and n==210 and eligible[n]==210 else 0
        values.extend(reaction(states[str(n)],anchor) if n else [0]*5)
    charge=0
    for ctrl in re.split(r'(?m)^\s*\[state\b',states.get('500','')):
        h=fields(ctrl)
        if h.get('type')=='poweradd' and h.get('trigger1')=='1' and h.get('value','').isdigit():
            charge=min(100,int(h['value']))
    masks=[activations(states[str(n)]) if n else 0 for n in selected]
    scripts=[v for n in selected for v in script(n,states,selected)]
    for k in (4,5):
        anim=extra[k-2]
        if anim<100000000: continue
        original=int(fields(states[str(selected[k])].split('[')[0])['anim'].split('+')[0])
        prefix=clips[anim][:-len(clips[original])]
        speed=77+4*k+2
        if values[speed] and not scripts[10*k+7]:
            scripts[10*k+7:10*k+9]=[1,values[speed]]
        values[speed]=0
        masks[k]=(masks[k]<<len(prefix))&0x7fffffff
        for j in (3,6,7):
            if scripts[10*k+j]>0: scripts[10*k+j]+=sum(f[3] for f in prefix)
    pauses=[pause_difference(states[str(n)]) if n else 0 for n in selected]
    return struct.pack('>357i',*values,*edges,*costs,charge,*masks,*scripts,*pauses),[eligible[k] for k in selected[:2]]+extra


def hit_values(body,strong):
    """Static fields only. Never evaluate an arbitrary controller expression."""
    blocks=re.split(r'(?m)^\s*\[state\b',body)
    hit=next((fields(b) for b in blocks if re.search(r'(?m)^\s*type\s*=\s*hitdef\b',b)),{})
    def scalar(name,default,index=0):
        values=hit.get(name,'').split(',')
        if index>=len(values) or not values[index].strip().isdigit(): return default
        return min(999,int(values[index]))
    return (scalar('damage',168 if strong else 105),scalar('damage',0,1),
            min(60,scalar('pausetime',4)),min(90,scalar('ground.hittime',12)))

def impact(body):
    blocks=[fields(b) for b in re.split(r'(?m)^\s*\[state\b',body)]
    hit=next(b for b in blocks if b.get('type')=='hitdef')
    def fixed(text,default=0):
        try:
            v=float(text.split(',')[0])
            if -100<=v<=100: return round(v*4000)
        except ValueError: pass
        return default
    ground=fixed(hit.get('ground.velocity',''))
    guard=fixed(hit.get('guard.velocity',''),ground)
    speed=next((fixed(b['x']) for b in blocks[1:] if b.get('type')=='velset'
                and 'x' in b and re.fullmatch(r'time\s*=\s*0',b.get('trigger1',''))
                and not any(k.startswith('trigger') and k!='trigger1' for k in b)),0)
    return ground,guard,speed,fixed(blocks[0].get('sprpriority','0'))//4000


def reaction(body,anchor):
    blocks=[fields(b) for b in re.split(r'(?m)^\s*\[state\b',body)]
    hit=next(b for b in blocks if b.get('type')=='hitdef')
    def fixed(key,index,default):
        try:
            v=float(hit[key].split(',')[index])
            if -100<=v<=100: return round(v*4000)
        except (KeyError,IndexError,ValueError): pass
        return default
    def duration(key):
        v=hit.get(key,'')
        return min(90,int(v)) if v.isdigit() else 0
    return (fixed('air.velocity',0,impact(body)[0]),fixed('air.velocity',1,0),
            fixed('ground.velocity',1,0),anchor,duration('envshake.time'))


def pause_difference(body):
    for block in re.split(r'(?m)^\s*\[state\b',body):
        h=fields(block)
        if h.get('type')!='hitdef': continue
        m=re.fullmatch(r'(\d+)\s*,\s*(\d+)',h.get('pausetime',''))
        return min(60,int(m[2]))-min(60,int(m[1])) if m else 0
    return 0
