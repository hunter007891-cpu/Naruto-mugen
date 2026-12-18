"""Document only routes that reached the target from both sides in test_chains."""
from pathlib import Path
from collections import defaultdict
import sys
rows,tech=map(Path,sys.argv[1:])
info={}
for row in tech.read_text().splitlines():
    i,folder,n,key,label,cost,*_=row.split('\t')
    if cost.isdigit():info[int(i),int(n)]=(folder,int(key),label,cost)
passed=defaultdict(set)
for row in rows.read_text().splitlines()[1:]:
    i,start,n,d,entered,hit,*_=map(int,row.split())
    if hit:passed[i,n,start].add(d)
commands=['','↓↘→ X','↓↘→ □','↓↘→ △','↓↙← X','↓↙← □','↓↙← △','↓↘→ □+X','↓↘→ □+△','↓↘→ X+△']
print('''# Conexões medidas na 0.34

Com o adversário à direita, use uma das aberturas indicadas e faça o comando durante o impacto. Inverta as setas horizontais do outro lado. Cada linha exigiu que o golpe inicial tocasse o alvo e que a técnica seguinte também o atingisse nos dois sentidos em pelo menos uma distância. O teste usa um alvo sem defesa. Ele não verifica se o alvo teria tempo de escapar, nem compara os quadros com o executável de PC.

| Pasta | Abertura | Comando | Técnica | Estado | Custo |
|---|---|---|---|---|---|''')
for (i,n),(folder,key,label,cost) in sorted(info.items()):
    choices=[button for j,button in enumerate(('X','□','△')) if len(passed[i,n,j])==2]
    if choices:print('| '+' | '.join((folder,' ou '.join(choices),commands[key],label,str(n),cost))+' |')
