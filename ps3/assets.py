"""Convert the supplied HD theme to XRGB pages for the Cell PPU."""
import io
import re
import struct
import sys
from pathlib import Path
from PIL import Image


def rle8(data, size):
    result = bytearray()
    stream = iter(data)
    for b in stream:
        if b & 0xc0 == 0x40:
            result.extend([next(stream)] * (b & 63))
        else:
            result.append(b)
        if len(result) > size:
            raise ValueError("RLE overflow")
    if len(result) != size:
        raise ValueError("short RLE")
    return bytes(result)


class SFF:
    def __init__(self, path):
        self.b = path.read_bytes()
        if self.b[:12] != b'ElecbyteSpr\0' or self.b[15] not in (1,2):
            raise ValueError(path)
        if self.b[15] == 1:
            # Linked PCX sprites retain their own axes. Shared palettes are
            # inherited in archive order, not in AIR playback order.
            self.legacy={}
            entries=[]
            palette=b''
            count,off=struct.unpack_from('<II',self.b,20)
            for _ in range(count):
                nxt,length,x,y,g,i,link,shared=struct.unpack_from('<IIhhHHHB',self.b,off)
                if length:
                    raw=self.b[off+32:off+32+length]
                    if not shared and len(raw)>=769 and raw[-769]==12:
                        palette=raw[-769:]
                    entry=(off+32,length,palette if shared else b'')
                elif link<len(entries):
                    entry=entries[link]
                else:
                    entry=None
                entries.append(entry)
                if entry: self.legacy.setdefault((g,i),(*entry,x,y))
                if not nxt: break
                off=nxt
            return
        table, count, self.pal, self.npal, self.data, _, self.shared = struct.unpack_from('<7I', self.b, 36)
        self.index = {}
        self.keys = []
        self.records = []
        for i in range(count):
            rec = struct.unpack_from('<HHHHhhHBBIIHH', self.b, table + 28*i)
            self.keys.append(rec[:2])
            self.records.append(rec[2:])
            self.index[rec[:2]] = rec[2:]

    def sprite(self, key):
        if self.b[15] == 1:
            offset,length,palette,x,y=self.legacy[key]
            raw=self.b[offset:offset+length]
            im=Image.open(io.BytesIO(raw+palette))
            im.info['transparency']=0
            return im.convert('RGBA'),x,y
        w,h,x,y,link,fmt,depth,off,size,pal,flags = self.index[key]
        # SFF v2 links address the table by index. Duplicate group/image
        # numbers are legal and must not redirect the link back to itself.
        visited=set()
        while not size:
            if link in visited or link>=len(self.records):
                raise ValueError('invalid sprite link')
            visited.add(link)
            # A link shares indexed pixels only. The requesting record
            # owns its palette and axes even after multiple indirections.
            w,h,_,_,link,fmt,depth,off,size,_,flags=self.records[link]
        off += self.shared if flags & 1 else self.data
        data = self.b[off+4:off+size]
        if fmt in (10,12):
            im = Image.open(io.BytesIO(data))
            if im.size != (w,h):
                raise ValueError(key)
            if fmt == 12:
                return im.convert('RGBA'), x,y
            im = Image.frombytes('P',(w,h),im.tobytes())
        elif fmt == 4:
            from theme import lz5
            im = Image.frombytes("P",(w,h),lz5(data,w*h))
        elif fmt == 2:
            im = Image.frombytes('P',(w,h),rle8(data,w*h))
        else:
            raise ValueError((key,fmt))
        for _ in range(32):
            if pal>=self.npal:raise ValueError("palette index")
            link,offset,length = struct.unpack_from('<HII',self.b,self.pal+16*pal+6)
            if length:
                break
            pal = link
        if not length or length>1024 or length%4 or self.data+offset+length>len(self.b):
            raise ValueError('missing palette')
        colors = self.b[self.data+offset:self.data+offset+length]
        im.putpalette(colors,'RGBA')
        im.info['transparency'] = 0
        return im.convert('RGBA'),x,y


def build(root, dest):
    data = root/'data'
    system = SFF(data/'systemHD.sff')
    def layer(canvas, key, dx=0, dy=0):
        im,x,y = system.sprite(key)
        canvas.alpha_composite(im,(640-x+dx,dy-y))

    from theme import build_theme, intro
    build_theme(data,dest)
    with (dest/'title.bin').open('ab') as out:
        base = Image.new('RGBA',(1280,720),'black')
        grid = Image.new('RGBA',base.size,'black')
        for i in (1,2,10,11,3,4,5,6):
            layer(grid,(0,i))
        chars = {p.name.lower():p for p in (root/'chars').iterdir()}
        entries = [line.split('\t') for line in sys.stdin.read().splitlines()]
        names = [n for kind,n in entries if kind=='C']
        stages = [Path(n).stem for kind,n in entries if kind=='S' and
                  Path(n).stem!='Hidden Leaf Village Reconstruction']
        if len(stages)!=29:
            raise ValueError('unexpected stage list')
        with (dest/'names.bin').open('wb') as labels:
            for n in names+stages:
                name = n.removeprefix('G6_').replace('_',' ')
                labels.write(struct.pack('64s',name.encode('ascii')[:63]))
        if len(names)!=135 or names[-1].lower()!='randomselect':
            raise ValueError('unexpected roster')
        portraits = []
        for i,name in enumerate(names[:-1]):
            folder = chars[name.lower()]
            files = sorted(folder.glob('*.[sS][fF][fF]'),key=lambda p:p.stem.lower()!=name.lower())
            archive = SFF(files[0])
            im = archive.sprite((9000,0))[0]
            portraits.append(files[0])
            grid.alpha_composite(im.resize((43,21)),(391+57*(i%9),72+35*(i//9)))
        out.write(grid.convert('RGB').tobytes('raw','XRGB'))
        with (dest/'faces.bin').open('wb') as faces:
            for path in portraits:
                im,x,y = SFF(path).sprite((9000,1))
                # The 9000,1 atlas anchors opposite portraits on either side of its axis.
                for start,origin in ((0,1),(906,1279)):
                    panel = grid.crop((start,54,start+374,690))
                    panel.alpha_composite(im,(origin-start-x,-y))
                    faces.write(panel.convert('RGB').tobytes('raw','XRGB'))
        print('roster',len(names))
        intro(system,(data/'systemHD.def').read_text('latin1'),grid,dest/'reveal.bin',True)
if __name__ == '__main__':
    build(Path(sys.argv[1]),Path(sys.argv[2]))
