"""Index original Susanoo states and port routes without touching the source files."""
from pathlib import Path
import re, sys, zipfile

if sys.argv[1]!='-':
    out=Path(sys.argv[1])
    with zipfile.ZipFile(out/'Combate-PC.zip') as z, (out/'Susanoos.tsv').open('w') as f:
        print('arquivo','linha','statedef','anim','referencia DEF',sep='\t',file=f)
        defs=[p for p in z.namelist() if p.lower().endswith('.def')]
        for p in sorted(z.namelist()):
            if not re.search('susan[^/]*\\.cns$',p,re.I):continue
            refs=[d for d in defs if Path(d).parent==Path(p).parent and
                  any(Path(p).name.lower()==v.strip().strip('"').lower() for v in
                      re.findall(r'(?im)^\s*st\d*\s*=\s*([^;\r\n]+)',z.read(d).decode('latin1')))]
            text=z.read(p).decode('latin1')
            for m in re.finditer(r'(?im)^[ \t]*\[statedef\s+(-?\d+)\s*\]([^\[]*)',text):
                a=re.search(r'(?im)^\s*anim\s*=\s*([^;\r\n]+)',m[2])
                print(p,text.count('\n',0,m.start())+1,m[1],a[1].strip() if a else '-',','.join(refs) or '?',sep='\t',file=f)

print('# Especiais 0.39.10\n\nAtalhos do port com o adversário à direita. Inverta as setas horizontais do outro lado. A coluna de custo marca como pendentes as rotas que ficaram fora do banco. A lista cobre apenas os candidatos analisados.\n')
keys=['','↓↘→ X','↓↘→ □','↓↘→ △','↓↙← X','↓↙← □','↓↙← △','↓↘→ □+X ou ↓ X','↓↘→ □+△ ou ↓ □','↓↘→ X+△ ou ↓ △']
from form_rules import FORMS
forms=["↓ X","↓ □","↓ △","↓ ○","↓ ○"]
last=None
for row in Path(sys.argv[2]).read_text().splitlines():
    idx,folder,state,key,name,cost,*_=row.split('\t')
    if int(key)>9:continue
    if 'shuriken henge' in name and cost.isdigit():name+=' (repita com clones ativos)'
    if int(idx)>=134:
        j=int(idx)-134
        folder+=f' — {FORMS[j][3]} ({forms[j]})'
    if folder!=last:
        print(f'\n## {folder}\n\n|Estado|Nome no arquivo|Atalho|Chakra|\n|---|---|---|---|')
        last=folder
    print('|','|'.join([state,name,keys[int(key)] if cost.isdigit() else '—',cost]),'|')
