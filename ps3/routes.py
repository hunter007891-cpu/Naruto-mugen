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
        if k<len(picks):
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
