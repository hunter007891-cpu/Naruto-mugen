"""Resolve timed, unconditional CNS transitions to a direct ground hit."""
import re
from motion import fields


def lead_in(body, clips):
    header=fields(body.split('[')[0])
    anim=header.get('anim','')
    if not anim.isdigit() or header.get('type')!='s': return
    intro=clips.get(int(anim),[])
    if not intro or any(f[5] for f in intro): return
    for part in re.split(r'(?m)^\s*\[state\b',body)[1:]:
        h=fields(part)
        if h.get('type')!='changestate': continue
        target=h.get('value','')
        if not target.isdigit() or int(target)<1000: continue
        if [k for k in h if k.startswith('trigger')]!=['trigger1']: continue
        condition=h['trigger1']
        if re.fullmatch(r'animtime\s*=\s*0',condition) and all(f[3]>0 for f in intro):
            return int(target),intro
        match=re.fullmatch(r'time\s*=\s*(\d+)',condition)
        if not match or not 0<int(match[1])<=120: continue
        remaining=int(match[1])
        prefix=[]
        for f in intro:
            duration=min(f[3],remaining) if f[3]>0 else remaining
            prefix.append((*f[:3],duration,*f[4:]))
            remaining-=duration
            if not remaining: break
        if remaining:
            f=prefix[-1]
            prefix[-1]=(*f[:3],f[3]+remaining,*f[4:])
        return int(target),prefix
