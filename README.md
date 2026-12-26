<div align="center">

<img src="docs/banner-3d.gif" alt="Animated 3D Claude 3D Animator banner with cinematic camera, wireframe animation model and genuine Claude Spark" width="100%">

# Claude 3D Animator: AI 3D Animation in C++

### The Claude skill that turns Claude into a 3D animator. Text to 3D video in plain C++. No Blender.

[![Claude Skill](https://img.shields.io/badge/Claude-Skill-D97757?style=for-the-badge&logo=anthropic&logoColor=white)](3d-animator/SKILL.md)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](3d-animator/engine/stage.hpp)
[![60 fps](https://img.shields.io/badge/render-60%20fps-2EA44F?style=for-the-badge)](3d-animator/references/workflow.md)
[![MIT](https://img.shields.io/badge/license-MIT-F5C542?style=for-the-badge)](LICENSE)
[![YouTube](https://img.shields.io/badge/YouTube-@UsmanWith--Ai-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://www.youtube.com/@UsmanWith-Ai)

**[Install](#install-in-30-seconds)** · **[Styles](#630-style-catalog)** · **[30 built-in styles](#30-animation-styles)** · **[How it works](#how-it-works)** · **[Examples](#example-films)** · **[FAQ](#faq)**

</div>

---

<table>
<tr>
<td width="38%" align="center">
<img src="docs/demo.gif" alt="3D animation made by Claude in C++: camera, light, motion and sound shots from the No Blender Short" width="100%">
<br><sub>Every frame of this Short is C++ that Claude wrote.</sub>
</td>
<td>

## Ask Claude for a 3D film. Get a 3D film.

Ask plain Claude for 3D and you get a flat, grey render. With this skill, Claude works like a
**whole animation studio**: it writes the script, models the set, lights it, moves the camera,
renders every frame, adds motion graphics, **composes the music in code** and checks every frame
before it hands you the MP4.

- **Real 3D**: shadows, sunlight through blinds, depth of field, bloom, steam
- **30 built-in styles**: cel shading, claymation, watercolour, pixel art, low-poly, neon streets, LiDAR and more
- **630-style extended catalog**: browse every PeterGPT recipe offline, install the pinned editable C++ source, and adapt individual studies to your story
- **Directed**: shots cut on the words of your voiceover
- **Made for Shorts, Reels and TikTok** (9:16) and YouTube (16:9), 60 fps
- **Original music** synthesised in code, ducked under the narrator, -16 LUFS
- **Self-review**: frame-by-frame contact sheets, loudness and frame-count checks
- **No Blender, no Unity, no GPU**: one C++ file and `ffmpeg`

</td>
</tr>
</table>

## Install in 30 seconds

**[Download the ready-to-install 3D Animator skill ZIP (v0.2.0)](https://github.com/usmanmahfooz/claude-3d-animator/raw/refs/heads/main/docs/claude-3d-animator-v0.2.0.zip)**

The archive contains the `3d-animator/` skill directory, including its C++ engine, styles, workflow references, example scenes, scripts, all 630 extended style recipes and license notices. The extended C++ source is installed separately with one command. Extract it for a local skills directory, or use the upload flow supported by your Claude client. The archive was integrity-checked and the sunlit-room C++ example was compiled and rendered with FFmpeg on Linux.


**Claude Code** (Windows, macOS, Linux):

```bash
git clone https://github.com/usmanmahfooz/claude-3d-animator
cp -r claude-3d-animator/3d-animator ~/.claude/skills/
```

**Claude.ai or the Claude desktop app:** zip the `3d-animator` folder and upload it under
*Settings → Capabilities → Skills*.

Then just ask:

```text
Use the 3d-animator skill. Make a 20-second 9:16 Short for my coffee brand:
a dark kitchen, morning light through blinds, steam from the cup, and the
logo as 3D letters on the counter at the end. Suggest three styles first.
```

<details>
<summary><b>Requirements</b></summary>

| Tool | Why | Get it |
|---|---|---|
| C++20 compiler | builds the scenes | `g++` 11+ / `clang++` · Windows: `winget install BrechtSanders.WinLibs.POSIX.UCRT` |
| ffmpeg | encodes and composites | `winget install ffmpeg` · `brew install ffmpeg` · `apt install ffmpeg` |
| Python 3 + `numpy soundfile Pillow` | music and text assets | `pip install numpy soundfile Pillow` |
| Node 18+ *(optional)* | HTML motion-graphics overlays | [HyperFrames](https://www.npmjs.com/package/hyperframes) |

</details>

## 630-style catalog

The complete **PeterGPT C++ 3D Styles** catalog is now integrated as an optional extension. All 630 original recipes are included in the skill for offline browsing; the corresponding editable C++ source and reference stills are installed at a pinned revision on demand. It includes 16 alternate-subject builds where available. The 30 built-in styles remain available and some overlap with this catalog.

[Browse all 630 styles](3d-animator/styles-catalog/CATALOG.md) · [Watch the upstream animation gallery](https://cpp-3d-styles.petergostev.chatgpt.site/) · [Installation and rendering guide](3d-animator/references/style-catalog.md)

```bash
cd 3d-animator
python3 scripts/style_catalog.py list
python3 scripts/style_catalog.py find neon rain reflections
python3 scripts/style_catalog.py show 503
python3 scripts/style_catalog.py install
python3 scripts/style_catalog.py extract 503 ./study-503
cd study-503
bash run.sh --preview 76
bash run.sh
```

The source installation is optional and excludes movies and audio. Search, recipes, and the catalog work without internet. Each extracted project includes the original MIT license. The extended source is not claimed as original work by this project.

## 30 animation styles

Every style is working C++ you can render and adapt. Mix them in one film.

### Core styles (1-16)

Commented examples in [`examples/`](3d-animator/examples), with the functions behind each in the
[style guide](3d-animator/references/styles.md).

<table>
<tr><td align="center" width="25%"><img src="docs/styles/blinds.jpg" alt="Golden blinds 3D animation style made in C++"><br><b>1. Golden blinds</b><br><sub>warm sun cut into soft stripes</sub></td><td align="center" width="25%"><img src="docs/styles/flat.jpg" alt="Flat before-render 3D animation style made in C++"><br><b>2. Flat "before"</b><br><sub>the plain no-skill look</sub></td><td align="center" width="25%"><img src="docs/styles/wire.jpg" alt="Technical linework 3D animation style made in C++"><br><b>3. Technical linework</b><br><sub>edges from normals and depth</sub></td><td align="center" width="25%"><img src="docs/styles/light.jpg" alt="Words in light 3D animation style made in C++"><br><b>4. Words in light</b><br><sub>text projected through the blinds</sub></td></tr>
<tr><td align="center" width="25%"><img src="docs/styles/text3d.jpg" alt="Extruded 3D lettering 3D animation style made in C++"><br><b>5. Extruded 3D lettering</b><br><sub>letters lit like props</sub></td><td align="center" width="25%"><img src="docs/styles/crt.jpg" alt="Retro CRT terminal 3D animation style made in C++"><br><b>6. Retro CRT terminal</b><br><sub>bulged glass, typed code</sub></td><td align="center" width="25%"><img src="docs/styles/codewall.jpg" alt="Code wall and whip 3D animation style made in C++"><br><b>7. Code wall and whip</b><br><sub>the film's own source, scrolling</sub></td><td align="center" width="25%"><img src="docs/styles/lens.jpg" alt="Cine lens hero 3D animation style made in C++"><br><b>8. Cine lens hero</b><br><sub>rim light and a warm glint</sub></td></tr>
<tr><td align="center" width="25%"><img src="docs/styles/motion.jpg" alt="Motion path arc 3D animation style made in C++"><br><b>9. Motion path arc</b><br><sub>the camera path drawn in light</sub></td><td align="center" width="25%"><img src="docs/styles/waveform.jpg" alt="Waveform skyline 3D animation style made in C++"><br><b>10. Waveform skyline</b><br><sub>audio bars on the desk</sub></td><td align="center" width="25%"><img src="docs/styles/steam.jpg" alt="Steam and haze 3D animation style made in C++"><br><b>11. Steam and haze</b><br><sub>soft steam against depth</sub></td><td align="center" width="25%"><img src="docs/styles/room.jpg" alt="Sunlit room 3D animation style made in C++"><br><b>12. Sunlit room</b><br><sub>leaf shadows, shallow focus</sub></td></tr>
<tr><td align="center" width="25%"><img src="docs/styles/screen.jpg" alt="Screen in screen 3D animation style made in C++"><br><b>13. Screen in screen</b><br><sub>a film mapped onto a laptop</sub></td><td align="center" width="25%"><img src="docs/styles/map_rivers.jpg" alt="Dimensional paper map 3D animation style made in C++"><br><b>14. Dimensional paper map</b><br><sub>real borders, extruded paper</sub></td><td align="center" width="25%"><img src="docs/styles/map_arcs.jpg" alt="Labels that follow the camera 3D animation style made in C++"><br><b>15. Labels that follow the camera</b><br><sub>pinned to places in 3D</sub></td><td align="center" width="25%"><img src="docs/styles/finish.jpg" alt="Film finish 3D animation style made in C++"><br><b>16. Film finish</b><br><sub>tone curve, bloom, grain</sub></td></tr>
</table>

### Library styles (17-30)

Complete scenes in [`library/`](3d-animator/library), one command each: `scripts/library.sh 27`.
What to keep when adapting each look is in the [library guide](3d-animator/references/library.md).

<table>
<tr><td align="center" width="25%"><img src="docs/styles/cel-shading.jpg" alt="Cel shading animation style made in C++"><br><b>17. Cel shading</b><br><sub>anime-style bands and ink lines</sub></td><td align="center" width="25%"><img src="docs/styles/claymation.jpg" alt="Claymation animation style made in C++"><br><b>18. Claymation</b><br><sub>lumpy clay with finger marks</sub></td><td align="center" width="25%"><img src="docs/styles/watercolour.jpg" alt="Watercolour storybook animation style made in C++"><br><b>19. Watercolour storybook</b><br><sub>washes pooling on paper</sub></td><td align="center" width="25%"><img src="docs/styles/paper-popup.jpg" alt="Pop-up paper animation style made in C++"><br><b>20. Pop-up paper</b><br><sub>cut paper springing open</sub></td></tr>
<tr><td align="center" width="25%"><img src="docs/styles/linocut.jpg" alt="Reduction linocut animation style made in C++"><br><b>21. Reduction linocut</b><br><sub>a carved block printed in passes</sub></td><td align="center" width="25%"><img src="docs/styles/risograph.jpg" alt="Risograph animation style made in C++"><br><b>22. Risograph</b><br><sub>two grainy spot inks</sub></td><td align="center" width="25%"><img src="docs/styles/pixel-art.jpg" alt="Isometric pixel art animation style made in C++"><br><b>23. Isometric pixel art</b><br><sub>a tiny world on a 2:1 grid</sub></td><td align="center" width="25%"><img src="docs/styles/low-poly.jpg" alt="Low-poly landscape animation style made in C++"><br><b>24. Low-poly landscape</b><br><sub>flat triangles at sunrise</sub></td></tr>
<tr><td align="center" width="25%"><img src="docs/styles/mesh-gradient.jpg" alt="Mesh gradient animation style made in C++"><br><b>25. Mesh gradient</b><br><sub>a twisting ribbon of colour</sub></td><td align="center" width="25%"><img src="docs/styles/tilt-shift.jpg" alt="Tilt-shift miniature animation style made in C++"><br><b>26. Tilt-shift miniature</b><br><sub>a real street as a toy model</sub></td><td align="center" width="25%"><img src="docs/styles/wet-streets.jpg" alt="Wet streets at night animation style made in C++"><br><b>27. Wet streets at night</b><br><sub>neon on rain-black asphalt</sub></td><td align="center" width="25%"><img src="docs/styles/searchlight-fog.jpg" alt="Searchlight in fog animation style made in C++"><br><b>28. Searchlight in fog</b><br><sub>a beam you can see in the air</sub></td></tr>
<tr><td align="center" width="25%"><img src="docs/styles/caustics.jpg" alt="Ripple caustics animation style made in C++"><br><b>29. Ripple caustics</b><br><sub>light dancing on a pool floor</sub></td><td align="center" width="25%"><img src="docs/styles/lidar.jpg" alt="LiDAR point cloud animation style made in C++"><br><b>30. LiDAR point cloud</b><br><sub>a scene drawn by a laser scan</sub></td></tr>
</table>

## How it works

```mermaid
flowchart LR
    A[Script + voice] --> B[Pick a style]
    B --> C[Build scene in C++]
    C --> D[Prove key stills]
    D --> E[Render 60 fps<br>on every core]
    E --> F[Captions + motion graphics]
    F --> G[Music in code<br>voice on top]
    G --> H[Review every frame]
    H --> I[MP4 + editable C++]
```

| Step | What Claude does | Script |
|---|---|---|
| Script and timing | writes lines, gets word timestamps, places every cut on a word | [workflow](3d-animator/references/workflow.md) |
| Scene | adapts the closest example: set, light, camera, timing | [engine notes](3d-animator/references/engine.md) |
| Library look | renders one of styles 17-30, then swaps in your subject | `scripts/library.sh` |
| Preview | renders stills at the key moments before any long render | `scripts/still.sh` |
| Render | splits frames across CPU cores, 60 fps, near-lossless chunks | `scripts/render.sh` |
| Text | 3D text in the world, captions and labels as a transparent overlay | [overlays](3d-animator/references/overlays.md) |
| Sound | original score from code, ducked about 10 dB under the voice | `scripts/score.py` |
| Delivery | composite, loudness to -16 LUFS, CRF 15 master + CRF 18 web | `scripts/compose.sh` |
| Review | timestamped contact sheets, frame count, loudness | `scripts/review.sh` |

## Example films

| Example | What it is | Render it |
|---|---|---|
| [`desk-film`](3d-animator/examples/desk-film) | the 21-second "No Blender. Just Claude" Short, 15 shots | `python gen_assets.py && bash ../../scripts/build.sh film.cpp` |
| [`sunlit-room`](3d-animator/examples/sunlit-room) | the bright desk the film plays on, with screen corners for compositing | `bash ../../scripts/build.sh room.cpp` |
| [`paper-map`](3d-animator/examples/paper-map) | a 3D paper-cut map of South Asia from Natural Earth borders | `bash ../../scripts/build.sh map.cpp` |

```bash
cd 3d-animator/examples/desk-film
python gen_assets.py
bash ../../scripts/build.sh film.cpp
bash ../../scripts/still.sh ./film 1152 720 60 sheet.jpg 0.8 11.0 17.5     # check stills
bash ../../scripts/render.sh ./film 1152 720 1290 60 12 film.mp4           # full film
```

## FAQ

<details>
<summary><b>Can Claude really make 3D animation without Blender?</b></summary>

Yes. Claude writes a C++ program that builds the 3D scene, lights it with a shadow map, moves the camera and
writes every frame as pixels. `ffmpeg` turns the frames into an MP4. Nothing is drawn by hand and no 3D app is used.
</details>

<details>
<summary><b>Do I need a GPU or a powerful PC?</b></summary>

No. The renderer runs on the CPU and uses every core. The 21-second 1152×720 example film renders in about 10 minutes
on a multi-core desktop CPU (14 parallel chunks); simpler shots are faster.
</details>

<details>
<summary><b>Does it work with Claude Code, Claude.ai and the Claude desktop app?</b></summary>

Yes. Claude Code reads it from `~/.claude/skills/`. In Claude.ai and the desktop app, upload the zipped
`3d-animator` folder as a skill. Running the renders needs a computer with a C++ compiler and ffmpeg, which
Claude Code and the desktop app's Code tab have.
</details>

<details>
<summary><b>Can I make YouTube Shorts, Instagram Reels and TikToks with it?</b></summary>

Yes. 9:16 at 1080×1920 and 60 fps is the default for Shorts, Reels and TikTok. Ask for 16:9 for YouTube.
</details>

<details>
<summary><b>Can it make cartoon, anime, claymation or pixel-art animation?</b></summary>

Yes. Besides the photoreal desk and room looks, the library has cel shading (anime and cartoon style), claymation,
watercolour, pop-up paper, linocut, risograph, isometric pixel art, low-poly, mesh gradient, tilt-shift miniature,
wet neon streets, searchlight fog, pool caustics and LiDAR point clouds. Ask for a look by name or describe it.
</details>

<details>
<summary><b>Where does the music come from?</b></summary>

Claude writes it in code: electric piano, pads, bass and soft hats synthesised in Python with numpy, on a beat
grid that lands on your key words. No samples, no copyrighted tracks.
</details>

<details>
<summary><b>Can I use the videos commercially?</b></summary>

Yes. The code is MIT licensed and the films you render are yours. Keep the licence notices when you share the code.
</details>

## Credits

- Made by **UsmanWithAi**: watch the films on [YouTube @UsmanWith-Ai](https://www.youtube.com/@UsmanWith-Ai)
- Rendering engine and library styles 17-30 from [cpp-3d-styles](https://github.com/petergpt/cpp-3d-styles) by
  petergpt (MIT, notice kept in [`3d-animator/engine/`](3d-animator/engine)); all 630 catalog recipes and optional extended C++ source likewise come from PeterGPT and contributors ([catalog license](3d-animator/styles-catalog/LICENSE)).
- Map data: [Natural Earth](https://www.naturalearthdata.com/) (public domain)
- Brand logos in the overlay example belong to their owners and are shown only as an example

<div align="center">

**If this skill helped you, star the repository so more creators can find it.**

<sub>Keywords: Claude skill · Claude Code skill · Anthropic · AI 3D animation · text to 3D video · C++ 3D renderer ·
software rasterizer · procedural animation · motion graphics · Blender alternative · AI video generator ·
YouTube Shorts · Instagram Reels · TikTok · explainer video · 3D map animation</sub>

</div>
