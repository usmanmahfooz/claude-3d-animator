# Lady Runner

Open All-angles.mp4 to see the four synchronized views together, then the front, right, rear and left shots individually. Lineup.png is the still preview. All new running files are silent.

## Ready for editing

The four QuickTime Animation clips in Clips have straight alpha, 1080 x 1920 pixels, 60 fps and 120 frames each. Import them above a background and repeat end to end. The camera follows the runner. To move her across a stationary background in profile, animate the layer at 2482.44 pixels per second at native width, negative for left, positive for right. Multiply by the displayed width divided by 1080. For approaching and departing shots, see the depth and camera transforms in Source/ViewShots.hpp.

| Camera | File | CLI name | C++ action |
|---|---|---|---|
| Looking at her face | Clips/front.mov | runfront | Action::RunFront |
| Behind her | Clips/rear.mov | runrear | Action::RunRear |
| Toward screen left | Clips/left.mov | runleft | Action::RunLeft |
| Toward screen right | Clips/right.mov | runright | Action::RunRight |

Each view is a 2D drawing from a fixed angle. Cut between angles at the same frame number for matched footfalls. The left profile uses a half-stride offset to show the opposite leg nearest the camera. No continuous 3D rotation is included. The older side-view transition actions and their original cameras are documented separately in Source/README.md.

## Windows

The supplied 64-bit Windows executables generate SVGs directly. Open PowerShell in the extracted LadyRunner directory and use a new output folder.

    ./Source/animate.exe Frames runfront 60
    ./Source/track.exe PreviewFrames 60 views

To export MOV and MP4, use Python and FFmpeg on PATH. Windows/ carries the resvg_py 0.6.0 rasterizer for the local 64-bit Python 3.11 installation with its license. On other Python installations use python -m pip install resvg-py==0.6.0. Qwen is optional and unused for the running clips.

    python -B Source/render.py runrear Rear.mov --fps 60
    python -B Source/render.py runright RightFrames --png
    python -B Source/render.py views Preview.mp4
    ./Render.ps1

Render.ps1 creates all four MOVs and the MP4 in a new timestamped folder. For a fast test use ./Render.ps1 -Fps 12 -Width 360 -Jobs 3. The wrapper refuses to overwrite video files. The older action set is also available through Source/render.py.

## Reuse in C++17

Include Source/Film.hpp and keep its adjacent headers together. This example creates an SVG for the 16th frame of a run. Use frame indices 0 through 119 for one loop. The function also accepts continuous elapsed time in seconds.

    #include "Source/Film.hpp"
    #include <fstream>
    int main() {
        using namespace lady::motion;
        std::ofstream out("front.svg");
        lady::Pose pose;
        pose.smile = 0.12;
        animate(out, Action::RunFront, 15.0 / 60.0, pose);
    }

For your own SVG camera, runView(out, RunView::Rear, t, pose) draws the group at root x=0 with a ground line at y=1004. Use RunView::Front, Rear, Left or Right. Instances.hpp prefixes gradient and clip identifiers when multiple characters share an SVG. ViewShots.hpp gives working examples. RunViews.hpp contains the front and rear arm, shoe and dress paths. Profiles.hpp contains the side rig. Stride.hpp and Silk.hpp control gait and hair. The PNG and JPEG are the original visual references. The renderer uses vector paths.

## Build and check

Run ./Build.ps1 with MinGW g++ on PATH to rebuild the three Windows executables and run the gait, transition and four-view tests. The prebuilt executables are ready for use. CMake users can run the following from LadyRunner with a C++17 toolchain.

    cmake -S Source -B build
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure
    cmake --install build --config Release --prefix Source

Installation replaces the corresponding bundled executables with your build. The MOVs and preview are rendered from the same source. The source alone can be used without loading those media files.
