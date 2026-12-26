"""Alternate command banks. State IDs, variables and ordering refer to the supplied DEFs."""
import re
# index 134 onwards in tech.bin, separate from character select indices
FORMS = (
    (117,2,2190,'Mangekyo Sharingan'),
    (117,4,5190,'Rinnegan'),
    (117,6,6190,'Senpo'),
    (117,1,7190,'Jinchuuriki'),
    (110,7,550,'Jogan'),
)

def form_matches(folder,block,active):
    transformed=folder in ('G6_Naruto_Kid_1_Tail','G6_Sasuke_Kid_CS2','G6_Sasuke_Hebi_CS2','G6_Minato_Jonin','G6_Obito_Rikudou','G6_Jiraiya_Sennin')
    tests={2:int(transformed),5:0,59:0}
    if folder=='Hagoromo_Otsutsuki':
        tests.update({i:int(i==active) for i in (1,2,4,6)})
    if folder=='Boruto time skip':
        tests.update({7:int(active==7),10:0})
    for k,v in re.findall(r'\bvar\s*\(\s*(\d+)\s*\)\s*=\s*(\d+)',block):
        if int(k) in tests and int(v)!=tests[int(k)]:return False
    return True

def resolve_animation(head,controllers,prior):
    # ChangeState without an anim keeps the previous animation until ChangeAnim.
    value=head.get('anim','')
    if value.isdigit():return int(value)
    for h in controllers:
        if h.get('type')!='changeanim' or 'triggerall' in h:continue
        gate=re.sub(r'\s+','',h.get('trigger1',''))
        if gate in ('1','time=0','!time') or re.fullmatch(r'time<[1-9]\d*',gate):
            a=h.get('value','')
            if a.isdigit():return int(a)
    return prior if not value else -1

def slide_y(controllers,age):
    """Integrate literal, timed VelSet on a parent carrying a bound helper."""
    vy=y=last=0
    for c in controllers:
        if c.get('type')!='velset' or 'y' not in c:continue
        m=re.fullmatch(r'time\s*=\s*(\d+)',c.get('trigger1',''))
        if not m or not re.fullmatch(r'-?[\d]+(?:\.\d+)?',c['y']):continue
        t=int(m[1])
        if last<=t<=age:
            y+=(t-last)*vy
            last=t
            vy=float(c['y'])
    return round(y+(age-last)*vy)
