"""Print only tested links, separate from command shortcuts."""
from pathlib import Path
from collections import defaultdict
import sys
slots,tests=map(Path,sys.argv[1:])
profiles=[x.split('\t')[1] for x in slots.read_text().splitlines()[:134]]
pairs=defaultdict(dict)
for line in tests.read_text().splitlines()[1:]:
    i,x,y,d,f,s,g=map(int,line.split('\t'))
    if g:pairs[i,x,y][d]=f,s,g
print('''# Sequências de dois botões da 0.39.5

Cada célula lista o segundo botão que acertou depois do primeiro. Entre parênteses aparece a primeira distância testada que funcionou em cada sentido, direita e esquerda. O alvo ficou parado. Uma célula vazia indica ausência de confirmação no teste. As sequências têm duas entradas separadas.

| Pasta | Começando com X | Começando com □ | Começando com △ |
|---|---|---|---|''')
total=actors=0
for i,name in enumerate(profiles):
    groups=[]
    for x in range(3):
        row=[]
        for y,key in enumerate('X□△'):
            hits=pairs[i,x,y]
            if len(hits)!=2:continue
            row.append(f'{key} ({hits[1][2]}/{hits[-1][2]})')
            total+=1
        groups.append(', '.join(row))
    actors+=int(any(groups))
    print('| '+' | '.join([name,*groups])+' |')
print(total,actors,file=sys.stderr)
