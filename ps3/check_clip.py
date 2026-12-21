"""Compare a captured RPCS3 audio window to short PCM excerpts in the supplied SND."""
import sys
import subprocess
from pathlib import Path
import numpy as np
from scipy.signal import correlate
from hud import bank,pcm

def peaks(video,snd,start,end):
    buf=subprocess.check_output(['ffmpeg','-v','error','-i',video,'-vn','-ac','1','-ar','16000','-f','f32le','-'])
    mix=np.frombuffer(buf,'<f4').astype(float)[start*16000:end*16000]
    energy=np.r_[0,np.cumsum(mix**2)]
    for (group,num),blob in bank(snd).items():
        try:
            ref=np.frombuffer(pcm(blob),'>i2').astype(float)
        except (ValueError,EOFError):
            continue
        if len(ref)<1600 or len(ref)>len(mix) or not np.any(ref): continue
        power=energy[len(ref):]-energy[:-len(ref)]
        corr=correlate(mix,ref,mode='valid',method='fft')
        corr/=np.sqrt(np.maximum(1.e-12,power*np.sum(ref**2)))
        at=corr.argmax()
        yield float(corr[at]),group,num,start+at/16000

if __name__=='__main__':
    for score,g,n,t in sorted(peaks(sys.argv[1],Path(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4])),reverse=True):
        print(g,n,'%.3f'%t,'%.4f'%score,sep='\t')
