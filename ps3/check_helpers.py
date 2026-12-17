"""Confirm that helper effects don't replace body frames in the release."""
import gzip
import struct
import sys
import zlib
from pathlib import Path

root=Path(sys.argv[1])
bank=(root/'entries.bin').read_bytes()
for slot,state,delay,length in [(63,5,5,5),(119,9,6,9)]:
    off,size=struct.unpack_from('>II',bank,slot*8)
    helper=zlib.decompress(bank[off:off+size])
    counts=struct.unpack_from('>10I',helper)
    assert counts[7]==length
    main=gzip.decompress((root/f'p{slot}.gz').read_bytes())
    actions=struct.unpack_from('>19I',main,4)
    start=80+sum(actions[:state])*276
    assert actions[state]==length+2
    time=0
    for j in range(length+2):
        pos=start+276*j
        width,height,x,y,t,flip,na,nh=struct.unpack_from('>8h',main,pos+4)
        assert width>1 and height>1 and nh>0,(slot,j,nh)
        if j<2:
            time+=t
            continue
        fx=40+(sum(counts[:7])+j-2)*276
        assert struct.unpack_from('>h',helper,fx+12)[0]==t
        assert struct.unpack_from('>h',helper,fx+16)[0]==na
    assert time==delay
    print(slot,length,'helper frames with body and hurtbox')
