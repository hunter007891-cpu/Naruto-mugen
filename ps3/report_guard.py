"""Summarize mirrored transitions and keep negative results visible."""
from collections import defaultdict
from pathlib import Path
import sys
from report_keys import commands

def pairs(path,column):
    groups=defaultdict(dict)
    for line in path.read_text().splitlines()[1:]:
        cols=list(map(int,line.split('\t')))
        i,b,n,d=cols[:4]
        if cols[column]:groups[i,n,b][d]=cols[column]
    return {k:v for k,v in groups.items() if len(v)==2}

def main():
    tech,free,guard=map(Path,sys.argv[1:])
    info={}
    for line in tech.read_text().splitlines():
        i,folder,n,key,label,cost,*_=line.split('\t')
        if cost.isdigit():info[int(i),int(n)]=(folder,int(key),label,cost)
    entered=pairs(free,4); landed=pairs(free,5); continuous=pairs(guard,6)
    for title,rows in [('entrada',entered),('contato',landed),('sem intervalo observado',continuous)]:
        print(title,len(rows),len({k[0] for k in rows}),len({k[:2] for k in rows}),file=sys.stderr)
    print('''# Conexões e teste de defesa da 0.39.2

Cada linha representa uma abertura e uma técnica. Faça o comando logo no impacto, invertendo as direções se o adversário estiver à esquerda. Distâncias em unidades do port, primeiro com o adversário à direita, depois à esquerda. Cada valor é a primeira distância que funcionou entre 100 e 380, em passos de 40. O teste usou chakra cheio e um alvo de índice 100.

**Contínuo** indica que nos dois sentidos o adversário tentou defender após o primeiro contato e continuou em reação até o golpe seguinte, com contador mínimo de dois e sem guarda registrada. **Contato** indica acerto contra o alvo passivo nos dois sentidos, sem passar no critério anterior. A tabela cobre os casos positivos e não garante o mesmo resultado em outras distâncias ou contra outros personagens. Os TSV contêm também as falhas. Os nomes vêm dos arquivos do jogo e podem ser genéricos.

| Pasta | Abertura | Comando | Técnica | Estado | Chakra | Resultado | Distâncias |
|---|---|---|---|---|---|---|---|''')
    for i,n,b in sorted(landed.keys()|continuous.keys()):
        folder,key,label,cost=info[i,n]
        k=i,n,b
        d=continuous.get(k) or landed[k]
        result='Contínuo' if k in continuous else 'Contato'
        print('| '+' | '.join((folder,('X','□','△')[b],commands[key],label.replace('|','/'),str(n),cost,result,f'{d[1]} / {d[-1]}'))+' |')
if __name__=='__main__':main()
