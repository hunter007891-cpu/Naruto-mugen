"""Print an evidence index for uncompiled routes. Trigger 1 is an excerpt only."""
import re, sys
from pathlib import Path
from techniques import sources, fields, controls, resolve_animation
from tech_timing import base_expressions

def readstates(folder):
    text=base_expressions(sources(folder)[1],folder.name)
    sections=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*(?:,[^\]\n]*)?\]',text)
    states={}
    for state,body in zip(sections[1::2],sections[2::2]):states.setdefault(state,body)
    return states
def info(body):
    ct=controls(body); h=fields(body.split('[')[0]); anim=resolve_animation(h,ct,-1)
    info=[]
    for c in ct:
        k=c.get('type','')
        if k not in ('changestate','helper','hitdef','hitoverride','reversaldef','projectile','targetstate','changeanim','lifeadd','targetlifeadd'):continue
        a=k[:3]+('A' if k=='changeanim' else '')+'@'+c.get('trigger1','')+':'+c.get('stateno',c.get('value',c.get('damage','-')))
        if k=='hitdef':a+='->'+c.get('p1stateno','')+'/'+c.get('p2stateno','')
        info.append(a.replace(' ',''))
    return str(anim),';'.join(info)
if __name__=='__main__':
    root, report=map(Path,sys.argv[1:])
    last=None
    for line in report.read_text().splitlines():
        i,f,n,k,l,p,r=line.split('\t')
        if p!='pendente': continue
        if last!=f:
            last=f
            states=readstates(root/'chars'/f)
        print(i,f,n,k,l,r,*info(states.get(n,'')),sep='\t')
