# Four running views

See ../README.md for the four new clips, camera settings, builds and C++ examples. The previous action set is described below.

# Lady | Continuous movement

The optional journey render follows the character through one silent, uninterrupted 16-second profile shot at 60 fps. The optional flow render is the same performance on a transparent canvas. Her arms hang at rest so the first shoulder swing starts from a relaxed stance. The first foot reaches forward after a weight shift. She leans into the run, takes shorter braking steps and brings the other foot in. Her hair, sleeves and hem settle after she stops.

## Reusable actions

| C++ action | Render name | Duration | Start and end |
|---|---|---:|---|
| Action::StartWalk | startwalk | 3 s | Rest to walk |
| Action::CruiseWalk | cruisewalk | 2 s | Repeatable walk |
| Action::WalkToRun | walktorun | 2 s | Walk to run |
| Action::CruiseRun | cruiserun | 2 s | Repeatable run |
| Action::RunToWalk | runtowalk | 2 s | Run to walk |
| Action::WalkToStop | walktostop | 3 s | Walk to rest, including recovery |
| Action::Flow | flow | 16 s | Entire sequence |

Use these six matched components for continuous movement. The older walk, run and side commands have their own framing. Choose a direction for the shot. Omit a cruise to change speed immediately or repeat it to extend the shot. Join clips end to end without dissolves. For the demo use startwalk, cruisewalk, walktorun, cruiserun, runtowalk, cruisewalk, walktostop.

## Render a shot

Run in this folder after the setup below. The supplied Windows executables can be used directly. The new actions use fixed durations and are silent.

    python render.py journey Journey.mp4
    python render.py flow Full.mov --width 720 --motion-csv Full.csv
    python render.py walktorun Accelerate.mov --left
    python render.py sequence Custom.mov --width 720 --actions startwalk walktorun cruiserun cruiserun runtowalk walktostop --motion-csv Custom.csv

Use --left with any transparent movement action or a sequence. The landscape journey has a fixed rightward camera track. To generate only SVG frames with the Windows C++ executable, run

    ./animate.exe Frames sequence 60 - 0 startwalk cruisewalk walktostop

## Embed the rig in C++17

Sequence.hpp validates the movement order. Times are in seconds. The following example renders a frame of a 14-second take. Call at() with frameIndex / 60.0 to render the rest, stopping before length(). Optional second argument true mirrors the whole performance.

    #include "Sequence.hpp"
    #include <fstream>
    int main(){
        using namespace lady::motion;
        Sequence take;
        take.add(Action::StartWalk)
            .add(Action::WalkToRun)
            .add(Action::CruiseRun, 2)
            .add(Action::RunToWalk)
            .add(Action::WalkToStop);
        std::ofstream file("frame.svg");
        auto frame = take.at(5.25);
        frame.cutout(file);
    }

For a scene with a fixed camera, frame.scene(out) writes a group inside an existing SVG. The starting root is x=0 and the pavement is y=1004. The group includes horizontal travel. Set an outer camera transform as needed. frame.worldX and frame.speed give signed displacement and velocity in drawing units. frame.cutout(out) writes a full vertical SVG centered for compositing. Use one character per SVG because the illustration uses named gradients and clip paths.

## Composite the transparent clips

The earlier, separately delivered Flow-clips.zip provides the six pieces facing each direction. The MOVs are 720 x 1280 at 60 fps. Each matching CSV includes the cumulative horizontal displacement and speed. Multiply x_720px by the displayed clip width divided by 720. Add it to the starting layer position for a fixed camera, or subtract it from a moving ground layer when following her. The last row marks the end boundary for the next clip. Carry that offset into the next CSV. Left-facing values are already negative. flow.csv covers the separate full-length Flow.mov.

## Code map and checks

Tempo.hpp integrates speed and cadence and models braking and fabric inertia. Footsteps.hpp schedules alternating planted heel and toe positions in world space. Stride.hpp solves leg angles and Profiles.hpp draws the moving arms, hair and fabric. Film.hpp holds clip windows. Sequence.hpp assembles the actions. track.cpp renders the landscape. check_flow.cpp checks contact drift, floor clearance, bone length, mirrored travel and the joint positions of a sequence assembled from clips against the continuous version. These are kinematic tests. The character remains a 2D illustration.

## Original actions and film

This C++17 update uses the supplied Poses.jpeg for the side and back drawings and Lady.png for the front. Both references are included. The body and hair are drawn with vector paths at render time. The new poses are also used in the voiced film.

## Side and rear views

The animation is procedural 2D artwork. The character takes 120 steps per minute walking and 180 running. The walking step has overlapping foot contacts. The running step has a short flight between landings. The older track demo opens with six seconds of running, then cuts to four seconds of walking. The camera follows the character over moving paving joints. Render the demo with the track command below.

To add the views to your own scene, include Film.hpp. Switch Action::Side to Walk, Run, Back, BackWalk or BackRun. For the side poses, passing true as the last argument selects the left view.

    #include "Film.hpp"
    #include <fstream>
    int main(){
        std::ofstream frame("pose.svg");
        lady::Pose p;
        p.lids = 0;
        lady::motion::animate(frame, lady::motion::Action::Side, 0.0, p, true);
    }

### Where to edit motion

- Profiles.hpp contains sideHead, bodice, folded, backPose and the articulated walking and running poses. sidePose and backPose use the drawing coordinates in Poses.jpeg.
- Stride.hpp defines Beat and footfall. The stance phase locks the heel or forefoot to the ground. Cubic curves carry the ankle through recovery, and the knee is solved from fixed thigh and shin lengths. The side-view contact speeds below come from Beat::velocity().
- Silk.hpp simulates a 24-segment hair chain with gravity, drag and bending resistance. Profiles.hpp draws the layered hair, shifts the sleeves behind the arm motion, and smooths the robe around the moving knees. The front lock and earring move separately.
- Film.hpp selects camera and direction. model_sheet.cpp draws three views. track.cpp stages the horizontal demo. Rebuild all three renderers after editing shared headers.
- check.cpp samples both legs at 10,000 phases per gait. It checks support drift, floor clearance, segment lengths and two-second loop closure in the kinematic model. This checks the joint positions, not pixels on the artwork.

## Ready for your editor

Import the MOV clips as QuickTime Animation with straight alpha. Put them on a track above your footage. A viewer with a black background can hide the transparency. The clips are silent, 720 by 1280, 60 fps. They are supplied separately from this source kit. If your editor lacks QuickTime Animation support, use the PNG export below.

| Action | Duration | Use |
|---|---:|---|
| side | 4 s | Side view with arms folded. Use --left for the other side |
| back | 4 s | Rear standing pose |
| backwalk | 2 s | Walking from behind |
| backrun | 2 s | Running from behind |
| track | 10 s | Silent landscape MP4 with a running shot and a walking shot |
| sheet | 9 s | Silent MP4 comparing the poses and cycles |
| walk | 2 s | Two cycles, four steps |
| run | 2 s | Three cycles, six steps |
| idle | 4 s | Rest, breathing and blinking |
| wave | 4 s | Raise hand, swing wrist, lower arm |
| wait | 4 s | Lift the palm to stop someone |
| reach | 4 s | Extend an open hand |
| chase | 15 s | Transparent staging of the four beats with the voice |
| film | 15 s | Vertical scene with full soundtrack |

Walk and run stay in place for tracking shots. Loop them directly. For a locked camera, keyframe the character across your background or move the ground beneath her. For the original standalone walk and run commands at 720 pixels wide the planted-foot speed is 707.62 pixels/second for walk and 1525.96 for run. Multiply by the ratio of the displayed width to 720. The run is framed wider for the hair and stride. The film changes view at the shot boundaries. The back cycles are in place. The side and back views are separately authored 2D poses. There is no continuous 3D turn.

## Build or use the Windows executable

Run in this folder with PowerShell. The included 64-bit Windows executable generates SVGs without Python. To rebuild from C++17 with MinGW g++ or write a set of SVGs, use

    g++ -std=c++17 -O2 -Wall -static main.cpp -o animate.exe
    g++ -std=c++17 -O2 -static model_sheet.cpp -o sheet.exe
    g++ -std=c++17 -O2 -static track.cpp -o track.exe
    g++ -std=c++17 -O2 -static check.cpp -o check.exe
    ./check.exe
    g++ -std=c++17 -O2 -static check_flow.cpp -o check_flow.exe
    ./check_flow.exe
    ./animate.exe NewFrames walk 60

The CLI takes an output directory, action, fps, optional raw mono signed 16-bit little-endian PCM at 16000 Hz (or a dash), and a final 1 to mirror. Use a fresh directory because it writes numbered SVG files. The C++ program draws animation and calculates mouth movement. The Python helper handles rasterization, audio conversion and FFmpeg export.

## Video commands

Use FFmpeg on PATH and Python with resvg-py installed. An isolated setup is

    python -m venv .venv
    ./.venv/Scripts/python.exe -m pip install resvg-py==0.6.0

Then choose a new output name for each render.

    ./.venv/Scripts/python.exe render.py track Stride.mp4
    ./.venv/Scripts/python.exe render.py sheet MySheet.mp4
    ./.venv/Scripts/python.exe render.py side Side.mov --width 720
    ./.venv/Scripts/python.exe render.py side Left.mov --left --width 720
    ./.venv/Scripts/python.exe render.py backwalk RearWalk.mov
    ./.venv/Scripts/python.exe render.py backrun RearRun.mov
    ./.venv/Scripts/python.exe render.py film MyFilm.mp4
    ./.venv/Scripts/python.exe render.py walk WalkLeft.mov --left --width 720
    ./.venv/Scripts/python.exe render.py run Sprint.mov --fps 60
    ./.venv/Scripts/python.exe render.py reach ReachFrames --png
    ./.venv/Scripts/python.exe render.py wave Hello.mov --voice greeting.wav
    ./.venv/Scripts/python.exe render.py chase Story.mov

The sheet, track and journey modes use a width of 1920 and accept multiples of 32. Vertical video defaults to 1080 at 60 fps. Use a positive multiple of 18 such as 360, 720 or 1080. Set --jobs 2 for lower memory use. The film always uses the supplied score unless given --voice. The film and chase modes are timed for 15 seconds. For the original gestures and periodic gaits --voice sets the clip length. Sustained walk and run repeat, and a single hand gesture returns to rest. Speech drives jaw amplitude, with procedural rounding. It is not a phoneme recognizer. Feed a clean recording, then mix any other audio separately.

## Generate a new line with Vivian

The supplied Vivian.wav was synthesized locally using Alibaba Qwen3-TTS 12Hz 1.7B CustomVoice with the built-in female Vivian preset. The model is not bundled. On the original computer, use its existing Qwen environment. Run the voice command first, then the video command.

    D:/new/work/qwentts/.venv/Scripts/python.exe -B vivian.py "Come with me!" greeting.wav --stream-weights
    ./.venv/Scripts/python.exe render.py wave Greeting.mov --voice greeting.wav

The optional --stream-weights switch reads one tensor at a time for the installed Transformers version. Use it only for trusted local model files. On another machine pass --model with your model directory. The script assumes CUDA and bfloat16.

## C++ API

Include Film.hpp with the adjacent headers. This example writes the frame at 0.25 seconds.

    #include "Film.hpp"
    #include <fstream>
    int main() {
        std::ofstream out("step.svg");
        lady::Pose p;
        p.smile = .6;
        p.jaw = .35;
        lady::motion::animate(out, lady::motion::Action::Walk, .25, p, false);
    }

Use seconds = frameIndex / 60.0. The last argument mirrors the drawing. Pose exposes lids, smile, worry, surprise, jaw and round on 0 to 1. Gaze and lookY use -1 to 1 in front view. The profile looks in the direction of travel. Film.hpp stages the actions and assembles the shot. Actions.hpp provides front arm and hand controls. Profiles.hpp handles the new poses. Change gesture() in Film.hpp for a new gesture. Use motion::arm with shoulder, elbow, wrist, palm rotation in degrees, finger curl and fabric offset for direct control.

## Story and sound

The four English lines are in lines.json. The starts array in timing.json gives the actual voice placements. Its word entries are estimates from local Whisper, which can include leading pauses. The shot changes are at 3.5, 7.5 and 12.5 seconds. Vivian.wav is the isolated voice. Mix.wav adds the original coded score from the local 3D Animator workflow and synthesized step impacts. The walking contacts are half a second apart and running contacts are one third of a second apart. The music ducks under the voice.

## Claude Code

Open the Source directory as your project. CLAUDE.md and .claude/skills/animate-lady/SKILL.md document the local workflow. An example request is

    /animate-lady wave and say "I'll meet you at the bridge" in Vivian's voice. Export a transparent MOV.
