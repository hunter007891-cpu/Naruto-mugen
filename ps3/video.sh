#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<60000' fps16.txt > amostras16.txt
python3 "$repo/ps3/captions.py" amostras16.txt fps16.srt
ffmpeg -loglevel error -y -i menu16.mp4 -t 60 -vf "subtitles=fps16.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate16.mp4
