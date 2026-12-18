#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$2=="FPS:" && $3+0>0' fps34.txt > amostras34.txt
python3 "$repo/ps3/captions.py" amostras34.txt fps34.srt
ffmpeg -loglevel error -y -i menu34.mp4 -vf "subtitles=fps34.srt:force_style='Alignment=2,MarginV=4,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate34.mp4
