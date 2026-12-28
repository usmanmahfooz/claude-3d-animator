# Anime Lady | exact character reproduction

This is the maintainer-supplied Lady Motion C++17 character. It draws independent SVG layers, not a 3D mesh or an image-generation prompt. It needs no original Lady.png to render: all vector paths and animation math are embedded. The original README and source files are retained byte-for-byte. The supplied Windows executable is deliberately excluded; rebuild from source.

## Use in ChatGPT or Claude

Copy the [complete recipe](recipe.txt) (includes full single-file C++17), or upload the [source-only ZIP](../../docs/characters/anime-lady/anime-lady-source.zip). Ask the assistant to compile the source unchanged and render at 1080 × 1920, 30 fps. If a compiler/rasterizer is unavailable, ask for the source rather than an AI redrawing.

## Build

```bash
g++ -std=c++17 -O2 main.cpp -o lady
./lady scene-frames scene 30
./lady alpha-frames alpha 30
python -m venv .venv
.venv/bin/pip install resvg-py==0.6.0
.venv/bin/python export.py scene Terrace.mp4
.venv/bin/python export.py alpha Cutouts --png
.venv/bin/python export.py portrait CloseUp.mov
```

On Windows use MinGW and `lady.exe`, then `.venv/Scripts/python.exe`. FFmpeg must be on PATH for video. Use new output paths. The source also supports custom voice and pose controls; see [original README](README.md).

## What defines her identity

| Source | Function |
|---|---|
| Layers.hpp | Original hair, eyes, skin and fabric gradients; skirt, shoes, folded arms, flower and jewelry contours. |
| Face.hpp | Ten-second looping pose cues; blink, gaze, mouth, smile, concern, surprise, tilt, nod, curved hair strand and earring motion. |
| Lady.hpp | Fixed composition, layer order, body breathing/sway, camera and transparent SVG viewport. |
| Scene.hpp | Moonlit terrace, mountains, petals, lanterns and camera push; independently optional. |
| main.cpp | SVG sequence, mode and FPS selection, optional amplitude-driven PCM lip movement. |
| export.py | Pinned resvg rasterization and FFmpeg export. |
| lady.cpp | Self-contained combination of the original C++ source; all runtime output preserved. |

The original modular renderer and the single-file renderer were compiled with GCC 14.2.0 on Linux. All **1,200** SVG frames in the four default modes had byte-identical output between builds (300 each), plus 30 frames from the same synthetic one-second voice input. Rasterized transparent PNGs have 1080 × 1920 pixels and an alpha channel. Differences in rasterizer versions, video encoding or floating-point implementations may change pixels; a text-only description cannot guarantee identity.

SHA-256 for `lady.cpp`: `0de66682a6ff61709f0ad269b78a0759c419c46e90a2d99880fefc58c2633684`.

The source is supplied for exact reproduction. The supplied archive contained no independent character/artwork license; the repository's existing license notices are unchanged. Do not assume third-party reference-art rights beyond what its owner grants.
