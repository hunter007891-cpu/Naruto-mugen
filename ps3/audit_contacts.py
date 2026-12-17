"""List human CNS transitions actually present in converted records."""
import struct
import sys
from pathlib import Path
from contact_rules import VERSION


def report(directory, names):
    rows = []
    total = fighters = 0
    for i, name in enumerate(names):
        raw = (directory/f'm{i}.bin').read_bytes()
        record = struct.unpack('>357i',raw)
        if record[194] != VERSION:
            raise ValueError(f'{name} cache incompatível')
        ids = record[63:76]
        transitions = []
        for source,state in enumerate(ids):
            for button in range(3):
                word = record[214+10*source+button]
                for shift,event in [(0,'acerto'),(8,'defesa')]:
                    dest = (word>>shift)&255
                    if not dest:
                        continue
                    if not state or dest>13 or not ids[dest-1]:
                        raise ValueError(f'{name} referência inválida')
                    tick=(word>>(16+shift))&255
                    if tick: event+=f", tempo ≥ {tick}"
                    transitions.append(f'{state} → {ids[dest-1]} ({"abc"[button]}, {event})')
        total += len(transitions)
        fighters += bool(transitions)
        rows.append(f'| {i+1} | {name} | '+(' · '.join(transitions) or '—')+' |')
    print('# Transições CNS de contato\n')
    print(f'{fighters} de {len(names)} pastas têm ao menos uma ligação compilada. '
          f'{total} destinos por botão e resultado. Uma ligação após acerto e defesa conta duas vezes. '
          'O traço indica ausência de regra convertida. Não comprova ausência de combo no original. '
          'A tabela não testa se a distância permite o segundo acerto.\n')
    print('| Nº | Pasta | Origem → destino (comando, condição) |\n|---|---|---|')
    print(*rows,sep='\n')


if __name__=='__main__':
    names = [row.strip().split('\t')[1] for row in sys.stdin if row.startswith('C\t')][:134]
    if len(names)!=134:
        raise ValueError('Esperados 134 personagens')
    report(Path(sys.argv[1]),names)
