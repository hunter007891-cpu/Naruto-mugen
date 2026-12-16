#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<60000' fps17.txt > amostras17.txt
python3 "$repo/ps3/captions.py" amostras17.txt fps17.srt
ffmpeg -loglevel error -y -i menu17.mp4 -t 60 -vf "subtitles=fps17.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate17.mp4
