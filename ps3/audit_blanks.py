"""Reconvert from AIR. Every allowed blank must originate in a negative group."""
import gzip
from pathlib import Path
import sys
from combat_assets import fighter

root,d = map(Path,sys.argv[1:])
for i,row in enumerate(list(sys.stdin)[:134]):
    folder=root/'chars'/row.strip().split('\t')[1]
    blanks=[]
    meta,body=fighter(folder,folder,blank=blanks)
    assert meta==(d/f'm{i}.bin').read_bytes(),folder
    assert body==gzip.decompress((d/f'p{i}.gz').read_bytes()),folder
    for action,j,anim,g,n in blanks:
        assert g<0
        print(i,action,j,anim,g,n,file=sys.stderr)
