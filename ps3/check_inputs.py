"""Check emulated pad inputs against the mirrored sweep. Keep misses visible."""
import csv
import sys
from collections import defaultdict
from pathlib import Path

def rows(file):
    with Path(file).open() as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            yield {k:int(v) for k,v in row.items()}

def main(sweep, inputs):
    expected={}
    for r in rows(sweep):
        key=(r['id'],r['state'],int(r['release']>60))
        if key in expected:
            assert expected[key]==r['damage']
        expected[key]=r['damage']
    groups=defaultdict(dict)
    for r in rows(inputs):
        k=(r['actor'],r['state'],int(r['hold']>60))
        assert k in expected and r['entered']==1, r
        t=(r['target'],r['gap'],r['dir'])
        assert t not in groups[k]
        groups[k][t]=r['damage'],r['combo']
    assert groups.keys()==expected.keys()
    print('profile','state','held','gap','trials','damage_positive','peak','asymmetric_pairs',sep='\t')
    for k,g in groups.items():
        assert len(g)==804 and max(d for d,c in g.values())==expected[k],k
        for gap in (200,400,600):
            pairs=[(g[i,gap,-1],g[i,gap,1]) for i in range(134)]
            damage=[d for pair in pairs for d,c in pair]
            print(*k,gap,len(damage),sum(d>0 for d in damage),max(damage),
                  sum(l!=r for l,r in pairs),sep='\t')

if __name__=='__main__':
    main(*sys.argv[1:])
