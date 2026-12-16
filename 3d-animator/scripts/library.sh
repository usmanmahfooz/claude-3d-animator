#!/usr/bin/env bash
# library.sh <style> [out.mp4|out.png] [W H] [first frames]
#
# Build and render one style from library/ (styles 17-30).
#   <style>   folder name or number: 27, 27-wet-streets, library/27-wet-streets
#   out       .mp4 renders a clip (CRF 15), .png renders one frame (default: <style>.mp4)
#   W H       size, default 1920 1080 (16:9). Reframe for 9:16 afterwards, see references/library.md
#   first     first frame, default 0 (for .png: the recipe's poster frame)
#   frames    frame count, default 144 (6 s at the styles' native 24 fps)
#
# Examples:
#   scripts/library.sh 27                       # 6 s wet-streets clip, 1080p
#   scripts/library.sh 23 pixel.png             # poster frame of the pixel-art style
#   scripts/library.sh 28 fog.mp4 1280 720 48 72
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
arg=${1:?usage: library.sh <style> [out] [W H] [first frames]}
dir=$(ls -d "$here"/library/"$arg"* "$arg" 2>/dev/null | head -1)
[ -f "$dir/recipe.json" ] || { echo "no style '$arg' in $here/library"; exit 1; }
name=$(basename "$dir")
out=${2:-$name.mp4}; W=${3:-1920}; H=${4:-1080}
id=$(grep -o '"id": *"[0-9]*[a-z]"' "$dir/recipe.json" | head -1 | grep -o '[0-9]*[a-z]"' | tr -d '"')
take=${id: -1}
poster=$(grep -o '"poster": *[0-9]*' "$dir/recipe.json" | head -1 | grep -o '[0-9]*$')
src=$(ls "$dir"/main.cpp "$dir"/studio.cpp 2>/dev/null | head -1)

case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) bin="$dir/render.exe"; static=-static;; *) bin="$dir/render"; static=;; esac
CXX=${CXX:-$(command -v clang++ || command -v g++)}
if [ ! -x "$bin" ] || [ "$src" -nt "$bin" ]; then
  echo "building $name ..."
  "$CXX" -std=c++20 -O3 -ffast-math -w $static -include "$here/engine/binstdout.h" "$src" -o "$bin"
fi

if [[ $out == *.png || $out == *.jpg ]]; then
  first=${5:-$poster}
  "$bin" "$take" "$W" "$H" "$first" 1 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s "${W}x${H}" -i - -frames:v 1 "$out"
else
  first=${5:-0}; count=${6:-144}
  "$bin" "$take" "$W" "$H" "$first" "$count" | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s "${W}x${H}" \
    -framerate 24 -i - -c:v libx264 -crf 15 -preset slow -pix_fmt yuv420p -movflags +faststart "$out"
fi
echo "wrote $out ($name, take $take, ${W}x${H})"
