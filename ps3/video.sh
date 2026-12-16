#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<60000' fps20.txt > amostras20.txt
python3 "$repo/ps3/captions.py" amostras20.txt fps20.srt
ffmpeg -loglevel error -y -i menu20.mp4 -t 60 -vf "subtitles=fps20.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate20.mp4
