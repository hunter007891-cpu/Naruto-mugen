"""Keep the original combat tracks and replace only proven costume frames."""
from pathlib import Path
from struct import unpack_from,pack_into,pack
import sys,zlib,re
from cancels import definition,field,sources,blocks
from combat_assets import SFF,actions
from add_helpers import current
from bank_ids import record
from add_summons import merge_book,merge_cues,write_record
from techniques import compile_book,StringIO
from combat_cues import bank,compile_actor
from normal_routes import transitions
from verify_overlay import decode
from motion import fields
from appearance import compact

def latest(base,k,i):
    with (base/(k+'3917.bin')).open('rb') as f:
        return record(f,i) or current(base,k,i)

def tracks(raw):
    count,size,routes=unpack_from('>3I',raw)
    offset=12+routes*9
    offset+=4+24*unpack_from('>I',raw,offset)[0]
    for _ in range(count):
        state,key,cost,nt,ns=unpack_from('>5i',raw,offset)
        offset+=48
        for j in range(nt):
            v=unpack_from('>41i',raw,offset)
            if not v[4]:yield state,v[3],v[11],offset,v[10]
            offset+=164
        offset+=12*ns
    assert offset==len(raw)-size

def dress(folder,blob,offset):
    files,d=definition(folder)
    clips=actions(files[field(d,'anim')],True,first=True)
    sprites=SFF(files[field(d,'sprite')])
    _,text=sources(folder)
    states=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*\]',text)
    states=dict(zip(states[1::2],states[2::2]))
    raw=bytearray(zlib.decompress(blob))
    size=unpack_from('>i',raw,4)[0]
    data=raw[-size:]
    cache={}
    del raw[-size:]
    for root,n,count,pos,src in tracks(zlib.decompress(blob)):
        b=states.get(str(n),'')
        a=field(b.split('[')[0],'anim')
        if not a.isdigit():continue
        a=int(a)
        dest=None
        for c in blocks(b):
            if field(c,'type')!='changeanim' or compact(field(c,'trigger1'))!='time=0':continue
            val=compact(field(c,'value'))
            gate=compact(field(c,'triggerall'))
            if folder.name=='G6_Sakura_War' and not gate:
                if val=='anim+var(11)':dest=a+offset
                if val.startswith('anim+ifelse(') and 'var(2)=0&&var(14)=1,20000,' in val:dest=a+20000
            if folder.name=='G6_Minato_Jonin' and gate in ('','var(13)=1'):
                if val in ('anim+var(11)','anim+(var(11))'):dest=a+offset
                if val in ('anim+15000','anim+16000'):dest=a+int(val[5:])
            if folder.name=='G6_Kakashi_Sharingan' and gate=='var(2)=1' and val.isdigit():dest=int(val)
        if not dest or len(clips.get(dest,[]))!=count:continue
        frame_data=bytearray()
        for key,x,y,t,flip,_,_ in clips[dest]:
            old=unpack_from('>10i',data,src)
            end=src+40+16*sum(old[-2:])
            # No inferred timing or collision changes in a costume-only patch.
            if key[0]<0:break
            if key not in cache:
                img,ax,ay=sprites.sprite(key)
                box=img.getbbox()
                if not box:break
                img=img.crop(box)
                cache[key]=len(data),img.width,img.height,ax-box[0],ay-box[1]
                data.extend(img.tobytes())
            off,w,h,ax,ay=cache[key]
            frame_data.extend(pack('>7i',off,w,h,x+(ax-w if flip else -ax),y-ay,1000,(old[6]&~1)|int(flip)))
            frame_data.extend(data[src+28:end])
            src=end
        else:
            print('costume',folder.name,n,a,dest,count)
            pack_into('>i',raw,pos+40,len(data))
            data.extend(frame_data)
    assert len(data)<=9000000
    pack_into('>i',raw,4,len(data))
    result=zlib.compress(raw+data,6)
    decode(result)
    return result

def rikudou(folder,base,idx,common):
    cmd,text=sources(folder)
    states=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*\]',text)
    states=dict(zip(states[1::2],states[2::2]))
    starts=[]
    for c in blocks(cmd):
        v=field(c,'value')
        if field(c,'type')!='changestate' or not v.isdigit() or 'triggerall=var(2)=1' not in compact(c):continue
        if 'trigger1=ctrl' not in compact(c) or 'power' in c:continue
        mask=sum(1<<'abc'.index(k) for k in set(re.findall(r'command\s*=\s*"([abc])"',c)))
        if mask:starts.append((0,int(v),0,mask,int('statetype=a' in compact(c)),0))
    assert {s[1] for s in starts}=={2200,2300,2400,2600},starts
    # Retain specials. Base-mode continuations have a different CMD predicate.
    prev=latest(base,'tech',idx)
    source=zlib.decompress(prev)
    size=unpack_from('>I',source,4)[0]
    hdr,old=decode(prev)
    pos=8+len(hdr)
    kept=[]
    for state,key in old:
        n,k,_,nt,ns=unpack_from('>5i',source,pos)
        end=pos+48+nt*164+ns*12
        if key<12:kept.append(source[pos:end])
        pos=end
    requested=[s[1] for s in starts]+[2210,2310,2220,2320,2610]
    links=starts+[row for row in transitions(states,requested) if row[0] in requested and row[1] in requested]
    header=pack('>3i',len(kept),size,len(links))+b''.join(pack('>3H3B',*row) for row in links)+bytes(4)
    result=zlib.compress(header+b''.join(kept)+source[-size:])
    ids=set()
    for key,n in enumerate(requested,12):
        for side in (72,56,40,32):
            log=StringIO()
            blob=compile_book(folder,log,idx,side=side,linked=(n,key),capture_set={n})
            row=log.getvalue().strip().split('\t')
            assert row[5]=='0',row
            new=merge_book(result,blob)
            if new:break
        assert new,n
        print('helper route',n,key,side,row[6])
        result=new
        ids.update(map(int,row[6].split(',')))
    assert all(decode(result)[1][k]==v for k,v in old.items() if k[1]<12)
    events,_,_,missing=compile_actor((idx,folder,ids,common),texture_scale=.45,random_states=ids)
    print('routes',links,'missing',missing)
    return result,merge_cues(latest(base,'cues',idx),events,ids,share=True)

def build(root,base,out,names):
    with (out/'tech3918.bin').open('wb') as book,(out/'cues3918.bin').open('wb') as cues:
        book.write(bytes(139*8))
        cues.write(bytes(139*8))
        for name,offset in [('G6_Sakura_War',2000),('G6_Minato_Jonin',15000),('G6_Kakashi_Sharingan',15000)]:
            i=names.index(name)
            before=latest(base,'tech',i)
            result=dress(root/'chars'/name,before,offset)
            if decode(before)!=decode(result):write_record(book,i,result)
        name='G6_Obito_Rikudou'
        i=names.index(name)
        result,sound=rikudou(root/'chars'/name,base,i,bank(root/'data/common.snd'))
        write_record(book,i,result)
        write_record(cues,i,sound)

if __name__=='__main__':
    build(*map(Path,sys.argv[1:]),[r.split('\t')[1] for r in sys.stdin.read().splitlines()[:134]])
