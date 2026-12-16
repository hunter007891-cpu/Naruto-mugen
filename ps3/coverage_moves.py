"""Report usable slots from the actual release, including unavailable fighters."""
from pathlib import Path
from collections import Counter
import struct
import sys

root=Path(sys.argv[1])
totals=Counter()
import gzip
casts=gzip.decompress((root/"casts.gz").read_bytes())
print('''# Golpes da versão 0.24

Os números são estados CNS. O traço indica ausência de golpe convertido. A sequência de X aceita novo toque após contato quando há seta → e exige acerto quando há seta ⇒. O número entre parênteses é o custo de energia. Nas duas primeiras casas, ↓↙← + Triângulo usa o Barrage (3000) e ↓↙← + Quadrado chama clones (1000). Segure R2 para carregar chakra. O ganho padrão é 10 por ciclo. A classificação especial e super usa o limiar de 2000 pontos do port. A lista indica os dados carregados, sem garantir a execução completa do script.

| Personagem | Sequência X | Quadrado | Triângulo | ↓ + Triângulo | ↓↘→ X | ↓↘→ △ | R2 | ↓↘→ □ (custo) |
|---|---|---|---|---|---|---|---|---|'''.replace('| \n','|\n'))
for i,line in enumerate(sys.stdin.read().splitlines()[:134]):
    name=line.split('\t')[1].replace('|','\\|')
    path=root/f'm{i}.bin'
    if not path.exists():
        print(f'| {name} | indisponível | — | — | — | — | — | — |')
        continue
    m=struct.unpack('>357i',path.read_bytes())
    ids=m[63:76]
    k=0
    chain=str(ids[k])
    seen=set()
    while k not in seen and m[194+k]:
        seen.add(k)
        edge=m[194+k]
        k=abs(edge)-1
        assert k<4 and ids[k]
        chain+=(' → ' if edge<0 else ' ⇒ ')+str(ids[k])
    totals.update(actors=1,chains=bool(seen),three=len(seen)>=2,special=bool(ids[4]),
                  super=bool(ids[5]),both=bool(ids[4] and ids[5]),charge=bool(m[200]),
                  multi=sum(x.bit_count()>1 for x in m[201:214]),moves=sum(map(bool,ids)))
    columns=[name,chain,*[str(x or '—') for x in ids[1:4]]]
    for n,c in zip(ids[4:6],m[198:200]):
        columns.append(f'{n} ({c})' if n else '—')
    state,helper,cost=struct.unpack_from(">3i",casts,13524*i)
    print('| '+' | '.join(columns+[str(m[200] or 10),f'{state} ({cost})' if state else '—'])+' |')
print(totals,file=sys.stderr)
