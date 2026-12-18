"""Compare every available fighter with Madara at five spacings, both directions."""
import gzip
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

d=Path(sys.argv[1])
src=Path(__file__).resolve().parent
import zlib
entries=(d/"entries.bin").read_bytes()
casts=gzip.decompress((d/"casts.gz").read_bytes())
assert len(casts)==134*13524
def actor(i):
    raw=gzip.decompress((d/f'p{i}.gz').read_bytes())
    count=sum(struct.unpack_from('>19I',raw,4))
    if i==134: return (d/"m134.bin").read_bytes()+raw[:80+276*count]+bytes(13524+40)
    off,size=struct.unpack_from(">II",entries,i*8)
    art=zlib.decompress(entries[off:off+size])
    n=sum(struct.unpack_from(">10I",art))
    assert len(art)-40-276*n<=1500000
    return (d/f'm{i}.bin').read_bytes()+raw[:80+276*count]+casts[13524*i:13524*(i+1)]+art[:40+276*n]
if __name__=="__main__":
    with tempfile.TemporaryDirectory() as tmp:
        exe=Path(tmp)/'roster'
        subprocess.run(['gcc','-O2','-std=c11','-fsanitize=undefined',src/'test_roster.c',src/'menu.c','-lz','-o',exe],check=True)
        data=bytearray(actor(100))
        for i in range(134):
            if (d/f'p{i}.gz').exists():
                data.extend(struct.pack('>I',i)+actor(i))
        roster=data[len(actor(100)):]
        subprocess.run([exe],input=(d/"controllers.bin").read_bytes()[:134*2048]+roster+roster+data,check=True)
