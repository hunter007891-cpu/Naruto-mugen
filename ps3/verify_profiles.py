"""Verify simulated inputs, not just the presence of move IDs in an archive."""
import sys
from pathlib import Path
from collections import Counter

def verify(path):
    rows=[tuple(map(int,l.split())) for l in path.read_text().splitlines()[1:]]
    expected={(i,k,d,g) for i in (48,93) for k in range(37 if i==48 else 30)
              for d in (-1,1) for g in range(80,561,40)}
    assert len(rows)==len(expected) and {r[:4] for r in rows}==expected
    assert all(0<r[-1]<=850 for r in rows)
    for side in (-1,1):
        sage=[r for r in rows if r[0]==48 and r[2]==side]
        # State 15310 accepts A and B on MoveHit. C is absent in the CNS.
        valid=set(range(30))-{5,14,23}
        assert {r[1] for r in sage if r[6] and r[8]>0}==valid
        assert all(not r[6] for r in sage if r[1] in (5,14,23))
        assert all(r[6]==15620 for r in sage if 27<=r[1]<30 and r[6])
        # Jiraiya Sennin turns on Time=5 and hits behind the target.
        # A visited state alone cannot detect a lost third strike.
        chase=[r for r in sage if r[6]==15320]
        assert len(chase)==56 and all(r[8]==50 for r in chase)
        specials=Counter(r[4] for r in sage if r[1]>=30 and r[8]>0)
        assert set(specials)=={17000,17200,1100,17300,17500,18000,18200}
        obito=[r for r in rows if r[0]==93 and r[2]==side and r[1]==26]
        assert any(r[4:8]==(2400,2410,2420,2430) and r[8]>0 for r in obito)
        assert all(not r[5] for r in obito if r[8]==0)
        print(side,'special contacts',dict(specials),'fourth state',sum(bool(r[7]) for r in obito))
    print(len(rows),'input trials OK')

if __name__=='__main__':verify(Path(sys.argv[1]))
