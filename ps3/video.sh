#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<40000' fps15.txt > amostras15.txt
python3 "$repo/ps3/captions.py" amostras15.txt fps15.srt
ffmpeg -loglevel error -y -i menu15.mp4 -t 40 -vf "subtitles=fps15.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate15.mp4
