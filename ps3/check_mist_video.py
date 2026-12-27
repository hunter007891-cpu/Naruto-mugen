"""Measure an actual duelo capture, using input times, not emulator ticks."""
from pathlib import Path
from statistics import median
import math
import re
import subprocess
import sys


def sample(folder, tag):
    def lines(prefix):
        return (folder / f'{prefix}duelo{tag}.txt').read_text().splitlines()
    keys = [(int(t),k) for t,k in (line.split() for line in lines('steps'))]
    pause = next(t for t,k in keys if k=='Return')
    # Within the fixed duelo script the first square after the VS screen
    # triggers the mist. The fourth attack in the sequence invokes water.
    start = next(t for t,k in keys if k=='z')
    water = max(t for t,k in keys if k=='x' and start<t<pause)
    assert start < water < pause
    fps = []
    for line in lines('fps'):
        match = re.match(r'(\d+) FPS: ([0-9.]+)',line)
        if match and start <= int(match[1]) < pause:
            fps.append(float(match[2]))
    print(tag,'fog to pause',start,pause,'samples',len(fps),'min',min(fps),'median',median(fps))
    for label,a,b in [('fog',start+3500,water),('water command',water,water+6000)]:
        # Crop the HUD and the FPS label. Use luma at full capture resolution.
        cmd=['ffmpeg','-nostdin','-v','error','-threads','2','-ss',str(a/1000),
             '-i',str(folder/f'Duelo{tag}.mp4'),'-t',str((b-a)/1000),'-vf',
             'fps=5,crop=1280:480:0:140,format=gray','-f','rawvideo','-']
        samples=[]
        with subprocess.Popen(cmd,stdout=subprocess.PIPE) as ff:
            while True:
                y=ff.stdout.read(1280*480)
                if not y:
                    break
                assert len(y)==1280*480
                samples.append(100*sum(y.count(i) for i in range(245,256))/len(y))
        assert ff.returncode==0 and abs(len(samples)-math.ceil((b-a)/200))<=1
        print(tag,label,'frames',len(samples),'luma >=245, percent median and max',
              round(median(samples),3),round(max(samples),3))


if __name__=='__main__':
    sample(Path(sys.argv[1]),sys.argv[2])
