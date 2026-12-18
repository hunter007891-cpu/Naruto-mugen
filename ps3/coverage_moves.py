"""Report usable slots from the actual release, including unavailable fighters."""
from pathlib import Path
from collections import Counter
import struct
import sys

root=Path(sys.argv[1])
totals=Counter()
rules=(root/"controllers.bin").read_bytes()
def starter(i,button,down,fallback):
    # Grounded at rest, with no meter. Follow the same order as controller.h.
    for row in struct.iter_unpack('>6B5H',rules[i*2048:(i+1)*2048]):
        code,keys,flags,t,height,ai,lo,hi,near,far,cost=row
        if not code: break
        if ai or code&15 or not keys&button or flags&3==2: continue
        if t or height or cost or near or far!=65535: continue
        if (flags>>4)&3 not in (0,1+down): continue
        return (code>>4)-1
    return fallback
import gzip
casts=gzip.decompress((root/"casts.gz").read_bytes())
print('''# Golpes da versão 0.33

O banco [ESPECIAIS](ESPECIAIS.md) tem prioridade sobre estes comandos antigos. Os números são estados CNS. As aberturas consideram o personagem parado no chão, sem barra, sem restrição de alcance e com controles padrão. O traço indica ausência de golpe convertido. A sequência de X aceita novo toque após contato quando há seta → e exige acerto quando há seta ⇒. O número entre parênteses é o custo de energia. Segure R2 para carregar chakra. O ganho padrão é 10 por ciclo. A classificação especial e super usa o limiar de 2000 pontos do port. A lista indica os dados carregados, sem garantir a execução completa do script.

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
    k=starter(i,1,0,0)
    chain=str(ids[k] or '—')
    seen=set()
    while k not in seen and (m[214+10*k]&255):
        seen.add(k)
        word=m[214+10*k]
        edge=word&255
        k=edge-1
        assert k<13 and ids[k]
        chain+=(' → ' if ((word>>8)&255)==edge else ' ⇒ ')+str(ids[k])
    totals.update(actors=1,chains=bool(seen),three=len(seen)>=2,special=bool(ids[4]),
                  super=bool(ids[5]),both=bool(ids[4] and ids[5]),charge=bool(m[200]),
                  multi=sum(x.bit_count()>1 for x in m[201:214]),moves=sum(map(bool,ids)))
    columns=[name,chain,*[str(x or '—') for x in [ids[starter(i,2,0,1)],ids[starter(i,4,0,2)],ids[starter(i,4,1,3)]]]]
    for n,c in zip(ids[4:6],m[198:200]):
        columns.append("—" if i==0 and n==18100 else f'{n} ({c})' if n else '—')
    state,helper,cost=struct.unpack_from(">3i",casts,13524*i)
    print('| '+' | '.join(columns+[str(m[200] or 10),f'{state} ({cost})' if state else '—'])+' |')
print(totals,file=sys.stderr)
