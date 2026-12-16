"""Pack the supplied full portrait and original VersusBG art for the PS3."""
from pathlib import Path
import gzip,sys
from PIL import Image
from assets import SFF

root,out=map(Path,sys.argv[1:])
portrait=Image.open(Path(__file__).with_name('Hunter.png')).convert('RGBA')
assert portrait.size==(510,687)
with gzip.open(out/'hunter.gz','wb') as f: f.write(portrait.tobytes())
s=SFF(root/'data/systemHD.sff')
background=Image.new('RGBA',(1280,720),'black')
for n,y in [(0,0),(1,0),(2,0),(4,0),(6,110),(7,360),(8,0),(9,0)]:
    sprite,u,v=s.sprite((200,n))
    background.alpha_composite(sprite,(640-u,y-v))
background.convert('RGB').save(out/'versus.jpg',quality=94)
