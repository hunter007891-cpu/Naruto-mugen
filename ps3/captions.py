"""Use actual RPCS3 window-title samples, in milliseconds from capture start."""
import statistics
import sys
from pathlib import Path


def clock(ms):
    minutes, rem = divmod(ms, 60000)
    return f'{minutes//60:02d}:{minutes%60:02d}:{rem//1000:02d},{rem%1000:03d}'


samples = []
for line in Path(sys.argv[1]).read_text().splitlines():
    stamp, tag, number, *_ = line.split()
    if tag != 'FPS:':
        raise ValueError(line)
    samples.append((int(stamp), float(number)))
with Path(sys.argv[2]).open('w') as out:
    for i, (ms, fps) in enumerate(samples):
        end = samples[i+1][0] if i+1 < len(samples) else ms+1000
        align = r"{\an9}" if 18000 <= ms < 38000 else ""
        print(i+1, clock(ms)+' --> '+clock(end), f'{align}RPCS3   {fps:.2f} FPS   |   OpenGL', '',sep='\n',file=out)
values = [n for _,n in samples]
print('samples, min, median, max',len(values),min(values),statistics.median(values),max(values))
