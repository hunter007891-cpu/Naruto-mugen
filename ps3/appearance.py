"""Resolve fixed startup costumes from local State -3 flags and AIR families.

Do not infer a transformation just because an SFF contains another outfit.
Life, palette and helper-dependent forms must remain conditional.
"""
import re
from cancels import blocks,field,sources,definition
from combat_assets import actions

def compact(s):
    return re.sub(r'\s+','',s)

def inspect(folder):
    files,d=definition(folder)
    clips=actions(files[field(d,'anim').strip('"')],first=True)
    families=sorted(n for n in clips if n>=1000 and not n%1000 and
                    all(clips.get(n+k) for k in (0,20,41)))
    _,text=sources(folder)
    flags={}
    for body in re.split(r'(?m)^\s*\[statedef\s+',text):
        if not body.startswith('-3]'):continue
        for block in blocks(body):
            if field(block,'type')!='varset' or field(block,'value')!='1':continue
            v=field(block,'v')
            gates=[compact(x) for x in re.findall(r'(?m)^\s*trigger(?:all|\d+)\s*=([^\n]*)',block)]
            if gates and all(x in ('1','var(2)=0','var(4)=0') for x in gates):
                flags[v]=True
    return clips,families,flags

# Reviewed startup forms. AIR for reactions uses var(10), independent of
# var(11) for locomotion. Intro actions come from the local entrance CNS.
# flag, movement offset, hit offset, intro, normal attack offset
COSTUMES={
 'G6_Sakura_War':(14,2000,1000,2190,2000),
 'G6_Obito_Rikudou':(2,2000,1000,2190,0),
 'G6_Kakashi_Sharingan':(2,15000,0,192,15000),
 'G6_Jiraiya_Sennin':(2,15000,11000,197,15000),
 'G6_Might_Guy_8_Gates':(2,15000,11000,2190,15000),
 'G6_Minato_Jonin':(13,15000,11000,15190,15000),
 'G6_Naruto_4_Tails':(2,15000,11000,192,11000),
 'G6_Naruto_KCM2':(2,15000,11000,0,11000),
}

def audit(root,names,log):
    with log.open('w') as f:
        print('slot','folder','families','startup flags','movement','hurt','intro','attacks',file=f,sep='\t')
        for i,name in enumerate(names):
            clips,families,flags=inspect(root/'chars'/name)
            spec=COSTUMES.get(name)
            if spec:
                flag,base,hurt,intro,attack=spec
                assert str(flag) in flags and base in families,(name,flags,families)
                assert all(clips.get(k) for k in (base+130,5000+hurt,5110+hurt,intro or base)),name
            print(i,name,','.join(map(str,families)),','.join(sorted(flags)),*(spec[1:] if spec else ['']*4),file=f,sep='\t')

def adjust(clips,spec,attacks):
    _,base,hurt,_,offset=spec
    original=clips.copy()
    for n in (0,20,21,41,40,120,130):
        if original.get(n+base):clips[n]=original[n+base]
    for n in (5000,5010,5100,5110):
        if original.get(n+hurt):clips[n]=original[n+hurt]
    # Only substitute actual matching attack clips. Helper-driven forms
    # are routed separately through the command bank.
    if offset:
        for n in attacks:
            if 200<=n<700 and any(r[5] for r in original.get(n+offset,())):
                clips[n]=original[n+offset]
