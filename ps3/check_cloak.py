"""Verify the default child form against SFF independently of its aura atlas."""
from pathlib import Path
import gzip
import struct
import sys
from unittest.mock import patch

import combat_assets

root,out=map(Path,sys.argv[1:])
folder=root/'chars/G6_Naruto_Kid_1_Tail'
with patch.object(combat_assets,'cloak_rules',return_value={}):
    _,reference=combat_assets.fighter(folder,folder)
actual=gzip.decompress((out/'p1.gz').read_bytes())
# First word is a legacy height estimate including the optional aura.
assert reference[4:80]==actual[4:80]
total=sum(struct.unpack_from('>19I',actual,4))
start=80+total*276

def body(raw,j):
    offset,w,h,x,y,_,flip=struct.unpack_from('>I6h',raw,80+276*j)
    pixels=raw[start+offset:start+offset+4*w*h]
    # Compare coordinates relative to the AIR axis, even if cropping differs.
    return {(x+(w-1-k%w if flip else k%w),y+k//w):pixels[4*k:4*k+3]
            for k in range(w*h) if pixels[4*k+3]==255}

for j in range(total):
    assert body(actual,j)==body(reference,j),j
    header=80+276*j
    assert actual[header+12:header+276]==reference[header+12:header+276]
assert any(0<a<255 for a in actual[start+3::4])
print(total,'frames retain original body, timing and collisions without aura')
