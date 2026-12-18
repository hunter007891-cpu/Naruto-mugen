#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$2=="FPS:" && $3+0>0' fps32.txt > amostras32.txt
python3 "$repo/ps3/captions.py" amostras32.txt fps32.srt
ffmpeg -loglevel error -y -i menu32.mp4 -vf "subtitles=fps32.srt:force_style='Alignment=2,MarginV=4,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate32.mp4
