"""Collect direct contact routes and command power gates without evaluating scripts."""
import re
from motion import fields


def routes(folder,states,clips,base):
    cmd='\n'.join(p.read_text('latin1') for p in sorted(folder.glob('*.[cC][mM][dD]')))
    cmd=re.sub(';[^\n]*','',cmd.lower())
    gates={}
    for b in re.split(r'(?m)^\s*\[state\b',cmd):
        h=fields(b)
        v=h.get('value','')
        if h.get('type')!='changestate' or not v.isdigit() or 'command' not in b: continue
        cost=re.search(r'\bpower\s*>=\s*(\d+)',b)
        gates[int(v)]=int(cost[1]) if cost else 0
    eligible={}
    for key,b in states.items():
        h=fields(b.split('[')[0])
        a=h.get('anim','').split('+var(')[0].strip()
        if not a.isdigit() or h.get('type')!='s' or h.get('movetype')!='a': continue
        frames=clips.get(int(a),[])
        if not 0<len(frames)<=36 or not any(f[5] for f in frames): continue
        hit=next((fields(c) for c in re.split(r'(?m)^\s*\[state\b',b)
                  if fields(c).get('type')=='hitdef'),{})
        dmg=hit.get('damage','').split(',')[0].strip()
        if not dmg.isdigit() or not int(dmg): continue
        eligible[int(key)]=int(a)
    picks=list(base)
    edges=[]
    for k in range(4):
        edge=0
        if k<len(picks) and picks[k]:
            for c in re.split(r'(?m)^\s*\[state\b',states[str(picks[k])]):
                h=fields(c)
                if h.get('type')!='changestate' or not h.get('value','').isdigit(): continue
                n=int(h['value'])
                if not re.search(r'command\s*=\s*"a"',c) or not re.search(r'\bmove(hit|contact)\b',c): continue
                if n not in eligible or n==picks[k] or gates.get(n,0) or n>=1000: continue
                if n not in picks and len(picks)<4: picks.append(n)
                if n in picks:
                    edge=(picks.index(n)+1)*(-1 if 'movecontact' in c else 1)
                    break
        edges.append(edge)
    for n in (300,400,205,215,220,310):
        if len(picks)<4 and n in eligible and n in gates and not gates[n] and n not in picks: picks.append(n)
    picks.extend([0]*(4-len(picks)))
    for low,high in ((1,1999),(2000,9000)):
        options=[n for n,c in gates.items() if low<=c<=high and n in eligible and n not in picks]
        picks.append(min(options,key=gates.get) if options else 0)
    return picks,edges,[gates.get(n,0) for n in picks[4:]],[eligible.get(n,-1) for n in picks[2:]]


def activations(body):
    # Re-arm only explicit AnimElem events, never repeated frames of a single box.
    for ctrl in re.split(r'(?m)^\s*\[state\b',body):
        h=fields(ctrl)
        if h.get('type')!='hitdef': continue
        if 'movecontact' in ctrl or 'movehit' in ctrl: return 0
        mask=0
        for key,v in h.items():
            if re.fullmatch(r'trigger[0-9]+',key):
                m=re.fullmatch(r'animelem\s*=\s*([0-9]+)',v)
                if not m or not 1<=int(m[1])<=30: return 0
                mask|=1<<(int(m[1])-1)
        return mask
    return 0


def branches(folder,states,clips,picks):
    cmd='\n'.join(p.read_text('latin1') for p in folder.glob('*.[cC][mM][dD]'))
    cmd=re.sub(';[^\n]*','',cmd.lower())
    # Air starters differ between character authors. Follow explicit CMD
    # entries and their own CNS contact links instead of guessing by range.
    air=[]
    for c in re.split(r'(?m)^\s*\[state\b',cmd):
        v=fields(c).get('value','')
        if not v.isdigit() or not re.search(r'statetype\s*=\s*a\b',c): continue
        if not re.search(r'command\s*=\s*"[abc]"',c): continue
        if fields(states.get(v,'').split('[')[0]).get('type')!='a': continue
        if int(v) not in air: air.append(int(v))
    if 600 in air:
        air=[600,610,620]
    elif air:
        for start in air:
            if len(air)>=3: break
            for c in re.split(r'(?m)^\s*\[state\b',states[str(start)]):
                h=fields(c)
                v=h.get('value','')
                if h.get('type')!='changestate' or not v.isdigit(): continue
                if not re.search(r'\bmove(hit|contact)\b',c) or 'command' not in c: continue
                if fields(states.get(v,'').split('[')[0]).get('type')=='a' and int(v) not in air:
                    air.append(int(v))
    extra=[]
    for slot,n in enumerate([310,320,410,420]+(air+[0]*3)[:3]):
        if n==320 and "415" in states and re.search(r"(?m)^\s*value\s*=\s*415\s*$",states.get("410","")) and "hitdef" not in states.get("320",""):
            n=415
        b=states.get(str(n),'')
        h=fields(b.split('[')[0])
        anim=re.split(r'\+\s*\(?var\(',h.get('anim',''))[0].strip()
        a=int(anim) if anim.isdigit() else -1
        frames=clips.get(a,[])
        if not n or n in picks or h.get('type')!=('a' if slot>=4 else 's') or not (
                0<len(frames)<=36 and any(f[5] for f in frames) and
                re.search(r'(?m)^\s*type\s*=\s*hitdef\b',b) and
                re.search(r'(?m)^\s*damage\s*=\s*[1-9]\d*\s*(?:,|$)',b)):
            a=-1
        picks.append(n if a>=0 else 0)
        extra.append(a)
    # Keep the assigned slots. Use free ground records for actual CMD
    # starters that would otherwise dispatch into unrelated follow-ups.
    from controllers import compile_branch
    from contact_rules import branches as triggers
    for c in re.split(r'(?m)^\s*\[state\b',cmd)[1:]:
        f=fields(c)
        v=f.get('value','')
        if f.get('type')!='changestate' or not v.isdigit() or int(v) in picks: continue
        body=states.get(v,'')
        h=fields(body.split('[')[0])
        anim=h.get('anim','')
        if h.get('type')!='s' or h.get('movetype')!='a' or not anim.isdigit(): continue
        frames=clips.get(int(anim),[])
        if not 0<len(frames)<=36 or not any(row[5] for row in frames): continue
        if not re.search(r'(?m)^\s*type\s*=\s*hitdef\b',body): continue
        if not re.search(r'(?m)^\s*damage\s*=\s*[1-9]\d*\s*(?:,|$)',body): continue
        if not any(r and r[1] and not r[5] and not any(r[14:]) for r in
                   (compile_branch(group,0,int(v),True) for group in triggers(c))): continue
        # Slot 7 is also reserved for a late hit sample in the audio bank.
        hole=next((j for j in (6,8,9) if not picks[j]),None)
        if hole is None: break
        picks[hole]=int(v)
        extra[hole-6]=int(anim)
    return extra


def script(n,states,picks,ai_flag=False):
    from contact_rules import links
    edges=links(n,states,picks,ai_flag)
    warp=dx=dy=turn=velocity=vx=vy=0
    for c in re.split(r'(?m)^\s*\[state\b',states.get(str(n),''))[1:]:
        h=fields(c)
        kind=h.get('type')
        when=re.fullmatch(r'time\s*=\s*(\d+)',h.get('trigger1',''))
        if not when: continue
        if 'triggerall' in h and not (n==620 and re.fullmatch(r'prevstateno\s*=\s*610',h['triggerall'])): continue
        t=int(when[1])+1
        if kind=='posadd':
            m=re.fullmatch(r'p2bodydist\s+x\s*\+\s*(\d+)',h.get('x',''))
            if m:
                warp=t
                dx=int(m[1])*4
                y=re.fullmatch(r'p2bodydist\s+y\s*-\s*(\d+)',h.get('y',''))
                dy=-4*int(y[1]) if y else 0
        if kind=='turn': turn=t
        if kind=='velset' and (t>1 or n>=600):
            try:
                x,y=[round(float(h.get(k,'0'))*4000) for k in ('x','y')]
            except ValueError: continue
            if max(abs(x),abs(y))<=200000: velocity,vx,vy=t,x,y
    if not warp or not turn: warp=turn=0
    return edges+[warp,dx,dy,turn,velocity,vx,vy]
