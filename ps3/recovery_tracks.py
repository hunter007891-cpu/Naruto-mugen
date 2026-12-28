"""Compile explicit recoverable launches and each defender's own CMD/AIR."""
import re
import struct
import sys
import zlib
from pathlib import Path
from appearance import COSTUMES
from cancels import blocks, definition, field, read, sources
from form_rules import FORMS
from movement import build
from patch_banks import write_record

PAIRS = ('a+b','a+c','b+c','x+y','x+z','y+z')


def launches(text):
    # A state number is sufficient only for an unambiguous, literal HitDef.
    sections = re.split(r'(?m)^\s*\[statedef\s+(-?\d+)\b[^\]]*\]',text)
    for state,body in zip(sections[1::2],sections[2::2]):
        if not state.isdigit() or sections[1::2].count(state)!=1:
            continue
        hits = [b for b in blocks(body) if field(b,'type')=='hitdef']
        if len(hits)!=1:
            continue
        hit=hits[0]
        delay=field(hit,r'fall\.recovertime')
        if not delay.isdigit() or field(hit,'fall')!='1' or field(hit,r'fall\.recover') not in ('','1'):
            continue
        if field(hit,'yaccel') not in ('','.35','0.35') or field(hit,r'fall\.damage') not in ('','0'):
            continue
        if int(delay)<=600 and 0<int(state)<65536:
            yield int(state),int(delay)


def pairs(cmd):
    keys={field(c,'command').replace(' ','') for c in re.split(r'(?m)^\s*\[command\]',cmd)
          if field(c,'name')=='"recovery"' and field(c,'time')=='1'}
    return sum(1<<i for i,name in enumerate(PAIRS) if name in keys)


def export(root,slots,out):
    names=[line.split('\t')[1] for line in slots.read_text().splitlines()[:134]]
    assert len(set(names))==134
    hashes=[]
    print('profile\tfolder\tmask\tground\tair\tbytes\tfall_state:delay')
    with (out/'recovery3929.bin').open('wb') as bank:
        bank.write(bytes(139*8))
        for i,name in enumerate(names+[names[r[0]] for r in FORMS]):
            folder=root/'chars'/name
            files,d=definition(folder)
            cmd,cns=sources(folder)
            hit=sorted(launches(cns))
            common=files.get(field(d,'stcommon').strip('"'))
            text=read(common or root/'data'/'common1.cns')
            # The other common state family uses per-DEF Const() values.
            # Never use ordinary recovery art for a giant or another form.
            family=text.partition('[statedef 5210]')[2].split('[statedef')[0]
            literal='canrecover' in text and 'const(' not in family and 'nothitby' in family
            giant=bool(re.search(r'(?m)^\s*value\s*=\s*3461\s*$',text))
            mask=pairs(cmd) if literal and not giant else 0
            raw=bytes(4)
            if mask:
                raw=zlib.decompress(build(folder,i,False,COSTUMES.get(name),tracks=(5200,5210),log=False))
            size=len(raw)-4-276*(raw[0]+raw[2])
            print(i,name,mask,raw[0],raw[2],size,*(f'{a}:{b}' for a,b in hit),sep='\t',flush=True)
            assert len(hit)<=32
            blob=zlib.compress(struct.pack('>BB',mask,len(hit))+b''.join(struct.pack('>HH',*x) for x in hit)+raw)
            write_record(bank,i,blob)
            hashes.append(zlib.crc32(blob))
    header=(out.parent/'recovery_ids.h').open('w')
    print('#pragma once\nstatic const unsigned recovery_crc[139]={',file=header)
    for i in range(0,len(hashes),6):
        print('    '+','.join(f'0x{h:08x}u' for h in hashes[i:i+6])+',',file=header)
    print('};',file=header)
    header.close()


if __name__=='__main__':
    export(*map(Path,sys.argv[1:]))
