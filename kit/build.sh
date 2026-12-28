#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
case "${1:-full}" in full|preview) ;; *) echo "Usage: bash build.sh [preview|full]"; exit 2;; esac
mkdir -p build
cd build
export OPENBLAS_NUM_THREADS=1
for k in G M T S B; do
  ffmpeg -v error -y -i "../audio/$k.flac" -ar 48000 -ac 2 -c:a pcm_s16le "$k.wav"
done
cp ../lines.json .
g++ -std=c++17 -O3 -march=native -ffast-math ../film.cpp -o film
python3 ../mix.py
python3 ../score.py
if [[ ${1:-full} == preview ]]; then
  head -100 f00 | ./film | ffmpeg -v error -y -f rawvideo -s 960x540 -r 20 -pix_fmt rgb24 -i - -i mix.wav -t 5 -c:v libx264 -pix_fmt yuv420p -c:a aac preview.mp4
  echo "Ready in build/preview.mp4"
  exit
fi
seq -w 0 15 | xargs -P"${JOBS:-3}" -I@ bash -c 'set -eo pipefail; ./film <f@ |ffmpeg -loglevel error -threads 1 -f rawvideo -s 960x540 -r 20 -pix_fmt rgb24 -i - -c:v libx264 -crf 15 -preset veryfast -pix_fmt yuv420p -threads 1 -y v@.mp4; echo "Rendered segment @"'
for i in $(seq -w 0 15); do echo "file v$i.mp4"; done > list
ffmpeg -v error -f concat -safe 0 -i list -i mix.wav -i lines.srt -map 0:v -map 1:a -map 2:s -c:v copy -c:a aac -b:a 192k -c:s mov_text -metadata:s:s:0 language=eng -metadata title='The Silent Relay | Team Spica' -movflags +faststart -y The-Silent-Relay.mp4
ffprobe -v error -show_entries stream=codec_name,duration,nb_frames,width,height The-Silent-Relay.mp4
