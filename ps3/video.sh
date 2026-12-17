#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$2=="FPS:" && $3+0>0' fps31.txt > amostras31.txt
python3 "$repo/ps3/captions.py" amostras31.txt fps31.srt
ffmpeg -loglevel error -y -i menu31.mp4 -vf "subtitles=fps31.srt:force_style='Alignment=2,MarginV=4,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate31.mp4
