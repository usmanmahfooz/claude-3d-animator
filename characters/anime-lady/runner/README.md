# LadyRunner source kit

Start here. This package contains the supplied editable C++17 rig, Python export helper, Windows scripts, reference art and optional voice/mix stems. It omits prebuilt executables, the Windows rasterizer, pre-rendered MOV files and showcase MP4. Read the original README.md for camera, motion and action details, but build the binaries first. No separate character/artwork license was included; existing project notices remain unchanged. Do not assume redistribution rights for third-party artwork beyond the owner's permission.

## Build from source

Linux / macOS with a compatible C++17 compiler (run in this folder):

```sh
cd Source
g++ -std=c++17 -O2 main.cpp -o animate
g++ -std=c++17 -O2 track.cpp -o track
g++ -std=c++17 -O2 model_sheet.cpp -o sheet
for t in check check_flow check_views; do g++ -std=c++17 -O2 "$t.cpp" -o "$t" && "./$t" || exit 1; done
python -m venv .venv
.venv/bin/python -m pip install resvg-py==0.6.0
.venv/bin/python render.py runfront Front.mov --fps 60
.venv/bin/python render.py runrear Rear.mov --fps 60
.venv/bin/python render.py runleft Left.mov --fps 60
.venv/bin/python render.py runright Right.mov --fps 60
.venv/bin/python render.py views All-angles.mp4
```

FFmpeg must be on PATH. Use fresh output paths. For a lower-memory test add `--width 360 --fps 12 --jobs 2` for a vertical view. For the landscape showcase use a width divisible by 32, for example 640. With Windows MinGW, from the LadyRunner folder run `./Build.ps1`, then install resvg-py 0.6.0 for your Python environment and use `./Render.ps1`. Windows commands were not independently run here.

## Verified

The supplied C++17 sources compiled on Linux. All three original test executables passed. Frame generation produced 120 SVGs for each of four fixed-angle, 2-second run cycles at 60 fps (480 total) and 720 SVGs for the 12-second showcase. The run-view test checks exactly matching loop endpoints at t=0 and t=2, finite SVG values and changing poses. These are fixed-angle procedural 2D drawings, not a rotatable 3D mesh. No TTS model is needed for the silent running views. The optional voiced-film assets and scripts do not imply the local Qwen model is bundled.

Use the full C++ source and preserve the original named paths and pose math. Do not recreate the character by description alone. The former 10-second source demo and earlier character recipe remain separate.

For the exact full kit, including the original reference images and optional user-supplied audio stems, download [LadyRunner source ZIP](https://usmanmahfooz.github.io/claude-3d-animator/characters/anime-lady/lady-runner-source.zip). The original package README is [ORIGINAL-README.md](ORIGINAL-README.md). The source tree here excludes those binary inputs; the silent running views work without them.
