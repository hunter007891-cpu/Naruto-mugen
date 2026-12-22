"""Compare original move bytes without relying on relocated atlas offsets."""
from pathlib import Path
from struct import unpack_from
from hashlib import sha256
import sys,zlib
from bank_ids import record

def decode(blob):
    book=zlib.decompress(blob)
    moves,size,routes=unpack_from('>3i',book)
    data=book[-size:]
    start=12+routes*9
    start+=4+24*unpack_from('>i',book,start)[0]
    paths={}
    pos=start
    for _ in range(moves):
        h=sha256()
        state,key,_,parts,sounds=unpack_from('>5i',book,pos)
        h.update(book[pos:pos+48])
        pos+=48
        for j in range(parts):
            h.update(book[pos:pos+40])
            off,count=unpack_from('>2i',book,pos+40)
            h.update(book[pos+44:pos+164])
            pos+=164
            for k in range(count):
                pixels,w,height,*_,nh,na=unpack_from('>10i',data,off)
                end=off+40+16*(nh+na)
                assert end<=size and pixels+w*height*4<=size
                h.update(data[off+4:end])
                h.update(data[pixels:pixels+w*height*4])
                off=end
        for j in range(sounds):
            h.update(book[pos:pos+4])
            off,n=unpack_from('>2i',book,pos+4)
            h.update(data[off:off+2*n])
            pos+=12
        assert (state,key) not in paths
        paths[state,key]=h.hexdigest()
    assert pos==len(book)-size
    return book[8:start],paths

def verify(base):
    with (base/'tech.bin').open('rb') as original, (base/'tech393.bin').open('rb') as previous, (base/'tech3910.bin').open('rb') as latest:
        print('profile','state','key','signature','status',sep='\t')
        for i in range(139):
            blob=record(latest,i)
            if not blob:continue
            links,old=decode(record(previous,i) or record(original,i))
            updated,new=decode(blob)
            assert links==updated and old.keys()<=new.keys(),i
            for k in new:
                assert k not in old or old[k]==new[k],(i,k)
                print(i,*k,new[k],'same' if k in old else 'added',sep='\t')

if __name__=='__main__':verify(Path(sys.argv[1]))
