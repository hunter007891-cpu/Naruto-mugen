"""Read stderr of check_roster.py, with the original slots on stdin."""
import sys
from pathlib import Path

names=[s.strip().split('\t')[1] for s in list(sys.stdin)[:134] if s.startswith('C\t')]
rows=[list(map(int,line.split()[1:])) for line in Path(sys.argv[1]).read_text().splitlines() if line.startswith('mixed ')]
assert len(rows)==len(names)==134
print('''# Variantes mistas da 0.32

Simulação com Madara parado de 120 a 680 unidades em passos de 20. O teste exige que o segundo golpe diferente acerte dentro do contador de combo. Cada sentido pode ter conectado a uma distância diferente. A simulação registra o contato mesmo quando o defensor já poderia reagir. Uma falha vale apenas para os cenários testados.

| Seleção | X → Quadrado | Quadrado → X |
|---|---|---|''')
labels=['sem acerto','para a esquerda','para a direita','ambos os lados']
for i,a,b in rows:
    print(f'| {names[i]} | {labels[a]} | {labels[b]} |')
