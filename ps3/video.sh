#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<60000' fps19.txt > amostras19.txt
python3 "$repo/ps3/captions.py" amostras19.txt fps19.srt
ffmpeg -loglevel error -y -i menu19.mp4 -t 60 -vf "subtitles=fps19.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 19 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate19.mp4
