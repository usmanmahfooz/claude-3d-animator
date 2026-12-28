# Lady Motion | C++17

The black-haired woman from Lady.png is drawn in independent vector layers. Her hands remain folded and her feet stay planted. The 10-second performance includes speech gestures, a double blink, eye movements, a surprised look, concern, a smile, a nod, breathing, moving locks and swinging earrings. The sample is silent.

## Reuse in a video

Place Lady-transparent.mov on a track above your background. It uses straight alpha, QuickTime Animation at 1080 by 1920 and 30 fps. A player with a black canvas may show black around the figure. In an editor without QuickTime Animation support, use the transparent PNG sequence option below. The scene MP4 includes its background.

## Render from C++

Open PowerShell in this extracted directory. The supplied 64-bit Windows lady.exe was built from main.cpp. The C++ renderer needs no PNG, SVG, Python, or external artwork as input. To rebuild with MinGW g++ and make a ten-second folder of SVG frames, run

    g++ -std=c++17 -O2 -static main.cpp -o lady.exe
    ./lady.exe MyFrames alpha 30

Output filenames begin at 000000.svg. Use a fresh directory because the direct C++ command replaces matching frame names. The second argument accepts alpha, portrait, idle or scene. The third sets the frame rate from 1 to 120. A fourth optional argument supplies signed 16-bit little-endian raw mono PCM at 16 kHz. See the easier audio command below.

## Make MOV, MP4 or PNG files

The optional export.py helper uses resvg-py to rasterize the C++ frames and FFmpeg to encode video. Install the renderer in a virtual environment once. FFmpeg must be on PATH for video or voice input.

    python -m venv .venv
    ./.venv/Scripts/python.exe -m pip install resvg-py==0.6.0

Run any of these from this directory. Choose a fresh output name each time.

    ./.venv/Scripts/python.exe export.py alpha FullBody.mov
    ./.venv/Scripts/python.exe export.py portrait CloseUp.mov
    ./.venv/Scripts/python.exe export.py idle Quiet.mov
    ./.venv/Scripts/python.exe export.py scene Terrace.mp4
    ./.venv/Scripts/python.exe export.py alpha Cutouts --png
    ./.venv/Scripts/python.exe export.py portrait Dialogue.mov --voice "narration.wav"

For a voice recording, the duration follows the audio to the nearest enclosing frame. The export includes the audio track. C++ estimates mouth opening from loudness, so background music or noise also moves the mouth. Use a clean voice track. Rounding is procedural, with no phoneme recognition. The other gestures repeat every ten seconds. PNG export saves images only.

Use --width 720 for faster tests, --width 2160 for 4K vertical, --fps 60 for higher temporal resolution, or --jobs 2 for less CPU usage. Width must be divisible by 18.

## Embed the character in your C++ project

Copy Lady.hpp, Face.hpp and Layers.hpp together. This example creates one transparent SVG frame.

    #include "Lady.hpp"
    #include <fstream>
    int main() {
        double seconds = 2.1;
        auto p = lady::demo(seconds);
        p.jaw = .48;
        p.round = .32;
        p.smile = .5;
        p.wind = .7;
        std::ofstream out("MyShot.svg");
        lady::render(out, seconds, p);
    }

For a custom animation, use seconds = frameIndex / 30.0 and write one file per frame. Start with lady::Pose p{} to control the face manually. Pass lady::Camera{500,294,655} as the fourth render argument for a close-up. Camera values specify center x, center y and height in the 1000 by 2400 drawing. The renderer outputs a 9 by 16 view. For a different aspect ratio, use lady::draw(out,seconds,p) inside your own SVG viewport. Use one character per SVG because the drawing uses fixed gradient and clipping IDs.

| Pose field | Suggested range | Meaning |
|---|---|---|
| lids | 0 to 1 | Open to closed |
| jaw, round | 0 to 1 | Opening and lip rounding |
| smile, worry, surprise | 0 to 1 | Expression weights |
| gaze, lookY | -1 to 1 | Positive right and down |
| tilt | -5 to 5 | Roll in degrees |
| nod | -6 to 10 | Head elevation offset, positive down |
| wind, breath | 0 to 1 | Wind and breathing strength |

Face.hpp contains the timing in demo(), the facial paths and the delayed hair curves. Lady.hpp composes the body and head. Layers.hpp holds the original artwork layers with small adjustments for animation. Scene.hpp draws the optional moonlit setting and camera movement. main.cpp handles frame export and sound analysis.
