#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<25000' fps05.txt > amostras05.txt
python3 "$repo/ps3/captions.py" amostras05.txt fps05.srt
ffmpeg -loglevel error -y -i menu05.mp4 -t 25 -vf "subtitles=fps05.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate05.mp4
