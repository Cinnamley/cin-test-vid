#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
track="${1:-123 (the longest dream).mp3}"
if [ ! -f "$track" ]; then echo "Please put the original MP3 here or pass its absolute path as the first argument." >&2; exit 1; fi
w=${2:-1920}
fps=${3:-60}
start=${4:-0}
stop=${5:-213.2158}
output=${6:-export.mp4}
jobs=${JOBS:-6}
case "$w" in 1920|1280|960|640) ;; *) echo "Use width 1920, 1280, 960 or 640"; exit 1;; esac
height=$((w*9/16))
python3 validate.py
if [ ! -s glyph ] || [ ! -s sky ]; then python3 asset.py; fi
g++ -DWW="$w" -fopenmp -O3 -ffast-math -march=native -std=c++17 film.cpp -o "film$w"
read -r first last sec length < <(python3 - "$start" "$stop" "$fps" <<'PY'
import sys
start,stop,fps=map(float,sys.argv[1:])
assert 0 <= start < stop <= 213.216 and fps in (24,25,30,50,60)
first,last=round(start*fps),round(stop*fps)
print(first,last,first/fps,(last-first)/fps)
PY
)
if [ -e "$output" ]; then echo "Choose a new output name. File already exists." >&2; exit 1; fi
./film"$w" "$fps" "$first" "$last" "$jobs" | ffmpeg -hide_banner -loglevel error -n -f rawvideo -pix_fmt rgb24 -s "${w}x${height}" -framerate "$fps" -i - -ss "$sec" -t "$length" -i "$track" -map 0:v -map 1:a -vf scale=out_color_matrix=bt709:flags=fast_bilinear,format=yuv420p -threads "$jobs" -c:v libx264 -preset veryfast -crf 18 -maxrate 16500k -bufsize 30000k -g $((fps*2)) -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 256k -movflags +faststart -metadata title="123 (The Longest Dream)" "$output"
