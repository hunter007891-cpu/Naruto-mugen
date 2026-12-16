"""Report direct airborne commands, warp controllers and simulated results by slot."""
import re
import sys
import struct
from pathlib import Path
from motion import cns,fields

root,out,results=map(Path,sys.argv[1:])
tests={int(s.split()[0]):list(map(int,s.split()[1:])) for s in results.read_text().splitlines()}
assert len(tests)==134
import gzip
casts=gzip.decompress((out/"casts.gz").read_bytes())
shots={i for i in range(134) if struct.unpack_from(">I",casts,13524*i)[0]}
print('''# Combos e variantes por personagem • 0.22

As duas primeiras colunas de dados mostram pistas nos arquivos originais. A coluna CMD indica chamadas com condição de estado aéreo. A coluna CNS indica estados de ataque com PosAdd positivo em relação ao corpo do oponente e Turn. Podem depender de outras condições. Os números a seguir identificam estados do port.

As últimas colunas mostram **acertos consecutivos máximos em simulação nativa contra Madara parado**. Testei cinco distâncias, nos dois sentidos. Para os gigantes também testei X e Quadrado isolados de 120 a 680 unidades. X inicia as três rotas terrestres. Continue com X, Quadrado ou Triângulo durante o impacto. No ar, testei X, Quadrado e Triângulo com diferentes tempos de entrada. Para ↓↘→ X e ↓↘→ △ testei energia máxima e distâncias de 120 a 680 unidades. ↓↘→ □ mostra quantos sentidos de disparo acertaram entre 120 e 1000 unidades. O traço indica golpe ausente. Zero significa que o teste não conseguiu acertar. Para o giro também testei outras aberturas e até três continuações mistas em três distâncias. O giro requer acerto depois da troca de lado em uma sequência. Não cobre todas as combinações de botões, oponentes ou distâncias.

| Personagem | CMD aéreo | CNS giro | Variantes terrestres | Aéreo no port | Giro no port | X | Quadrado | Triângulo | Ar | Giro acertou | ↓↘→ X | ↓↘→ △ | ↓↘→ □ (sentidos) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|''')
def fmt(items):
    return ', '.join(map(str,filter(bool,items))) or '—'
for i,line in enumerate(sys.stdin.read().splitlines()[:134]):
    name=line.split('\t')[1]
    folder=root/'chars'/name
    _,states=cns(folder)
    cmd=re.sub(';[^\n]*','','\n'.join(p.read_text('latin1') for p in folder.glob('*.[cC][mM][dD]')).lower())
    air=[]
    for ctrl in re.split(r'(?m)^\s*\[state\b',cmd):
        h=fields(ctrl)
        if h.get('type')=='changestate' and 'command' in ctrl and re.search(r'\bstatetype\s*=\s*a\b',ctrl):
            air.append(h.get('value',''))
    turn=[n for n,c in states.items() if fields(c.split('[')[0]).get('movetype')=='a'
          and re.search(r'p2bodydist\s+x\s*\+',c) and re.search(r'type\s*=\s*turn\b',c)]
    row=[name,fmt(sorted(set(air))),fmt(turn)]
    if i in tests:
        m=struct.unpack('>357i',(out/f'm{i}.bin').read_bytes())
        ids=m[63:76]
        row.extend([fmt(ids[6:10]),fmt(ids[10:]),fmt(n for j,n in enumerate(ids) if m[217+10*j])])
        row.extend(map(str,tests[i][:4]))
        row.append('sim' if tests[i][4] else '—')
        assert len(tests[i])==8
        row.extend(str(tests[i][5+k]) if ids[4+k] else "—" for k in range(2))
        row.append(str(tests[i][7]) if i in shots else "—")
    else:
        row.extend(['indisponível']+['—']*7)
    print('| '+' | '.join(v.replace('|','\\|') for v in row)+' |')
