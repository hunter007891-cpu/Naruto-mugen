"""Read real release records and test C contact at and beyond each leading edge."""
import gzip
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

root=Path(sys.argv[1])
src=Path(__file__).resolve().parent
stream=bytearray()
for i in range(134):
    path=root/f'p{i}.gz'
    if not path.exists(): continue
    stream.extend((root/f'm{i}.bin').read_bytes())
    raw=gzip.decompress(path.read_bytes())
    counts=struct.unpack_from('>19I',raw,4)
    for state in (4,5,*range(8,19)):
        stream.extend(struct.pack('>I',counts[state]))
        for j in range(sum(counts[:state]),sum(counts[:state+1])):
            off=80+276*j
            n=struct.unpack_from('>h',raw,off+16)[0]
            stream.extend(struct.pack('>I',n))
            for h in range(n):
                stream.extend(struct.pack('>4i',*struct.unpack_from('>4h',raw,off+20+8*h)))
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/'contacts'
    subprocess.run(['gcc','-std=c11','-Wall','-fsanitize=undefined',src/'test_contacts.c',src/'menu.c','-lz','-o',exe],check=True)
    subprocess.run([exe],input=stream,check=True)
