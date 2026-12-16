"""Compile the supplied menu sheets into a big-endian RGBA atlas."""
import gzip
from pathlib import Path
import sys
from PIL import Image, ImageDraw

source=Path(__file__).with_name('menu_art')
def sheet(name):
    return Image.open(next(source.glob('*'+name+'.*'))).convert('RGBA')

with gzip.GzipFile(str(Path(sys.argv[1])/'menu.gz'),'wb',mtime=0) as out:
    def put(im,w,h):
        out.write(im.resize((w,h),Image.Resampling.LANCZOS).tobytes())
    # Key only the white exterior of the supplied JPEG.
    paper=sheet('42237')
    ImageDraw.floodfill(paper,(0,0),(0,0,0,0),thresh=110)
    put(paper.crop((79,72,1186,724)),1060,548)
    ribbon=sheet('07244')
    put(ribbon.crop((19,75,1061,282)),562,77)
    edge=sheet('39756').resize((1232,672),Image.Resampling.LANCZOS)
    for y in (0,540):
        for x in (0,960):
            put(edge.crop((x,y,x+272,y+132)),272,132)
    for name in ('54253','66713'):
        font=sheet(name)
        for n in range(26):
            x=77+round((n%13)*66.7)
            y=235+88*(n//13)
            put(font.crop((x-31,y,x+32,y+80)),24,32)
        for n in range(10):
            x=134+75*((n+9)%10)
            put(font.crop((x-31,658,x+32,738)),24,32)
    pad=sheet('27898')
    for x,y in [(360,94),(227,94),(493,94),(93,94),(836,89),(983,89),(836,194),(983,194)]:
        put(pad.crop((x-65,y-61,x+65,y+61)),34,32)
    arrow=sheet('94439').crop((34,520,180,646))
    for rot in (0,90,180,270):
        put(arrow.rotate(rot,expand=True),33,29)
