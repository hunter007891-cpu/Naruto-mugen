#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<28000' fps06.txt > amostras06.txt
python3 "$repo/ps3/captions.py" amostras06.txt fps06.srt
ffmpeg -loglevel error -y -i menu06.mp4 -t 28 -vf "subtitles=fps06.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate06.mp4
