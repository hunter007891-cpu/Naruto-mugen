#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$2=="FPS:" && $3+0>0' fps23.txt > amostras23.txt
python3 "$repo/ps3/captions.py" amostras23.txt fps23.srt
ffmpeg -loglevel error -y -i menu23.mp4 -vf "subtitles=fps23.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate23.mp4
