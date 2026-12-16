#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$2=="FPS:" && $3+0>0' fps22.txt > amostras22.txt
python3 "$repo/ps3/captions.py" amostras22.txt fps22.srt
ffmpeg -loglevel error -y -i menu22.mp4 -vf "subtitles=fps22.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate22.mp4
