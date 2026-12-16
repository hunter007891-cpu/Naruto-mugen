#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<60000' fps18.txt > amostras18.txt
python3 "$repo/ps3/captions.py" amostras18.txt fps18.srt
ffmpeg -loglevel error -y -i menu18.mp4 -t 60 -vf "subtitles=fps18.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate18.mp4
