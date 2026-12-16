#!/usr/bin/env bash
# review.sh <video.mp4> [fps=3] [outdir=review]  - timestamped contact sheets (10 s each) + loudness + frame count
set -e
v=$1; fps=${2:-3}; d=${3:-review}; mkdir -p "$d"
ffmpeg -v error -y -i "$v" -vf "fps=$fps,scale=216:-2,drawtext=text='%{pts\:hms}':x=4:y=4:fontsize=16:fontcolor=yellow:box=1:boxcolor=black@.6,tile=10x$((fps))" "$d/sheet_%02d.jpg"
echo "sheets: $(ls "$d"/sheet_*.jpg | wc -l) in $d/"
ffprobe -v error -count_frames -select_streams v -show_entries stream=nb_read_frames,r_frame_rate,width,height -of default=nw=1 "$v"
ffmpeg -hide_banner -i "$v" -af ebur128 -f null - 2>&1 | grep -E "^\s+(I|LRA):" | tail -2
