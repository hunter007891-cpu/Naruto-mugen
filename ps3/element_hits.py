"""Compile complete AnimElem HitDef schedules with exact SND references.

Only accept a state if all its HitDefs have unambiguous element triggers.
Sound offsets point into the verified cue payload or its per-player suffix.
"""
from pathlib import Path
import re
import struct
import sys
import zlib

from bank_ids import record
from contact_follow import follow, sparks
from combat_cues import samples
from hud import bank
from impact_bank import palette, compact
from techniques import sources, definition, field, controls, pack, FORMS
from patch_banks import groups, write_record


def schedule(body):
    hits = []
    for section in re.split(r'(?m)^\s*\[state\b',body)[1:]:
        if not re.search(r'(?m)^\s*type\s*=\s*hitdef\s*$',section):
            continue
        lines = re.findall(r'(?m)^\s*(trigger\w+)\s*=\s*([^\n]*)',section)
        keys = [k for k,_ in lines]
        if not lines or len(set(keys)) != len(keys) or set(keys) != {
                'trigger'+str(j+1) for j in range(len(keys))}:
            return []
        c = controls('[state '+section)[0]
        if 'p1stateno' in c or int(c.get('damage','0').split(',')[0])<=0:
            return []
        elements = []
        for _,expr in lines:
            for term in compact(expr).split('||'):
                m = re.fullmatch(r'animelem=(\d+)',term)
                if not m or not 1<=int(m[1])<=256:
                    return []
                elements.append(int(m[1]))
        hits.append((elements,c))
    if len(hits)<2:
        return []
    flat = [(n,c) for elements,c in hits for n in elements]
    if len({n for n,c in flat})!=len(flat):
        return []
    return sorted(flat,key=lambda row:row[0])


def velocity(expr):
    expr = compact(expr)
    # The conditional is evaluated at contact, relative to the attack axis.
    m = re.fullmatch(r'(-?\d+),ifelse\(p2bodydisty<0,(-?\d+),(-?\d+)\)',expr)
    if m:
        return [4000*int(m[k]) for k in (1,3,2)]
    x,_,y = expr.partition(',')
    return [int(float(v or '0')*4000) for v in (x,y,y)]


def pair(s):
    x,_,y = s.partition(',')
    return [int(x),int(y or 0)]


def sound_refs(expr):
    expr=compact(expr)
    if expr in ('','-1'):
        return []
    m=re.fullmatch(r's(\d+),(\d+)(?:\+random%([123]))?',expr)
    if not m:
        raise ValueError(expr)
    return [(int(m[1]),int(m[2])+i) for i in range(int(m[3] or 1))]


def actor(i, folder, base, ids):
    _,text = sources(folder)
    sections=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*(?:,[^\]\n]*)?\]',text)
    states={}
    for n,v in zip(sections[1::2],sections[2::2]):
        states.setdefault(int(n),v)
    tracks=[]
    for state in sorted(ids):
        body=states.get(state,'')
        if body.count('hitdef')<2:
            continue
        try:
            for element,c in schedule(body):
                tracks.append((state,element,c))
        except ValueError as exc:
            print(i,state,'nonliteral',exc,file=sys.stderr)
    if not tracks:
        return None
    for version in ('3910','393',''):
        with (base/('cues'+version+'.bin')).open('rb') as f:
            blob=record(f,i)
        if blob:
            break
    raw=zlib.decompress(blob)
    original=raw[4+32*struct.unpack_from('>I',raw)[0]:]
    files,cfg=definition(folder)
    snd=bank(files[field(cfg,'sound').strip('"')])
    extra=bytearray()
    used={}
    def audio(ref):
        if ref not in used:
            data=samples(snd[ref])
            assert data
            off=original.find(data)
            if off<0 or off%2:
                off=len(original)+len(extra)
                extra.extend(data)
            used[ref]=[off,len(data)//2]
        return used[ref]
    rows=[]
    for n,el,c in tracks:
        ground=velocity(c.get('ground.velocity','0'))
        air=velocity(c.get('air.velocity','0'))
        hit=sound_refs(c.get('hitsound',''))
        guard=sound_refs(c.get('guardsound',''))
        assert len(guard)<=1
        sounds=sum((audio(ref) for ref in hit),[])+[0,0]*(3-len(hit))
        sounds+=audio(guard[0]) if guard else [0,0]
        row=[n,el,*pair(c['damage']),*pair(c['pausetime']),int(c['ground.hittime']),
             *ground[:2],*air,int(c.get('fall','0')),int(c.get('fall.recover','1')),
             int(c.get('envshake.time','0')),len(hit),*sounds,*palette(c)]
        assert len(row)==38
        rows.append(pack(*row,*follow(states,n,c,el)))
        print(i,folder.name,n,el,*row[2:7],row[14],row[24],c.get('hitsound','-1'),
              c.get('guardsound','-1'),c.get('p2stateno','-'),sep='\t')
    assert len(rows)<=64 and len(original)+len(extra)<=3000000
    print(i,len(rows),len(original),len(extra),file=sys.stderr)
    helper,frames,art=sparks(folder,i,states,{n for n,_,_ in tracks})
    if frames: print('effect',i,helper,len(frames),len(art),file=sys.stderr)
    header=pack(i,len(rows),len(original),len(extra),len(frames),*helper)
    return zlib.compress(header+b''.join(rows)+extra+b''.join(frames)+art,6)


def main(root,base,tech,out):
    roster=sys.stdin.read().splitlines()
    compiled=groups(tech.read_text().splitlines())
    print('id','folder','state','element','damage','guard','pause','targetPause',
          'stun','shake','paletteTicks','hitSnd','guardSnd','customP2',sep='\t')
    crc=[]
    with (out/'windows3912.bin').open('wb') as f:
        f.write(bytes(139*8))
        for i in range(139):
            slot=i if i<134 else FORMS[i-134][0]
            folder=root/'chars'/roster[slot].split('\t')[1]
            ids={int(n) for r in compiled[i] if r[5].isdigit() for n in r[6].split(',')}
            payload=actor(i,folder,base,ids)
            if payload:
                write_record(f,i,payload)
            crc.append(zlib.crc32(payload or b''))
    with (out/'window_ids.h').open('w') as h:
        print('// Generated by element_hits.py from the PC profiles and installed sounds.',file=h)
        print('static const unsigned windowCRC[139]={',file=h)
        for j in range(0,len(crc),8):
            print(','.join('0x%08x'%x for x in crc[j:j+8])+',',file=h)
        print('};',file=h)


if __name__=='__main__':
    main(*map(Path,sys.argv[1:]))
