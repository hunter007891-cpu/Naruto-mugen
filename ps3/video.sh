#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$2=="FPS:" && $3+0>0' fps37.txt > amostras37.txt
python3 "$repo/ps3/captions.py" amostras37.txt fps37.srt
ffmpeg -loglevel error -y -i menu37.mp4 -vf "subtitles=fps37.srt:force_style='Alignment=2,MarginV=4,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate37.mp4
