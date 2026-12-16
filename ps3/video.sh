#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$2=="FPS:" && $3+0>0' fps24.txt > amostras24.txt
python3 "$repo/ps3/captions.py" amostras24.txt fps24.srt
ffmpeg -loglevel error -y -i menu24.mp4 -vf "subtitles=fps24.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate24.mp4
