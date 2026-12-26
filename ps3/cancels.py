"""Compile per-DEF connection helper 700 and matching CMD alternatives."""
import re, struct, sys, collections
from pathlib import Path
from contact_rules import branches
from form_rules import FORMS,form_matches

def read(p):
    return re.sub(r';[^\n]*','',p.read_text('latin1').lower())

def blocks(s):
    return re.split(r'(?m)^\s*\[state\b',s)[1:]

def field(s,k):
    m=re.search(r'(?m)^\s*'+k+r'\s*=([^\n]*)',s)
    return m[1].strip() if m else ''

def form_ok(s,form):
    return all(int(v)==int(k=='2' and form) for k,v in re.findall(r'var\s*\(\s*(2|5|59)\s*\)\s*=\s*(\d+)',s))

def definition(folder):
    files={p.name.lower():p for p in folder.iterdir() if p.is_file()}
    defs=[p for p in files.values() if p.suffix.lower()=='.def']
    d=read(files.get(folder.name.lower()+'.def',sorted(defs)[0]))
    return files,d

def sources(folder):
    files,d=definition(folder)
    paths=[files[v.strip().strip('"')] for v in re.findall(r'(?m)^\s*st\d*\s*=([^\n]*)',d) if v.strip().strip('"') in files]
    return read(files[field(d,'cmd').strip('"')]),'\n'.join(read(p) for p in dict.fromkeys(paths))

def gate(terms,form):
    state=event=lo=0
    hi=65535
    for expr in terms:
        x=re.sub(r'\s+','',expr)
        if x in ('numhelper(700)=0','1','roundstate=2'):continue
        if re.fullmatch(r'var\([25]\)=[01]',x) and form_ok(x,form):continue
        if re.fullmatch(r'stateno=\d+',x) and not state:state=int(x[8:])
        elif x in ('movecontact','movehit','moveguarded') and not event:event=('','movecontact','movehit','moveguarded').index(x)
        elif (m:=re.fullmatch(r'time(>=|>|<|<=)(\d+)',x)):
            if m[1][0]=='>':lo=max(lo,int(m[2])+(m[1]=='>'))
            else:hi=min(hi,int(m[2])-(m[1]=='<'))
        else:return
    if 0<state<65536 and lo<=hi and (event or lo):return state,event,lo,hi

def compile_rules(folder,tech,active=0):
    cmd,cns=sources(folder)
    form=folder.name in ('G6_Naruto_Kid_1_Tail','G6_Sasuke_Kid_CS2','G6_Sasuke_Hebi_CS2','G6_Minato_Jonin','G6_Obito_Rikudou','G6_Jiraiya_Sennin')
    helper=0
    rules=collections.defaultdict(int)
    for b in blocks(cmd):
        n=field(b,'value')
        if n not in tech or field(b,'type')!='changestate' or not form_matches(folder.name,b,active):continue
        key=1<<(tech[n]-1)
        for alt in re.findall(r'(?m)^\s*trigger(\d+)\s*=\s*([^\n]+)',b):
            j,expr=alt
            if len(re.findall(r'(?m)^\s*trigger'+j+r'\s*=',b))!=1:continue
            x=re.sub(r'\s+','',expr)
            if x=='numhelper(700)>0':helper|=key
            m=re.fullmatch(r'(movecontact|time>=\d+)&&\((stateno=\d+(?:\|\|stateno=\d+)*)\)',x)
            if m:
                for s in m[2].split('||'):
                    g=gate([s,m[1]],form)
                    if g:rules[g]|=key
    if helper and re.search(r'\[statedef\s+700\s*\]',cns):
        for b in blocks(cns):
            if field(b,'type')!='helper' or field(b,'id')!='700' or field(b,'stateno')!='700':continue
            for terms in branches(b):
                g=gate(terms,form)
                if g:rules[g]|=helper
    return rules

if __name__=='__main__':
    base,tsv,out=map(Path,sys.argv[1:])
    by=collections.defaultdict(dict)
    for line in tsv.read_text().splitlines():
        i,name,state,key,label,cost,*_=line.split('\t')
        if cost.isdigit() and int(key)<=9:by[int(i)][state]=int(key)
    with out.open('wb') as f:
        rows=sys.stdin.read().splitlines()[:134]
        for i,line in enumerate(rows+[rows[t[0]] for t in FORMS]):
            folder=base/'chars'/line.split('\t')[1]
            rules=compile_rules(folder,by[i],FORMS[i-134][1] if i>=134 else 0) if i in by else {}
            assert len(rules)<=64
            buf=bytearray(640)
            for j,((state,event,lo,hi),mask) in enumerate(rules.items()):
                struct.pack_into('>5H',buf,j*10,state,event,lo,hi,mask)
                print(i,folder.name,state,event,lo,hi,mask,sep='\t')
            f.write(buf)
