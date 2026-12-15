"""Compare the host roster reader output with the RAR inventory."""
import json
import sys

with open(sys.argv[1]) as f:
    paths = {p.split('/', 1)[-1].casefold() for p in json.load(f)['paths']}
missing = []
chars = stages = random = 0
for row in sys.stdin:
    kind, name = row.rstrip('\n').split('\t')
    if kind == 'C' and name.casefold() == 'randomselect':
        random += 1
        continue
    if kind == 'C':
        chars += 1
        name = f'chars/{name}/{name}.def'
    elif kind == 'S':
        stages += 1
    else:
        raise ValueError(kind)
    if name.casefold() not in paths:
        missing.append(name)
print(chars, 'personagens,', random, 'aleatório,', stages, 'cenários')
for path in missing:
    print('Ausente:', path)
sys.exit(int(bool(missing) or not chars or not stages))
