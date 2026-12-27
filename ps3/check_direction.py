"""Compare actual raw DEF imports against all 134 installed back walks."""
import csv,gzip,sys,zlib
from pathlib import Path
from struct import unpack_from
from direction_tracks import existing_pixels
from bank_ids import record


def check(game,table):
    with table.open() as src:
        rows=list(csv.DictReader(src,delimiter='\t'))
    assert len(rows)==134
    frames=ok=0
    with (game/'steps3926.bin').open('rb') as bank:
        for slot,row in enumerate(rows):
            assert int(row['slot'])==slot and int(row['loaded'])
            raw=zlib.decompress(record(bank,slot))
            forward,back,body,count=unpack_from('>3iB',raw)
            assert (forward,back,count)==tuple(int(row[k]) for k in ('jump_fwd','jump_back','frames')),slot
            if body:
                pixels=gzip.decompress((game/f'p{slot}.gz').read_bytes())
                pixels=pixels[80+276*sum(unpack_from('>19I',pixels,4)):]
            else:
                pixels=existing_pixels(game,slot)+raw[14+count*276:]
            ticks=digest=0
            for i in range(count):
                start,w,h,x,y,t=unpack_from('>I5h',raw,14+i*276)
                ticks+=t
                assert start+4*w*h<=len(pixels)
                visible=bytearray(pixels[start:start+4*w*h])
                for k in range(3,len(visible),4):
                    if not visible[k]:visible[k-3:k]=bytes(3)
                digest=zlib.crc32(visible,digest)
            assert ticks==int(row['ticks']),slot
            frames+=count
            if digest==int(row['walk_crc'],16):ok+=1
            else:print('different walk pixels',slot)
    print('matching frame counts, ticks, velocities',len(rows),'frames',frames,'matching RGBA',ok)
    assert ok==len(rows)


if __name__=='__main__':
    check(*map(Path,sys.argv[1:]))
