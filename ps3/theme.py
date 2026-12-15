"""Build target-order UI data for Battle Climax HD."""
from pathlib import Path
import io
import re
import struct
import subprocess
import sys
import numpy as np
from PIL import Image, ImageFont, ImageDraw
from assets import SFF


def lz5(data, size):
    src = iter(data)
    raw = bytearray()
    recycled = bits = 0
    while len(raw) < size:
        control = next(src)
        for flag in range(8):
            token = next(src)
            if control & (1 << flag):
                length = token & 63
                if length:
                    recycled = (recycled << 2) | (token >> 6)
                    bits += 2
                    if bits == 8:
                        distance = recycled + 1
                        recycled = bits = 0
                    else:
                        distance = next(src) + 1
                    length += 1
                else:
                    distance = (token << 2) + next(src) + 1
                    length = next(src) + 3
                for _ in range(length):
                    raw.append(raw[-distance])
            else:
                raw.extend([token & 31] * ((token >> 5) or next(src) + 8))
            if len(raw) >= size:
                break
    if len(raw) != size:
        raise ValueError('bad LZ5 size')
    return bytes(raw)


def intro(sff, text, base, output, selection=False):
    tracks = []
    numbers = [150,151,156,152,153,154,155] if selection else range(100,107)
    for number in numbers:
        block = text.split('[Begin Action %d]' % number)[1].split('[')[0]
        frames = []
        for line in block.splitlines():
            if not re.match(r'^-?\d+,',line):
                continue
            g,n,x,y,t = map(int,line.split(',')[:5])
            frames.extend([(g,n,x,y)] * t)
        tracks.append(frames)
    previous = np.zeros((720,1280),dtype='>u4')
    cache = {}
    with output.open('wb') as out:
        length = max(map(len,tracks))
        out.write(struct.pack('>I',length))
        for tick in range(length):
            page = base.copy()
            for action,seq in zip(numbers,tracks):
                if tick >= len(seq):
                    continue
                g,n,x,y = seq[tick]
                if g<0 or (g,n) not in sff.index:
                    continue
                if (g,n) not in cache:
                    cache[g,n] = sff.sprite((g,n))
                im,ax,ay = cache[g,n]
                if action in (100,150) and tick >= 20:
                    im = im.copy()
                    im.putalpha(im.getchannel('A').point(lambda a:a*(30-tick)/10))
                if action == 103:
                    x = int(-800 * max(0,14-tick)/14)
                if action == 104:
                    scale = min(tick/14,1)
                    if not scale:
                        continue
                    im = im.resize((round(im.width*scale),im.height))
                    ax = round(ax*scale)
                    x,y = -320,293
                if action in (152,153):
                    x = round(x * max(0,18-tick)/18)
                    if tick>=20:
                        im = im.copy()
                        im.putalpha(im.getchannel('A').point(lambda a:a*(28-tick)/8))
                if action in (154,155):
                    f = min(1,tick/18)
                    if not f:
                        continue
                    if action==154:
                        im=im.resize((round(im.width*f),im.height))
                        ax=round(ax*f)
                    else:
                        im=im.resize((im.width,max(1,round(im.height*f))))
                        ay=round(ay*f)
                        x,y=-1,622
                page.alpha_composite(im,(640+x-ax,y-ay))
            pix = np.frombuffer(page.convert('RGB').tobytes('raw','XRGB'),dtype='>u4').reshape(720,1280)
            # Encode changed horizontal spans, joining gaps under eight pixels.
            spans = []
            for y,row in enumerate(pix != previous):
                xs = np.flatnonzero(row)
                if not len(xs):
                    continue
                cuts = np.flatnonzero(np.diff(xs)>8)
                for left,right in zip(np.r_[0,cuts+1],np.r_[cuts,len(xs)-1]):
                    a,b = int(xs[left]),int(xs[right])+1
                    spans.append(struct.pack('>II',1280*y+a,b-a)+pix[y,a:b].tobytes())
            out.write(struct.pack('>I',len(spans)))
            out.writelines(spans)
            previous = pix


def audio(data, dest):
    def convert(blob, name, rate):
        subprocess.run(['ffmpeg','-loglevel','error','-y','-i','pipe:0','-ac','1',
                        '-ar',str(rate),'-f','s16be',str(dest/name)], input=blob,check=True)
    for i,name in enumerate(['MENU.mp3','select.mp3']):
        convert((data/name).read_bytes(), f'music{i}.pcm',24000)
    snd = (data/'system.snd').read_bytes()
    count,p = struct.unpack_from('<II',snd,16)
    for _ in range(count):
        nxt,size,group,index = struct.unpack_from('<IIII',snd,p)
        if group == 100 and index in range(3):
            convert(snd[p+16:p+16+size],f'sfx{index}.pcm',48000)
        p = nxt


def build_theme(data,dest):
    s = SFF(data/'systemHD.sff')
    f = SFF(data/'MugenClimax/Main_Menu.sff')
    text = (data/'systemHD.def').read_text('latin1')
    def paint(page,k):
        im,x,y = s.sprite(k)
        page.alpha_composite(im,(640-x,-y))
    base = Image.new('RGBA',(1280,720),'black')
    paint(base,(2,0))
    for k in [(2,1),(2,2),(3,0)]:
        paint(base,k)
    with (dest/'title.bin').open('wb') as out:
        for i in range(11):
            page = base.copy()
            page.alpha_composite(f.sprite((0,65+i))[0])
            out.write(page.convert('RGB').tobytes('raw','XRGB'))
            if i==0:
                intro(s,text,page,dest/'intro.bin')
        opt = Image.new('RGBA',base.size,'black')
        for k in [(400,0),(0,2),(400,2)]:
            paint(opt,k)
        out.write(opt.convert('RGB').tobytes('raw','XRGB'))
    with (dest/'motion.bin').open('wb') as out:
        # Precompute coverage so scrolling text stays behind the foreground.
        cover = Image.new('RGBA',base.size)
        for k in [(2,1),(2,2),(3,0)]:
            paint(cover,k)
        out.write(cover.getchannel('A').tobytes())
        for i in range(11):
            out.write(f.sprite((0,65+i))[0].getchannel('A').tobytes())
        for k in [(1,4),(1,5),(1,6),(1,7),(2,3),(400,1),(400,3)]:
            im,x,y = s.sprite(k)
            a,b,c,d = im.getbbox()
            out.write(struct.pack('>4i',640-x+a,b-y,c-a,d-b))
            out.write(np.asarray(im.crop((a,b,c,d)))[:,:,[3,0,1,2]].tobytes())
    font = ImageFont.truetype('DejaVuSansMono-Bold.ttf',23)
    with (dest/'letters.bin').open('wb') as out:
        for i in range(32,127):
            glyph = Image.new('L',(15,30))
            ImageDraw.Draw(glyph).text((0,0),chr(i),fill=255,font=font)
            out.write(glyph.tobytes())
    audio(data,dest)


if __name__ == '__main__':
    build_theme(Path(sys.argv[1]),Path(sys.argv[2]))
