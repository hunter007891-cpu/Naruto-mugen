"""Compare matched native input runs. The baseline is a port build, not PC."""
import csv
import sys
from collections import defaultdict
from itertools import zip_longest

def scan(path):
    with open(path) as f:
        for row in csv.DictReader(f, delimiter='\t'):
            yield {k: int(v) for k, v in row.items()}

def key(row):
    return tuple(row[x] for x in ('actor','state','target','dir','gap'))

trials = defaultdict(list)
seen = set()
for old,new in zip_longest(scan(sys.argv[1]),scan(sys.argv[2])):
    assert old and new and key(old)==key(new) and key(new) not in seen
    seen.add(key(new))
    assert old['entered'] and old['end']
    assert new['entered'] and new['end'] and new['launch'] and new['color']
    assert new['combo']>1 and new['damage']>0
    trials[key(new)[:2]].append((old,new))
assert len(seen)==8040
print('actor','state','runs','old_peak','new_peak','old_max_damage','new_max_damage',
      'launch','color','bound',sep='\t')
for (actor,state),cases in trials.items():
    assert {key(row)[2:] for _,row in cases}=={
        (i,d,g) for i in range(134) for d in (-1,1) for g in (200,400,600)}
    print(actor,state,len(cases),
          *(max(pair[j][k] for pair in cases) for k in ('combo','damage') for j in range(2)),
          *(sum(row[k]>0 for _,row in cases) for k in ('launch','color','bound')),sep='\t')
