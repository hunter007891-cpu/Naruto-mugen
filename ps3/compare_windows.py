"""Pair deterministic input trials by identity. Keep gains AND regressions."""
import csv
from collections import defaultdict
from pathlib import Path
import sys


def trials(path):
    by_key = {}
    with Path(path).open() as src:
        for row in csv.DictReader(src, delimiter='\t'):
            key = tuple(int(row[k]) for k in ('actor', 'state', 'target', 'dir', 'gap'))
            if key in by_key:
                raise ValueError(f'{path} duplicate {key}')
            by_key[key] = {name: int(value) for name, value in row.items()}
    return by_key


def compare(old, new):
    if not old or old.keys() != new.keys():
        raise ValueError('different inputs')
    grouped = defaultdict(list)
    for key, a in old.items():
        b = new[key]
        if not (a['entered'] and b['entered'] and a['end'] and b['end']):
            raise ValueError(f'incomplete trial {key}')
        grouped[key[:2]].append((a, b))
    print('actor state cases hitsOld hitsNew peakOld peakNew maxDamageOld maxDamageNew higher lower lost gained'.replace(' ', '\t'))
    for (actor, state), pairs in sorted(grouped.items()):
        if len(pairs) != 134 * 2 * 3:
            raise ValueError(f'incomplete roster for {actor}, {state}')
        print(actor, state, len(pairs),
              *(sum(p[i]['damage'] > 0 for p in pairs) for i in range(2)),
              *(max(p[i][k] for p in pairs) for k in ('combo', 'damage') for i in range(2)),
              sum(a['damage'] < b['damage'] for a, b in pairs),
              sum(a['damage'] > b['damage'] for a, b in pairs),
              sum(a['damage'] > 0 == b['damage'] for a, b in pairs),
              sum(b['damage'] > 0 == a['damage'] for a, b in pairs), sep='\t')


if __name__ == '__main__':
    compare(*(trials(path) for path in sys.argv[1:]))
