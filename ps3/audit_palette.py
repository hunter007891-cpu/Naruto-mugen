"""Compare linked SFF2 records against the previous source-palette behavior."""
import sys
from collections import defaultdict
from pathlib import Path
from assets import SFF
from combat_assets import actions
from cancels import field,definition

def audit(folder,i):
    files,d=definition(folder)
    s=SFF(files[field(d,'sprite').strip('"')])
    if not hasattr(s,'index'):return
    used=defaultdict(set)
    for n,frames in actions(files[field(d,'anim').strip('"')]).items():
        for key,*_ in frames:used[key].add(n)
    for key,row in s.index.items():
        if row[8] or key not in used:continue
        src=row
        for _ in range(32):
            if src[8]:break
            src=s.records[src[4]]
        assert src[8]
        if src[-2]==row[-2] or src[5]==12:continue
        after=s.sprite(key)[0]
        try:
            s.index[key]=(*row[:-2],src[-2],row[-1])
            before=s.sprite(key)[0]
        finally:
            s.index[key]=row
        if after.tobytes()!=before.tobytes():
            print(i,folder.name,*key,src[-2],row[-2],','.join(map(str,sorted(used[key]))),
                  before.getbbox()==after.getbbox(),sep='\t')

if __name__=='__main__':
    names=[r.split('\t')[1] for r in sys.stdin.read().splitlines()[:134]]
    assert len(set(names))==134
    for i,name in enumerate(names):audit(Path(sys.argv[1])/'chars'/name,i)
