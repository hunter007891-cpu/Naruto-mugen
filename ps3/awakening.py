"""Extra body and CNS motion, separate from the 134 menu positions."""
import gzip
from pathlib import Path
import sys
from combat_assets import fighter

root,out=map(Path,sys.argv[1:])
folder=root/'chars/G6_Tobi'
motion,body=fighter(folder,folder,serious=True)
(out/'m134.bin').write_bytes(motion)
(out/'p134.gz').write_bytes(gzip.compress(body,6,mtime=0))
