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



def state(text,number):
    m=re.search(r'(?ms)^\s*\[statedef\s+'+str(number)+r'\s*\](.*?)(?=^\s*\[statedef\s+|\Z)',text)
    return m[1] if m else ''


def plan(name,profile,cmd,cns,common,constants):
    # A local StateDef wins over stcommon, including in add004 wrappers.
    fall,ground,air=(state(cns,k) or state(common,k) for k in (5050,5201,5210))
    first=blocks(fall)[0]
    if (field(first,'type'),field(first,'trigger1'),field(first,'value'))==('changestate','1','170'):
        return 0,'redirect170',()
    if 'canrecover' not in fall or 'nothitby' not in air:
        raise ValueError((name,'unrecognized recovery'))
    # Use the reaction flag (var(10)), never the walk or attack offset.
    offset=COSTUMES.get(name,(0,0,0))[2]
    if name in ('G6_Sasuke_Kid_CS2','G6_Sasuke_Hebi_CS2','Ashura_Otsutsuki'):
        flag=4 if name=='Ashura_Otsutsuki' else 2
        candidates={field(b,'value') for b in blocks(cns)
                    if field(b,'type')=='varset' and field(b,'v')=='10'
                    and field(b,'trigger1').replace(' ','')==f'var({flag})=1'}
        if len(candidates)!=1:raise ValueError((name,candidates))
        offset=int(candidates.pop())
    # Boruto's Jogan has its own ChangeAnim even though StateDef has no anim.
    numbers=[]
    for body,n in ((ground,5200),(air,5210)):
        anim=field(body.split('[state')[0],'anim').replace(' ','')
        if anim==str(n)+'+var(10)':number=n+offset
        elif anim==str(n):number=n
        else:
            opts=[b for b in blocks(body) if field(b,'type')=='changeanim' and
                  field(b,'trigger1').replace(' ','')=='time=0']
            var7=int(profile>=134 and FORMS[profile-134][1]==7)
            opts=[field(b,'value').replace(' ','') for b in opts
                  if field(b,'triggerall').replace(' ','') in ('',f'var(7)={var7}')]
            if opts==[str(n)+'+(var(7)*10000)']:number=n+var7*10000
            elif opts==[str(n)]:number=n
            else:raise ValueError((name,n,opts,anim))
        numbers.append(number)
    modern='const(velocity.air.gethit.airrecover.mul.x)' in air
    if modern and re.search(r'(?m)^\s*air\.gethit\.(groundrecover|airrecover)',constants):
        raise ValueError((name,'custom recovery constants need review'))
    # The bound additive layer starts one tick after the body, never
    # supplies hurtboxes, and remains optional in the display settings.
    if name=='G6_Naruto_Kid_1_Tail':
        for n in numbers[:]:
            assert any(field(b,'type')=='explod' and field(b,'id')==str(n) and
                       field(b,'anim').replace(' ','')=='anim+1000' and
                       field(b,'trigger1').replace(' ','')=='time=1' and
                       field(b,'scale').replace(' ','')=='1.2,1.2' for b in blocks(cns))
            numbers.append(n+1000)
    return pairs(cmd),'const' if modern else 'literal',tuple(numbers)


def export(root,slots,out):
    names=[line.split('\t')[1] for line in slots.read_text().splitlines()[:134]]
    assert len(set(names))==134
    hashes=[]
    print('profile\tfolder\tmask\tground\tair\tbytes\tfamily\tAIR\tfall_state:delay')
    with (out/'recovery3929.bin').open('wb') as bank:
        bank.write(bytes(139*8))
        for i,name in enumerate(names+[names[r[0]] for r in FORMS]):
            folder=root/'chars'/name
            files,d=definition(folder)
            cmd,cns=sources(folder)
            hit=sorted(launches(cns))
            common=files.get(field(d,'stcommon').strip('"'))
            text=read(common or root/'data'/'common1.cns')
            mask,family,tracks=plan(name,i,cmd,cns,text,read(files[field(d,'cns').strip('"')]))
            raw=bytes(8)
            if tracks:
                raw=zlib.decompress(build(folder,i,False,tracks=tracks,log=False,exact=True))
                if not mask or not all(raw[2*j] for j in range(len(tracks))):
                    raise ValueError((name,tracks,raw[:2*len(tracks)]))
                if len(tracks)==2:raw=raw[:4]+bytes(4)+raw[4:]
            size=len(raw)-8-276*sum(raw[:8:2])
            print(i,name,mask,raw[0],raw[2],size,family,','.join(map(str,tracks)),
                  *(f'{a}:{b}' for a,b in hit),sep='\t',flush=True)
            if family=='const':mask|=64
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
