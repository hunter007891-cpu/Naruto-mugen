"""Continue helpers which have come to rest before their first Clsn1."""
import re,zlib
from io import StringIO
from struct import pack,pack_into,unpack_from
from bank_ids import record
from cancels import sources,field,blocks,definition
from combat_assets import actions
from combat_cues import compile_actor,bank
from techniques import controls,compile_book,time,fields
from branch_tracks import compact
from normal_routes import transitions
from verify_overlay import decode
from add_summons import merge_book,merge_cues

def compact_book(blob):
    """Drop unreachable data from superseded routes, preserving all move hashes."""
    header,paths=decode(blob)
    source=zlib.decompress(blob)
    size=unpack_from('>i',source,4)[0]
    raw=bytearray(source[:-size])
    data=source[-size:]
    off=8+len(header)
    atlas=bytearray()
    chunks={}
    def store(chunk):
        if chunk not in chunks:
            chunks[chunk]=len(atlas)
            atlas.extend(chunk)
        return chunks[chunk]
    for _ in paths:
        nt,ns=unpack_from('>ii',raw,off+12)
        off+=48
        for j in range(nt):
            at,count=unpack_from('>ii',raw,off+40)
            records=bytearray()
            for _ in range(count):
                px,w,h,*_,na,nh=unpack_from('>10i',data,at)
                end=at+40+16*(na+nh)
                records.extend(pack('>I',store(data[px:px+w*h*4]))+data[at+4:end])
                at=end
            pack_into('>I',raw,off+40,store(bytes(records)))
            off+=164
        for j in range(ns):
            at,n=unpack_from('>ii',raw,off+4)
            pack_into('>I',raw,off+4,store(data[at:at+n*2]))
            off+=12
    pack_into('>i',raw,4,len(atlas))
    result=zlib.compress(raw+atlas)
    assert decode(result)==(header,paths)
    return result

def advance(h,states,clips,root):
    body=states[h['stateno']]
    head=fields(body.split('[')[0])
    assert head['physics']=='n' and head['velset']=='0,0'
    clip=clips[int(head['anim'])]
    x,y=map(int,h['pos'].split(','))
    vx=vy=t=0
    contact=0
    for frame in clip:
        if frame[5]:break
        contact+=frame[3]
    else:raise ValueError('no active frames')
    for c in controls(body):
        if c.get('type')=='velset':
            when=time(c['trigger1'],clip)
            assert t<=when<=contact
            x+=vx*(when-t)
            y+=vy*(when-t)
            t=when
            vx,vy=int(c['x']),int(c['y'])
        if c.get('type')=='changestate' and compact(c['trigger1'])=='root,stateno='+str(root):
            assert not vx and not vy
            return dict(h,stateno=c['value'],pos=f'{x},{y}')
    raise ValueError('missing helper transition')

def expand(folder,base,i):
    files,d=definition(folder)
    clips=actions(files[field(d,'anim')],True,first=True)
    parts=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*\]',sources(folder)[1])
    states=dict(zip(parts[1::2],parts[2::2]))
    def read(k):
        with (base/(k+'3918.bin')).open('rb') as f:return record(f,i)
    old=read('tech')
    original=decode(old)[1]
    raw=zlib.decompress(compact_book(old))
    count,size,nr=unpack_from('>3i',raw)
    rows=[unpack_from('>3H3B',raw,12+9*j) for j in range(nr)]
    h,=[c for c in controls(states['2400']) if c.get('type')=='helper' and c['id']=='2405']
    assert compact(h['trigger1'])=='time=0'
    carry={}
    for n in (2410,2420):
        h=advance(h,states,clips,n)
        carry[n]=h
    for a,b,helper,buttons,gate,age in transitions(states,[2400,2410]):
        if (a,b)==(2400,2410) or a==2410:
            rows.append((a,b,int(carry[a]['stateno']) if a in carry else helper,buttons,gate,age))
    for c in blocks(states['2420']):
        gate=compact(fields(c).get('triggerall',''))
        test=re.fullmatch(r'\(helper\(2405\),movecontact&&helper\(2405\),time>(\d+)\)\|\|\(time>10&&numhelper\(2405\)=0\)',gate)
        button=re.fullmatch(r'ailevel=0&&command="([abc])"',compact(field(c,'trigger1')))
        if test and button and field(c,'type')=='changestate':
            rows.append((2420,int(field(c,'value')),int(h['stateno']),1<<'abc'.index(button[1]),3,int(test[1])+1))
    assert len(rows)==nr+6,rows[nr:]
    result=zlib.compress(pack('>3i',count,size,len(rows))+b''.join(pack('>3H3B',*r) for r in rows)+raw[12+9*nr:])
    ids=set()
    for k,n in enumerate((2410,2420,2430),21):
        for side in (80,64,56,40):
            log=StringIO()
            blob=compile_book(folder,log,i,side=side,linked=(n,k),capture_set={n},carry=carry)
            row=log.getvalue().strip().split('\t')
            assert row[5]=='0',row
            merged=merge_book(result,blob)
            if merged:break
        assert merged,n
        result=merged
        ids.update(map(int,row[6].split(',')))
        print('carry',n,side,row[6],unpack_from('>i',zlib.decompress(result),4)[0])
    new=decode(result)[1]
    assert all(new[k]==v for k,v in original.items())
    events,_,_,missing=compile_actor((i,folder,ids,bank(folder.parent.parent/'data/common.snd')),texture_scale=.45,random_states=ids)
    print('events',i,missing)
    return result,merge_cues(read('cues'),events,ids,share=True)
