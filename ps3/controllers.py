"""Compile a bounded subset of original human and CPU ChangeState controllers."""
import re
import struct
import sys
from pathlib import Path
from motion import cns, fields
from contact_rules import branches

LIMIT=128
SIZE=16
# Each record is independent. Never join different numbered trigger groups.
def compile_branch(terms,source,target,base):
    buttons=air=event=ai=minimum=height=power=lo=distance=down=0
    high=999
    far=65535
    control=False
    for raw in terms:
        t=re.sub(r'\s+','',raw)
        if t.startswith('(') and t.endswith(')'):
            t=t[1:-1]
        if t in ('roundstate=2','1'): continue
        if t in ('ctrl','ctrl=1'): control=True;continue
        if t=='var(2)=0' and base: continue
        if t in ('ailevel>0','ailevel>=1'): ai=1;continue
        if t in ('ailevel=0','!ailevel'): continue
        if t in ('statetype!=a','statetype=s'): air=1;continue
        if t=='statetype=a': air=2;continue
        if t=='movecontact': event=1;continue
        if t=='movehit': event=2;continue
        if t=='command!="holddown"': down=1;continue
        if t=='command="holddown"': down=2;continue
        if re.fullmatch(r'command="[abc]"(?:\|\|?command="[abc]")*',t):
            if buttons: return
            buttons=sum(1<<'abc'.index(c) for c in set(re.findall(r'"([abc])"',t)))
            continue
        if t=='stateno=3401||stateno=3420||stateno=3421' and target in (3430,3432):
            control=True;air=1;continue
        m=re.fullmatch(r'(random|p2bodydistx)=\[(\d+),(\d+)\]',t)
        if m:
            a,b=int(m[2]),int(m[3])
            if m[1]=='random': lo,high=a,b
            else: distance,far=a,b
            continue
        m=re.fullmatch(r'random<(\d+)',t)
        if m: high=int(m[1])-1;continue
        if t=='random<(ailevel*100)': high=65535;continue
        m=re.fullmatch(r'enemy,posy<-(\d+)',t)
        if m: height=int(m[1]);continue
        m=re.fullmatch(r'time(>=|>)(\d+)',t)
        if m: minimum=int(m[2])+(m[1]=='>');continue
        m=re.fullmatch(r'power>=(\d+)',t)
        if m: power=int(m[1]);continue
        return
    if not source and not control: return
    if source and (not event or control or not ai): return
    if ai==bool(buttons) or (not ai and (lo or high!=999)): return
    if not (0<=lo<=high<=65535 and 0<=distance<=far<=65535 and
            power<=65535 and height<=255 and minimum<=255): return
    # 6 bytes of flags, followed by five big endian unsigned fields.
    return struct.pack('>6B5H',source,buttons,air|(event<<2)|(down<<4),minimum,height,ai,
                       lo,high,distance,far,power)

def export(folder,meta,base=True):
    picks=struct.unpack_from('>13i',meta,63*4)
    _,states=cns(folder)
    rows=[]
    def collect(body,source):
        for ctrl in re.split(r'(?m)^\s*\[state\b',body)[1:]:
            f=fields(ctrl)
            v=f.get('value','')
            if f.get('type')!='changestate' or not v.isdigit(): continue
            target=int(v)
            if not target or target not in picks: continue
            for group in branches(ctrl):
                row=compile_branch(group,source,target,base)
                if row:
                    # Target slot occupies high nibble of the source byte.
                    rows.append(bytes([row[0]|((picks.index(target)+1)<<4)])+row[1:])
    for path in sorted(folder.iterdir()):
        if path.suffix.lower() not in ('.cmd','.cns'): continue
        raw=re.sub(';[^\n]*','',path.read_text('latin1').lower())
        parts=re.split(r'(?m)^\s*\[statedef\s+(-?\d+)\s*\]',raw)
        for n,body in zip(parts[1::2],parts[2::2]):
            if n in ('-1','-2','-3'): collect(body,0)
    for k,n in enumerate(picks):
        if n: collect(states.get(str(n),''),k+1)
    if len(rows)>LIMIT: raise ValueError(f'{folder}: {len(rows)} controllers')
    return b''.join(rows).ljust(LIMIT*SIZE,b'\0')

if __name__=='__main__':
    root,out=map(Path,sys.argv[1:])
    names=[s.split('\t')[1] for s in sys.stdin.read().splitlines()[:134]]
    assert len(names)==134
    with (out/'controllers.bin').open('wb') as bank:
        for i,name in enumerate(names+[names[90]]):
            row=export(root/'chars'/name,(out/f'm{i}.bin').read_bytes(),i!=134)
            bank.write(row)
            groups=[0,0,0]
            for j in range(0,len(row),SIZE):
                if row[j]: groups[2 if row[j]&15 else row[j+5]]+=1
            print(i,name,*groups,sep='\t')
