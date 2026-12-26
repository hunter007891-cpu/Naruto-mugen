"""Build the 01.19 delta from a read-only 01.18 installation and supplied PC data."""
import sys, gzip, zlib, re
from pathlib import Path
from struct import pack, unpack_from, pack_into
from io import StringIO
from add_costumes import rewrite
from appearance import COSTUMES,compact
from combat_assets import fighter,actions
from combat_cues import compile_actor,bank
from bank_ids import record
from techniques import compile_book,command_list
from cancels import definition,field,blocks,sources
from normal_routes import transitions
from costume_tracks import tracks
from patch_banks import write_record
from retreat import compile_dash
from verify_overlay import decode

def palette(f,i,base,out):
    m,b=fighter(f,f)
    assert m==(base/f'm{i}.bin').read_bytes()
    prev=gzip.decompress((base/f'p{i}.gz').read_bytes())
    end=80+276*sum(unpack_from('>19I',b,4))
    assert len(prev)==len(b) and b[4:end]==prev[4:end]
    b=prev[:4]+b[4:]
    changes=[]
    for j in range(80,end,276):
        off,w,h=unpack_from('>Ihh',b,j)
        start=end+off
        if b[start:start+w*h*4]!=prev[start:start+w*h*4]:changes.append((j-80)//276)
    assert changes and max(changes)<unpack_from('>I',b,4)[0],changes
    print('palette',i,changes)
    (out/f'p{i}.gz').write_bytes(gzip.compress(b,mtime=0))

def sage(f,i,base,out):
    cmd,text=sources(f)
    states=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*\]',text)
    states=dict(zip(states[1::2],states[2::2]))
    starts=[]
    for c in blocks(cmd):
        v=field(c,'value')
        if field(c,'type')!='changestate' or not v.isdigit() or 'triggerall=var(2)=1' not in compact(c):continue
        if 'trigger1=ctrl' not in compact(c) or 'power' in c:continue
        mask=sum(1<<'abc'.index(k) for k in set(re.findall(r'command\s*=\s*"([abc])"',c)))
        if mask:starts.append((0,int(v),0,mask,int('statetype=a' in compact(c)),0))
    requested=list(dict.fromkeys(r[1] for r in starts))
    links=starts+transitions(states,requested)
    requested=list(dict.fromkeys(r[1] for r in links))
    assert len(requested)==12 and len(starts)==4,links
    pairs=[(n,k) for n,c,k,l in command_list(f)]+[(n,k) for k,n in enumerate(requested,12)]
    log=StringIO()
    blob=compile_book(f,log,i,side=80,linked=pairs,capture_set={n for n,k in pairs})
    (out/'profile3919.tsv').write_text(log.getvalue())
    raw=zlib.decompress(blob)
    assert unpack_from('>i',raw,8)[0]==0
    book=zlib.compress(raw[:8]+pack('>i',len(links))+b''.join(pack('>3H3B',*r) for r in links)+raw[12:])
    moves=decode(book)[1]
    assert len(moves)==19 and all((n,k) in moves for n,k in pairs if k>=12)
    print('links',len(links),len(moves))
    guide=bytearray((base/'guide.bin').read_bytes())
    guide[1344*i:1344*(i+1)]=bytes(1344)
    ids=set()
    for j,line in enumerate(log.getvalue().splitlines()):
        row=line.split('\t')
        if row[5]=='pendente':continue
        ids.update(map(int,row[6].split(',')))
        if int(row[3])<12:
            pack_into('>ii48s',guide,(24*i+j)*56,int(row[2]),int(row[3]),row[4].encode('ascii')[:47])
    (out/'guide.bin').write_bytes(guide)
    events,_,_,missing=compile_actor((i,f,ids,bank(f.parent.parent/'data/common.snd')),texture_scale=.45,random_states=ids)
    print('events',len(events),missing)
    with (base/'poses.bin').open('rb') as poses:
        body=zlib.decompress(record(poses,i))
    room=1500000-(len(body)-32-276*sum(body[:32:2]))
    dash,meta=compile_dash(f,room,COSTUMES[f.name])
    print('dash',meta)
    rewrite(base/'retreat.bin',out/'retreat.bin',{i:zlib.compress(dash,6)},134,12)
    return book,events

def war(f,i,base):
    # The costume replacement in 01.18 still held the timings of AIR 1000.
    files,d=definition(f)
    frames=actions(files[field(d,'anim')],True,first=True)[21000]
    with (base/'tech3918.bin').open('rb') as bankfile:
        raw=bytearray(zlib.decompress(record(bankfile,i)))
    size=unpack_from('>I',raw,4)[0]
    atlas=len(raw)-size
    (root,n,count,pos,src),=[v for v in tracks(raw) if v[1]==1000]
    assert len(frames)==count
    data=bytearray()
    total=0
    for key,x,y,t,flip,hit,hurt in frames:
        p=atlas+src
        old=unpack_from('>10i',raw,p)
        print('war',key,old[7],t,len(hit),len(hurt),old[8:])
        assert 0<t<=600 and (old[6]&1)==int(flip)
        boxes=hit+hurt
        data.extend(raw[p:p+28]+pack('>iii',t,len(hit),len(hurt))+b''.join(pack('>4i',*b) for b in boxes))
        src+=40+16*sum(old[-2:])
        total+=t
    assert total==112 and size+len(data)<=9000000
    pack_into('>i',raw,pos+40,size)
    pack_into('>i',raw,pos+24,total)
    pack_into('>i',raw,4,size+len(data))
    result=zlib.compress(raw+data)
    decode(result)
    return result

def build(root,base,out,names):
    out.mkdir(exist_ok=True,parents=True)
    assert len(set(names))==len(names)==134
    for name in ('G6_Zabuza','C-Rin','G6_MaskedMan','G6_Obito'):
        palette(root/'chars'/name,names.index(name),base,out)
    with (out/'tech3919.bin').open('wb') as book,(out/'cues3919.bin').open('wb') as cues:
        book.write(bytes(139*8))
        cues.write(bytes(139*8))
        name='G6_Jiraiya_Sennin'
        i=names.index(name)
        blob,sound=sage(root/'chars'/name,i,base,out)
        write_record(book,i,blob)
        write_record(cues,i,sound)
        name='G6_Sakura_War'
        i=names.index(name)
        write_record(book,i,war(root/'chars'/name,i,base))
        from linked_routes import expand
        name="G6_Obito_Rikudou"
        i=names.index(name)
        blob,sound=expand(root/"chars"/name,base,i)
        write_record(book,i,blob)
        write_record(cues,i,sound)

if __name__=='__main__':
    build(*map(Path,sys.argv[1:]),[r.split('\t')[1] for r in sys.stdin.read().splitlines()[:134]])
