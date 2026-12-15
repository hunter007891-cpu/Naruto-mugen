import gzip
import re
import sys
from pathlib import Path
from assets import SFF

root,art,out=map(Path,sys.argv[1:])
font=SFF(art/'data/MugenClimax/VP_MBCStage.sff')
with gzip.open(out/'tiles.gz','wb') as f:
    for line in sys.stdin.read().splitlines():
        if not line.startswith('S') or 'Reconstruction' in line: continue
        stage=(root/line.split('\t')[1]).read_text('latin1')
        code=re.search(r'(?im)^\s*(?:display)?name\s*=\s*"([^"])\s*"',stage)[1]
        image=font.sprite((0,ord(code)))[0]
        f.write(image.resize((199,53)).tobytes())
