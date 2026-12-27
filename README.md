<div align="center">

<img src="docs/banner-3d.gif" alt="Animated cinematic 3D Claude Animator banner with a camera rig, wireframe animation model and Claude Spark" width="100%">

# Claude 3D Animator

**An AI-powered, code-first 3D animation studio.**

Created by [Usman Mahfooz (UsmanWithAi)](https://usmanmahfooz.github.io/#about), AI video creator and Claude skill developer from Pakistan.

Create cinematic 3D films, product visualizations, motion graphics and short-form videos with Claude and plain C++20. No Blender or dedicated GPU required.

[![Download skill](https://img.shields.io/badge/Download-v0.2.0-D97757?style=for-the-badge)](https://github.com/usmanmahfooz/claude-3d-animator/raw/refs/heads/main/docs/claude-3d-animator-v0.2.0.zip)
[![Browse styles](https://img.shields.io/badge/Styles-630-252B35?style=for-the-badge)](docs/style-atlas.md)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-252B35?style=for-the-badge&logo=cplusplus&logoColor=white)](3d-animator/engine/stage.hpp)
[![License](https://img.shields.io/badge/License-MIT-252B35?style=for-the-badge)](LICENSE)

**[Showcase](#see-it-in-motion)** · **[Style atlas](#630-style-catalog)** · **[Install](#install-in-30-seconds)** · **[Workflow](#how-it-works)** · **[Examples](#example-films)**

</div>

<table>
<tr>
<td align="center" width="25%"><h2>630</h2><sub>Extended styles</sub></td>
<td align="center" width="25%"><h2>30</h2><sub>Built-in looks</sub></td>
<td align="center" width="25%"><h2>16</h2><sub>Alternate studies</sub></td>
<td align="center" width="25%"><h2>60 fps</h2><sub>Built-in workflow</sub></td>
</tr>
</table>

## See it in motion

Two real C++ animation studies, rendered locally from editable source. No video generation model, stock effects or external footage.

<table>
<tr>
<td width="50%" align="center">
<img src="docs/atlas/study-503.gif" alt="C++ animated rainy city street with moving tram lights and water reflections" width="100%"><br>
<b>503 / Wet streets at night</b><br><sub>Cinematic rain, reflected neon, moving light</sub>
</td>
<td width="50%" align="center">
<img src="docs/atlas/study-630.gif" alt="C++ liquid motion graphics with glossy orange drops merging and separating" width="100%"><br>
<b>630 / Liquid motion graphics</b><br><sub>Fluid geometry, studio lighting, surface tension</sub>
</td>
</tr>
</table>

## 630-style catalog

From realistic cinematography to handcrafted materials, anime, sci-fi, product films, 3D typography and abstract motion design.

[<img src="docs/atlas/featured.webp" alt="Curated twelve-style visual atlas featuring cinematic rain, fluid motion, hyperreal macro, claymation, anime, architectural cutaways, pixel art, caustics, neon, paper craft, glass and circuit-board photography" width="100%">](docs/style-atlas.md)

<div align="center">

**[Browse all 630 reference stills](docs/style-atlas.md)**

**[Animated previews (630/630)](docs/animated-previews/README.md)** · **[Higher-resolution videos (630/630)](docs/animated-previews/hd/README.md)**

[Searchable style index](3d-animator/styles-catalog/CATALOG.md) · [Install and extract editable C++](3d-animator/references/style-catalog.md) · [Interactive animation gallery](https://usmanmahfooz.github.io/claude-3d-animator/)

</div>

All 630 original recipes are bundled for offline browsing. Install the optional pinned MIT-licensed upstream source library to extract editable C++ projects and reference stills. The 30 built-in styles remain available; some overlap with the extended library. The download does not duplicate the pre-rendered video collection.

```bash
cd 3d-animator
python3 scripts/style_catalog.py find neon rain reflections
python3 scripts/style_catalog.py show 503
python3 scripts/style_catalog.py install
python3 scripts/style_catalog.py extract 503 ./study-503
cd study-503
bash run.sh --preview 76
bash run.sh
```

## What it does

| Direction | Look development | Production |
|---|---|---|
| Script and shot timing | 630 searchable visual recipes | C++20 CPU-based rendering |
| Camera choreography | Materials, shadows, reflections and bloom | Parallel rendering with FFmpeg |
| Voiceover-synced cuts | 3D titles and motion graphics | Original procedural music and audio mix |
| 9:16 Shorts / 16:9 films | Built-in and extended style workflows | Preview frames and technical review |

## Install in 30 seconds

**[Download the ready-to-install 3D Animator skill ZIP (v0.2.0)](https://github.com/usmanmahfooz/claude-3d-animator/raw/refs/heads/main/docs/claude-3d-animator-v0.2.0.zip)**

The 1.2 MB archive contains the `3d-animator/` skill directory, including its C++ engine, styles, workflow references, example scenes, scripts, all 630 extended style recipes and license notices. You do not need to clone the gallery and download its preview media to install the skill. The extended C++ source is installed separately with one command. A fresh extraction was tested on Linux by compiling the sunlit-room example and rendering a 12-frame MP4 with FFmpeg.

**Claude Code** (macOS and Linux): Download and extract the ZIP into a new folder, open a terminal in that folder (the one containing `3d-animator/`), then run:

```bash
mkdir -p ~/.claude/skills
cp -r 3d-animator ~/.claude/skills/
```

**Claude Code** (Windows PowerShell): Download and extract the ZIP into a new folder, open PowerShell in that folder (the one containing `3d-animator`), then run:

```powershell
New-Item -ItemType Directory -Force "$HOME\.claude\skills"
Copy-Item -Recurse -Force ".\3d-animator" "$HOME\.claude\skills\"
```

**Contributors:** If you need the full repository, including the gallery and its preview media, use `git clone https://github.com/usmanmahfooz/claude-3d-animator` instead.

**First render:** Follow the [tested C++ animation quickstart](https://usmanmahfooz.github.io/guides/claude-cpp-animation.html) to compile a scene from your installed skill and render a short MP4.

**Claude.ai or the Claude desktop app:** Open **Plugins** in the sidebar, click **Add**, then **Upload plugin**, and choose the ZIP. If your sidebar says **Customize**, open **Skills**, click **+**, then **Create skill**, then **Upload a skill**. See the [Claude Help Center](https://support.claude.com/en/articles/12512180-use-skills-in-claude).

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
| Node.js 22.19+ *(optional)* | HyperFrames HTML overlays only; not needed for C++ rendering | [HyperFrames setup](https://github.com/heygen-com/hyperframes) |

</details>

## 30 animation styles

The built-in library includes 16 core techniques and 14 complete scenes, ready to adapt without installing the extended catalog.

<table>
<tr>
<td align="center" width="33%"><img src="docs/styles/room.jpg" alt="Photoreal sunlit room"><br><b>Sunlit room</b></td>
<td align="center" width="33%"><img src="docs/styles/text3d.jpg" alt="3D extruded lettering"><br><b>3D typography</b></td>
<td align="center" width="33%"><img src="docs/styles/lens.jpg" alt="Cinematic lens render"><br><b>Cinematic products</b></td>
</tr>
<tr>
<td align="center"><img src="docs/styles/claymation.jpg" alt="Claymation"><br><b>Claymation</b></td>
<td align="center"><img src="docs/styles/pixel-art.jpg" alt="Isometric pixel art"><br><b>Pixel art</b></td>
<td align="center"><img src="docs/styles/lidar.jpg" alt="LiDAR point cloud"><br><b>LiDAR</b></td>
</tr>
</table>

**[Browse all 30 built-in styles](docs/built-in-styles.md)** · [Core API](3d-animator/references/styles.md) · [Library guide](3d-animator/references/library.md)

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

<img src="docs/demo.gif" alt="3D animation rendered in C++: the No Blender Short" width="52%">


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

## About the project

- Developed and maintained by **UsmanWithAi**: watch the films on [YouTube @UsmanWith-Ai](https://www.youtube.com/@UsmanWith-Ai)
- Third-party MIT-licensed engine and style library: [engine license](3d-animator/engine/LICENSE_cpp-3d-styles.txt) · [catalog license](3d-animator/styles-catalog/LICENSE) · [upstream source details](3d-animator/references/style-catalog.md).
- Map data: [Natural Earth](https://www.naturalearthdata.com/) (public domain)
- Brand logos in the overlay example belong to their owners and are shown only as an example

<div align="center">

**If this skill helped you, star the repository so more creators can find it.**

<sub>Keywords: Claude skill · Claude Code skill · Anthropic · AI 3D animation · text to 3D video · C++ 3D renderer ·
software rasterizer · procedural animation · motion graphics · Blender alternative · AI video generator ·
YouTube Shorts · Instagram Reels · TikTok · explainer video · 3D map animation</sub>

</div>
