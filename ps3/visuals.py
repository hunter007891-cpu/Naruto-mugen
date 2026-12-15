"""Read original cursor, timer, portrait and selection art for 720p."""
import gzip
import struct
import subprocess
import sys
from pathlib import Path
from assets import SFF


def export(root,out,slots,portraits_only=False):
    data=root/'data'
    system=SFF(data/'systemHD.sff')
    with gzip.open(out/'ui.gz','wb') as f:
        for g in (160,170,151):
            f.write(system.sprite((g,0))[0].tobytes())
        timer=SFF(data/'MugenClimax/fightHD.sff').sprite((11,1))[0]
        f.write(timer.tobytes())
    for i,line in enumerate(slots[:134]):
        if not (out/f'p{i}.gz').exists(): continue
        folder=root/'chars'/line.split('\t')[1]
        s=SFF(max(folder.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
        try:
            panel,x,y=s.sprite((9000,95))
            if panel.size!=(1280,168): print('portrait size',i,panel.size)
            pixels=panel.crop((402,0,882,138)).tobytes()
        except (KeyError,ValueError,OSError):
            print('missing portrait',i)
            pixels=bytes(480*138*4)
        (out/f'h{i}.gz').write_bytes(gzip.compress(pixels,4,mtime=0))
    if portraits_only: return
    # 24 kHz mono G.711 to keep the download within GitHub's single-file limit.
    for i in range(3):
        p=out/f'music{i}.pcm'
        p.write_bytes(subprocess.run(['ffmpeg','-loglevel','error','-f','s16be','-ar','24000',
            '-ac','1','-i','pipe:0','-f','mulaw','pipe:1'],input=p.read_bytes(),
            stdout=subprocess.PIPE,check=True).stdout)


if __name__=='__main__':
    export(Path(sys.argv[1]),Path(sys.argv[2]),sys.stdin.read().splitlines(),"--portraits-only" in sys.argv)
