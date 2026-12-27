"""Build a self-contained USRDIR from an installed 01.21 or 01.22."""
from pathlib import Path
import hashlib
import re
import shutil
import struct
import sys
import zlib

VERSIONS = ('3921','3920','3919','3918','3917','3916','3913','3910','393','')
COUNT = 139
ENTRY = struct.Struct('>II')

def pack(root, output, key, hashes):
    # Only copy the exact stream used in 01.21. A stale installation must fail
    # the build instead of silently replacing a technique with an older version.
    with output.open('xb') as dest:
        dest.write(bytes(COUNT * ENTRY.size))
        for slot, expected in enumerate(hashes):
            for version in VERSIONS:
                path = root / (key + version + '.bin')
                if not path.is_file():
                    continue
                with path.open('rb') as src:
                    src.seek(slot * ENTRY.size)
                    offset, size = ENTRY.unpack(src.read(ENTRY.size))
                    if not size or offset < COUNT * ENTRY.size or size > 5 * 1048576:
                        continue
                    src.seek(offset)
                    data = src.read(size)
                if len(data) != size or zlib.crc32(data) != expected:
                    continue
                decoder = zlib.decompressobj()
                raw = decoder.decompress(data, 10 * 1048576 + 1)
                if not decoder.eof or not raw or len(raw) > 10 * 1048576:
                    raise ValueError((path,slot,'invalid stream'))
                at = dest.seek(0,2)
                dest.write(data)
                dest.seek(slot * ENTRY.size)
                dest.write(ENTRY.pack(at,size))
                print(key, slot, path.name, at, size, f'{expected:08x}', sep='\t')
                break
            else:
                raise ValueError(f'No verified {key} record for slot {slot}')

def main(root, out):
    header = Path(__file__).with_name('bank_ids.h').read_text()
    pairs = re.findall(r'^\{(0x\w+),(0x\w+),',header,re.M)
    if len(pairs) != COUNT:
        raise ValueError('Expected bank_ids.h')
    out.mkdir(parents=True,exist_ok=False)
    # Never copy saves, player imports, logs or configuration from the emulator.
    manifest=Path(__file__).with_name('assets3922.sha256')
    paths={Path(row[66:]):row[:64] for row in manifest.read_text().splitlines()}
    for rel in paths:
        if rel.is_absolute() or '..' in rel.parts:
            raise ValueError(rel)
        if rel.as_posix() in ('tech.bin','cues.bin','EBOOT.BIN'):
            continue
        target = out/rel
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(root/rel, target)
    for i,key in enumerate(('tech','cues')):
        pack(root, out/(key+'.bin'), key, [int(pair[i],16) for pair in pairs])

    for rel, expected in paths.items():
        with (out/rel).open('rb') as stream:
            if hashlib.file_digest(stream,'sha256').hexdigest()!=expected:
                raise ValueError(f'Unexpected content in {rel}')

if __name__ == '__main__':
    main(*map(Path,sys.argv[1:]))
