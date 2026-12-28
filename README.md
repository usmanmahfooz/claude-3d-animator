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

**[Showcase](#see-it-in-motion)** · **[Style atlas](#630-style-catalog)** · **[All 630 animations](#all-630-animations)** · **[Install](#install-in-30-seconds)** · **[Workflow](#how-it-works)** · **[Examples](#example-films)**

</div>

<table>
<tr>
<td align="center" width="25%"><h2>630</h2><sub>Animation styles</sub></td>
<td align="center" width="25%"><h2>630</h2><sub>Animated previews</sub></td>
<td align="center" width="25%"><h2>640×360</h2><sub>Higher-resolution previews</sub></td>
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

## Reusable character library

**Anime Lady (Lady Motion)** is a separate animated C++17 vector character with a complete copyable recipe, 10-second performance, transparent outputs and the original source. [Watch the character and copy the exact recipe](https://usmanmahfooz.github.io/claude-3d-animator/characters/anime-lady/) · [Source and build instructions](characters/anime-lady/REPRODUCE.md) · [Download the source-only ZIP](docs/characters/anime-lady/anime-lady-source.zip).

The original modular source and single-file build produced identical SVG frames across all four default modes. This character is separate from the 630 extended style IDs.

## 630-style catalog

From realistic cinematography to handcrafted materials, anime, sci-fi, product films, 3D typography and abstract motion design.

[<img src="docs/atlas/featured.webp" alt="Curated twelve-style visual atlas featuring cinematic rain, fluid motion, hyperreal macro, claymation, anime, architectural cutaways, pixel art, caustics, neon, paper craft, glass and circuit-board photography" width="100%">](docs/style-atlas.md)

<div align="center">

**[All 630 animations by name](#all-630-animations)** · **[Browse all 630 reference stills](docs/style-atlas.md)**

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

## All 630 animations

Every style in the extended Style Atlas is listed below, with a direct gallery link and its own higher-resolution MP4 preview. Expand a numbered group to browse it on GitHub, or use the [searchable Style Atlas](https://usmanmahfooz.github.io/claude-3d-animator/) to filter by name, mood, material or motion. The preview links do not load all videos at once.

<details open>
<summary><b>Styles 001 to 050 (50 animations)</b></summary>

- **001** [Chased brass marquetry](https://usmanmahfooz.github.io/claude-3d-animator/#style-1) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/001.mp4)
- **002** [Pulled amber](https://usmanmahfooz.github.io/claude-3d-animator/#style-2) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/002.mp4)
- **003** [Standing quillwork](https://usmanmahfooz.github.io/claude-3d-animator/#style-3) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/003.mp4)
- **004** [Thumbprint clay](https://usmanmahfooz.github.io/claude-3d-animator/#style-4) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/004.mp4)
- **005** [Soot in the sun](https://usmanmahfooz.github.io/claude-3d-animator/#style-5) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/005.mp4)
- **006** [Orbital backlight](https://usmanmahfooz.github.io/claude-3d-animator/#style-6) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/006.mp4)
- **007** [Furnace halation](https://usmanmahfooz.github.io/claude-3d-animator/#style-7) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/007.mp4)
- **008** [Sunlit impasto](https://usmanmahfooz.github.io/claude-3d-animator/#style-8) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/008.mp4)
- **009** [Cathedral flash glass](https://usmanmahfooz.github.io/claude-3d-animator/#style-9) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/009.mp4)
- **010** [Cable-knit relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-10) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/010.mp4)
- **011** [Slipstream basalt](https://usmanmahfooz.github.io/claude-3d-animator/#style-11) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/011.mp4)
- **012** [Glacial backlight](https://usmanmahfooz.github.io/claude-3d-animator/#style-12) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/012.mp4)
- **013** [Pelagic silver](https://usmanmahfooz.github.io/claude-3d-animator/#style-13) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/013.mp4)
- **014** [Flock sculpture](https://usmanmahfooz.github.io/claude-3d-animator/#style-14) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/014.mp4)
- **015** [Gilt smalti](https://usmanmahfooz.github.io/claude-3d-animator/#style-15) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/015.mp4)
- **016** [Hammered sunlight](https://usmanmahfooz.github.io/claude-3d-animator/#style-16) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/016.mp4)
- **017** [Attic red figure](https://usmanmahfooz.github.io/claude-3d-animator/#style-17) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/017.mp4)
- **018** [Chased silver](https://usmanmahfooz.github.io/claude-3d-animator/#style-18) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/018.mp4)
- **019** [Folded brass automata](https://usmanmahfooz.github.io/claude-3d-animator/#style-19) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/019.mp4)
- **020** [Gilded civic relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-20) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/020.mp4)
- **021** [Solarised silver](https://usmanmahfooz.github.io/claude-3d-animator/#style-21) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/021.mp4)
- **022** [Silk on china](https://usmanmahfooz.github.io/claude-3d-animator/#style-22) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/022.mp4)
- **023** [Monumental letterpress](https://usmanmahfooz.github.io/claude-3d-animator/#style-23) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/023.mp4)
- **024** [Fore-edge surfing](https://usmanmahfooz.github.io/claude-3d-animator/#style-24) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/024.mp4)
- **025** [Solar flux filaments](https://usmanmahfooz.github.io/claude-3d-animator/#style-25) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/025.mp4)
- **026** [Marble tesserae](https://usmanmahfooz.github.io/claude-3d-animator/#style-26) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/026.mp4)
- **027** [Moonlit brocade](https://usmanmahfooz.github.io/claude-3d-animator/#style-27) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/027.mp4)
- **028** [Banded carnelian](https://usmanmahfooz.github.io/claude-3d-animator/#style-28) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/028.mp4)
- **029** [Sourdough puppetry](https://usmanmahfooz.github.io/claude-3d-animator/#style-29) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/029.mp4)
- **030** [Broken gilt](https://usmanmahfooz.github.io/claude-3d-animator/#style-30) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/030.mp4)
- **031** [Marbled crema](https://usmanmahfooz.github.io/claude-3d-animator/#style-31) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/031.mp4)
- **032** [Limewash automata](https://usmanmahfooz.github.io/claude-3d-animator/#style-32) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/032.mp4)
- **033** [Echo contours](https://usmanmahfooz.github.io/claude-3d-animator/#style-33) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/033.mp4)
- **034** [Salt mirror](https://usmanmahfooz.github.io/claude-3d-animator/#style-34) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/034.mp4)
- **035** [Cane and candlelight](https://usmanmahfooz.github.io/claude-3d-animator/#style-35) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/035.mp4)
- **036** [Moonlit mezzotint](https://usmanmahfooz.github.io/claude-3d-animator/#style-36) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/036.mp4)
- **037** [Sheared mohair marionettes](https://usmanmahfooz.github.io/claude-3d-animator/#style-37) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/037.mp4)
- **038** [Airbrushed railway poster](https://usmanmahfooz.github.io/claude-3d-animator/#style-38) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/038.mp4)
- **039** [Gilded flower porcelain](https://usmanmahfooz.github.io/claude-3d-animator/#style-39) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/039.mp4)
- **040** [Thermal survey](https://usmanmahfooz.github.io/claude-3d-animator/#style-40) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/040.mp4)
- **041** [Living pin screen](https://usmanmahfooz.github.io/claude-3d-animator/#style-41) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/041.mp4)
- **042** [Prismatic lantern glass](https://usmanmahfooz.github.io/claude-3d-animator/#style-42) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/042.mp4)
- **043** [Fluted moon silk](https://usmanmahfooz.github.io/claude-3d-animator/#style-43) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/043.mp4)
- **044** [Velvet weather](https://usmanmahfooz.github.io/claude-3d-animator/#style-44) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/044.mp4)
- **045** [Tooled saddle leather](https://usmanmahfooz.github.io/claude-3d-animator/#style-45) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/045.mp4)
- **046** [Sunlit cells](https://usmanmahfooz.github.io/claude-3d-animator/#style-46) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/046.mp4)
- **047** [Wicker and embers](https://usmanmahfooz.github.io/claude-3d-animator/#style-47) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/047.mp4)
- **048** [Ember stipple](https://usmanmahfooz.github.io/claude-3d-animator/#style-48) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/048.mp4)
- **049** [Pearl aerostats](https://usmanmahfooz.github.io/claude-3d-animator/#style-49) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/049.mp4)
- **050** [Corrugated theatre](https://usmanmahfooz.github.io/claude-3d-animator/#style-50) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/050.mp4)

</details>

<details>
<summary><b>Styles 051 to 100 (50 animations)</b></summary>

- **051** [Venetian latticino](https://usmanmahfooz.github.io/claude-3d-animator/#style-51) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/051.mp4)
- **052** [Mineral radiography](https://usmanmahfooz.github.io/claude-3d-animator/#style-52) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/052.mp4)
- **053** [Chitin interference](https://usmanmahfooz.github.io/claude-3d-animator/#style-53) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/053.mp4)
- **054** [Sequential trichrome](https://usmanmahfooz.github.io/claude-3d-animator/#style-54) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/054.mp4)
- **055** [Wind-cut salt relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-55) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/055.mp4)
- **056** [Sugar and flame](https://usmanmahfooz.github.io/claude-3d-animator/#style-56) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/056.mp4)
- **057** [Piped gingerbread](https://usmanmahfooz.github.io/claude-3d-animator/#style-57) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/057.mp4)
- **058** [Transonic telephoto](https://usmanmahfooz.github.io/claude-3d-animator/#style-58) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/058.mp4)
- **059** [Interference stain](https://usmanmahfooz.github.io/claude-3d-animator/#style-59) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/059.mp4)
- **060** [Umber glazes](https://usmanmahfooz.github.io/claude-3d-animator/#style-60) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/060.mp4)
- **061** [Lapis filigree](https://usmanmahfooz.github.io/claude-3d-animator/#style-61) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/061.mp4)
- **062** [Refracted blue](https://usmanmahfooz.github.io/claude-3d-animator/#style-62) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/062.mp4)
- **063** [Brilliant cut](https://usmanmahfooz.github.io/claude-3d-animator/#style-63) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/063.mp4)
- **064** [Faceted gouache](https://usmanmahfooz.github.io/claude-3d-animator/#style-64) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/064.mp4)
- **065** [Red earth fresco](https://usmanmahfooz.github.io/claude-3d-animator/#style-65) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/065.mp4)
- **066** [Occultation plate](https://usmanmahfooz.github.io/claude-3d-animator/#style-66) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/066.mp4)
- **067** [Fissured limestone](https://usmanmahfooz.github.io/claude-3d-animator/#style-67) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/067.mp4)
- **068** [Crossed polarisers](https://usmanmahfooz.github.io/claude-3d-animator/#style-68) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/068.mp4)
- **069** [Palladium micrograph](https://usmanmahfooz.github.io/claude-3d-animator/#style-69) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/069.mp4)
- **070** [Airborne resist dye](https://usmanmahfooz.github.io/claude-3d-animator/#style-70) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/070.mp4)
- **071** [Phosphor contouring](https://usmanmahfooz.github.io/claude-3d-animator/#style-71) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/071.mp4)
- **072** [Floodlit high speed](https://usmanmahfooz.github.io/claude-3d-animator/#style-72) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/072.mp4)
- **073** [Rain lenses](https://usmanmahfooz.github.io/claude-3d-animator/#style-73) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/073.mp4)
- **074** [Sunblasted fresco](https://usmanmahfooz.github.io/claude-3d-animator/#style-74) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/074.mp4)
- **075** [Corona discharge](https://usmanmahfooz.github.io/claude-3d-animator/#style-75) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/075.mp4)
- **076** [Canopy gouache](https://usmanmahfooz.github.io/claude-3d-animator/#style-76) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/076.mp4)
- **077** [Haunted parquet](https://usmanmahfooz.github.io/claude-3d-animator/#style-77) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/077.mp4)
- **078** [Combustion microscopy](https://usmanmahfooz.github.io/claude-3d-animator/#style-78) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/078.mp4)
- **079** [Refracted breath](https://usmanmahfooz.github.io/claude-3d-animator/#style-79) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/079.mp4)
- **080** [Amber stunt print](https://usmanmahfooz.github.io/claude-3d-animator/#style-80) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/080.mp4)
- **081** [Split brush ink](https://usmanmahfooz.github.io/claude-3d-animator/#style-81) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/081.mp4)
- **082** [Raked glass apparition](https://usmanmahfooz.github.io/claude-3d-animator/#style-82) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/082.mp4)
- **083** [Scrapyard shadow puppetry](https://usmanmahfooz.github.io/claude-3d-animator/#style-83) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/083.mp4)
- **084** [Knife-edge schlieren](https://usmanmahfooz.github.io/claude-3d-animator/#style-84) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/084.mp4)
- **085** [Anamorphic freight graphics](https://usmanmahfooz.github.io/claude-3d-animator/#style-85) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/085.mp4)
- **086** [Snell’s window](https://usmanmahfooz.github.io/claude-3d-animator/#style-86) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/086.mp4)
- **087** [Basalt shadow relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-87) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/087.mp4)
- **088** [Ballpoint tangles](https://usmanmahfooz.github.io/claude-3d-animator/#style-88) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/088.mp4)
- **089** [Foreground precipice](https://usmanmahfooz.github.io/claude-3d-animator/#style-89) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/089.mp4)
- **090** [Porcelain lithophane grotto](https://usmanmahfooz.github.io/claude-3d-animator/#style-90) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/090.mp4)
- **091** [Light in flight](https://usmanmahfooz.github.io/claude-3d-animator/#style-91) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/091.mp4)
- **092** [Sunshade pictograms](https://usmanmahfooz.github.io/claude-3d-animator/#style-92) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/092.mp4)
- **093** [Inferior mirage](https://usmanmahfooz.github.io/claude-3d-animator/#style-93) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/093.mp4)
- **094** [Load-bearing sunbeams](https://usmanmahfooz.github.io/claude-3d-animator/#style-94) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/094.mp4)
- **095** [White correction pen](https://usmanmahfooz.github.io/claude-3d-animator/#style-95) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/095.mp4)
- **096** [Burning back projection](https://usmanmahfooz.github.io/claude-3d-animator/#style-96) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/096.mp4)
- **097** [Pierced terracotta](https://usmanmahfooz.github.io/claude-3d-animator/#style-97) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/097.mp4)
- **098** [Ripple caustics](https://usmanmahfooz.github.io/claude-3d-animator/#style-98) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/098.mp4)
- **099** [Cylindrical mirror caricature](https://usmanmahfooz.github.io/claude-3d-animator/#style-99) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/099.mp4)
- **100** [Diving bell silver](https://usmanmahfooz.github.io/claude-3d-animator/#style-100) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/100.mp4)

</details>

<details>
<summary><b>Styles 101 to 150 (50 animations)</b></summary>

- **101** [Two-colour shadow volumes](https://usmanmahfooz.github.io/claude-3d-animator/#style-101) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/101.mp4)
- **102** [Continuous vermilion contour](https://usmanmahfooz.github.io/claude-3d-animator/#style-102) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/102.mp4)
- **103** [Black velvet levitation](https://usmanmahfooz.github.io/claude-3d-animator/#style-103) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/103.mp4)
- **104** [Flameworked glass calligraphy](https://usmanmahfooz.github.io/claude-3d-animator/#style-104) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/104.mp4)
- **105** [Seismic relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-105) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/105.mp4)
- **106** [Couture in negative space](https://usmanmahfooz.github.io/claude-3d-animator/#style-106) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/106.mp4)
- **107** [Cathedral surf](https://usmanmahfooz.github.io/claude-3d-animator/#style-107) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/107.mp4)
- **108** [Liquid mirror harvest](https://usmanmahfooz.github.io/claude-3d-animator/#style-108) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/108.mp4)
- **109** [Rubbed charcoal](https://usmanmahfooz.github.io/claude-3d-animator/#style-109) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/109.mp4)
- **110** [Flash wall acrobatics](https://usmanmahfooz.github.io/claude-3d-animator/#style-110) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/110.mp4)
- **111** [Sheared velvet downhill](https://usmanmahfooz.github.io/claude-3d-animator/#style-111) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/111.mp4)
- **112** [Swept clearance solids](https://usmanmahfooz.github.io/claude-3d-animator/#style-112) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/112.mp4)
- **113** [Bauhaus](https://usmanmahfooz.github.io/claude-3d-animator/#style-113) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/113.mp4)
- **114** [Breathing mosaic skin](https://usmanmahfooz.github.io/claude-3d-animator/#style-114) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/114.mp4)
- **115** [Watercolour storybook animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-115) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/115.mp4)
- **116** [Palette knife swipes](https://usmanmahfooz.github.io/claude-3d-animator/#style-116) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/116.mp4)
- **117** [Barefoot varnish](https://usmanmahfooz.github.io/claude-3d-animator/#style-117) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/117.mp4)
- **118** [Two-faced spangle cloth](https://usmanmahfooz.github.io/claude-3d-animator/#style-118) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/118.mp4)
- **119** [Chronophotographic ranks](https://usmanmahfooz.github.io/claude-3d-animator/#style-119) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/119.mp4)
- **120** [De Stijl](https://usmanmahfooz.github.io/claude-3d-animator/#style-120) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/120.mp4)
- **121** [Transmitted venation](https://usmanmahfooz.github.io/claude-3d-animator/#style-121) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/121.mp4)
- **122** [Mixed frame rate action](https://usmanmahfooz.github.io/claude-3d-animator/#style-122) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/122.mp4)
- **123** [Clocked colour proofs](https://usmanmahfooz.github.io/claude-3d-animator/#style-123) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/123.mp4)
- **124** [Steam graffiti](https://usmanmahfooz.github.io/claude-3d-animator/#style-124) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/124.mp4)
- **125** [Stuffed trapunto theatre](https://usmanmahfooz.github.io/claude-3d-animator/#style-125) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/125.mp4)
- **126** [Time as altitude](https://usmanmahfooz.github.io/claude-3d-animator/#style-126) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/126.mp4)
- **127** [Constructivism](https://usmanmahfooz.github.io/claude-3d-animator/#style-127) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/127.mp4)
- **128** [Amber flight membranes](https://usmanmahfooz.github.io/claude-3d-animator/#style-128) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/128.mp4)
- **129** [Object animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-129) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/129.mp4)
- **130** [Wet dragged portrait](https://usmanmahfooz.github.io/claude-3d-animator/#style-130) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/130.mp4)
- **131** [Laundry negative](https://usmanmahfooz.github.io/claude-3d-animator/#style-131) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/131.mp4)
- **132** [Laddered silk stockings](https://usmanmahfooz.github.io/claude-3d-animator/#style-132) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/132.mp4)
- **133** [Strip camera sculpture](https://usmanmahfooz.github.io/claude-3d-animator/#style-133) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/133.mp4)
- **134** [Swiss International Typographic Style](https://usmanmahfooz.github.io/claude-3d-animator/#style-134) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/134.mp4)
- **135** [The comb of winter](https://usmanmahfooz.github.io/claude-3d-animator/#style-135) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/135.mp4)
- **136** [Cel shading](https://usmanmahfooz.github.io/claude-3d-animator/#style-136) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/136.mp4)
- **137** [Hinged profile portrait](https://usmanmahfooz.github.io/claude-3d-animator/#style-137) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/137.mp4)
- **138** [Tin concertina](https://usmanmahfooz.github.io/claude-3d-animator/#style-138) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/138.mp4)
- **139** [Sand roller casting](https://usmanmahfooz.github.io/claude-3d-animator/#style-139) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/139.mp4)
- **140** [Side-scan acoustic shadows](https://usmanmahfooz.github.io/claude-3d-animator/#style-140) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/140.mp4)
- **141** [Flexographic air pillows](https://usmanmahfooz.github.io/claude-3d-animator/#style-141) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/141.mp4)
- **142** [Diamond dust sundog](https://usmanmahfooz.github.io/claude-3d-animator/#style-142) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/142.mp4)
- **143** [Vertical surf](https://usmanmahfooz.github.io/claude-3d-animator/#style-143) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/143.mp4)
- **144** [Radial street painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-144) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/144.mp4)
- **145** [Balloon cathedral](https://usmanmahfooz.github.io/claude-3d-animator/#style-145) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/145.mp4)
- **146** [Clay cane portraiture](https://usmanmahfooz.github.io/claude-3d-animator/#style-146) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/146.mp4)
- **147** [Confocal terraces](https://usmanmahfooz.github.io/claude-3d-animator/#style-147) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/147.mp4)
- **148** [Vacuum-formed theatre](https://usmanmahfooz.github.io/claude-3d-animator/#style-148) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/148.mp4)
- **149** [Brocken spectre](https://usmanmahfooz.github.io/claude-3d-animator/#style-149) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/149.mp4)
- **150** [Reversed suspension](https://usmanmahfooz.github.io/claude-3d-animator/#style-150) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/150.mp4)

</details>

<details>
<summary><b>Styles 151 to 200 (50 animations)</b></summary>

- **151** [Reverse perspective supper](https://usmanmahfooz.github.io/claude-3d-animator/#style-151) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/151.mp4)
- **152** [Breakaway paper](https://usmanmahfooz.github.io/claude-3d-animator/#style-152) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/152.mp4)
- **153** [Lost-wax bronze and refractory plaster](https://usmanmahfooz.github.io/claude-3d-animator/#style-153) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/153.mp4)
- **154** [Spectral baggage radiography](https://usmanmahfooz.github.io/claude-3d-animator/#style-154) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/154.mp4)
- **155** [Tear strip illustration](https://usmanmahfooz.github.io/claude-3d-animator/#style-155) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/155.mp4)
- **156** [Lightning inside the shelf](https://usmanmahfooz.github.io/claude-3d-animator/#style-156) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/156.mp4)
- **157** [Gravity around corners](https://usmanmahfooz.github.io/claude-3d-animator/#style-157) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/157.mp4)
- **158** [Shattered still life](https://usmanmahfooz.github.io/claude-3d-animator/#style-158) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/158.mp4)
- **159** [Awnings after rain](https://usmanmahfooz.github.io/claude-3d-animator/#style-159) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/159.mp4)
- **160** [Elastic mould over plaster](https://usmanmahfooz.github.io/claude-3d-animator/#style-160) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/160.mp4)
- **161** [Ultrasonic pulse echoes](https://usmanmahfooz.github.io/claude-3d-animator/#style-161) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/161.mp4)
- **162** [Confectionery in register](https://usmanmahfooz.github.io/claude-3d-animator/#style-162) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/162.mp4)
- **163** [Sunlight through moving lace](https://usmanmahfooz.github.io/claude-3d-animator/#style-163) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/163.mp4)
- **164** [Faceted gravity wells](https://usmanmahfooz.github.io/claude-3d-animator/#style-164) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/164.mp4)
- **165** [Watercolour backruns](https://usmanmahfooz.github.io/claude-3d-animator/#style-165) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/165.mp4)
- **166** [Corner shop hemisphere](https://usmanmahfooz.github.io/claude-3d-animator/#style-166) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/166.mp4)
- **167** [Replacement faces in powder paint](https://usmanmahfooz.github.io/claude-3d-animator/#style-167) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/167.mp4)
- **168** [Frustrated reflection](https://usmanmahfooz.github.io/claude-3d-animator/#style-168) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/168.mp4)
- **169** [Art Nouveau](https://usmanmahfooz.github.io/claude-3d-animator/#style-169) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/169.mp4)
- **170** [Load-bearing silhouettes](https://usmanmahfooz.github.io/claude-3d-animator/#style-170) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/170.mp4)
- **171** [Needle-eye landscapes](https://usmanmahfooz.github.io/claude-3d-animator/#style-171) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/171.mp4)
- **172** [Lifted aquatint](https://usmanmahfooz.github.io/claude-3d-animator/#style-172) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/172.mp4)
- **173** [Barbershop silver](https://usmanmahfooz.github.io/claude-3d-animator/#style-173) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/173.mp4)
- **174** [Rod theatre in carved blackwood](https://usmanmahfooz.github.io/claude-3d-animator/#style-174) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/174.mp4)
- **175** [Carbon transfer relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-175) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/175.mp4)
- **176** [Art Deco](https://usmanmahfooz.github.io/claude-3d-animator/#style-176) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/176.mp4)
- **177** [Pulsed woodland illumination](https://usmanmahfooz.github.io/claude-3d-animator/#style-177) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/177.mp4)
- **178** [Rooftop scale breach](https://usmanmahfooz.github.io/claude-3d-animator/#style-178) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/178.mp4)
- **179** [Combed floating ink](https://usmanmahfooz.github.io/claude-3d-animator/#style-179) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/179.mp4)
- **180** [Bass bell street](https://usmanmahfooz.github.io/claude-3d-animator/#style-180) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/180.mp4)
- **181** [Handsewn glove grotesques](https://usmanmahfooz.github.io/claude-3d-animator/#style-181) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/181.mp4)
- **182** [Heat retained in stone](https://usmanmahfooz.github.io/claude-3d-animator/#style-182) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/182.mp4)
- **183** [Mid-century modernism](https://usmanmahfooz.github.io/claude-3d-animator/#style-183) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/183.mp4)
- **184** [A shield of turning bees](https://usmanmahfooz.github.io/claude-3d-animator/#style-184) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/184.mp4)
- **185** [Weather through a pocket](https://usmanmahfooz.github.io/claude-3d-animator/#style-185) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/185.mp4)
- **186** [Spirits in wet lacquer](https://usmanmahfooz.github.io/claude-3d-animator/#style-186) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/186.mp4)
- **187** [City on a sling](https://usmanmahfooz.github.io/claude-3d-animator/#style-187) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/187.mp4)
- **188** [Gravity string ballet](https://usmanmahfooz.github.io/claude-3d-animator/#style-188) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/188.mp4)
- **189** [Contact print under suction](https://usmanmahfooz.github.io/claude-3d-animator/#style-189) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/189.mp4)
- **190** [Brutalism](https://usmanmahfooz.github.io/claude-3d-animator/#style-190) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/190.mp4)
- **191** [Low tide semaphore](https://usmanmahfooz.github.io/claude-3d-animator/#style-191) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/191.mp4)
- **192** [Threshold miniatures](https://usmanmahfooz.github.io/claude-3d-animator/#style-192) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/192.mp4)
- **193** [Three chalks on grey](https://usmanmahfooz.github.io/claude-3d-animator/#style-193) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/193.mp4)
- **194** [Slit finish](https://usmanmahfooz.github.io/claude-3d-animator/#style-194) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/194.mp4)
- **195** [Steam-bent café furniture](https://usmanmahfooz.github.io/claude-3d-animator/#style-195) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/195.mp4)
- **196** [Catchment casting](https://usmanmahfooz.github.io/claude-3d-animator/#style-196) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/196.mp4)
- **197** [Variable width race numerals](https://usmanmahfooz.github.io/claude-3d-animator/#style-197) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/197.mp4)
- **198** [A hanging slab of blue snow](https://usmanmahfooz.github.io/claude-3d-animator/#style-198) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/198.mp4)
- **199** [Migratory camouflage](https://usmanmahfooz.github.io/claude-3d-animator/#style-199) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/199.mp4)
- **200** [Burnished graphite](https://usmanmahfooz.github.io/claude-3d-animator/#style-200) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/200.mp4)

</details>

<details>
<summary><b>Styles 201 to 250 (50 animations)</b></summary>

- **201** [Ring flash rodeo](https://usmanmahfooz.github.io/claude-3d-animator/#style-201) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/201.mp4)
- **202** [Kerf-cut plywood concertina](https://usmanmahfooz.github.io/claude-3d-animator/#style-202) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/202.mp4)
- **203** [Travel-time terrain](https://usmanmahfooz.github.io/claude-3d-animator/#style-203) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/203.mp4)
- **204** [Ribbon ligatures](https://usmanmahfooz.github.io/claude-3d-animator/#style-204) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/204.mp4)
- **205** [Black sand handwriting](https://usmanmahfooz.github.io/claude-3d-animator/#style-205) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/205.mp4)
- **206** [Gravity-stripped pattern](https://usmanmahfooz.github.io/claude-3d-animator/#style-206) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/206.mp4)
- **207** [Silverpoint on rose ground](https://usmanmahfooz.github.io/claude-3d-animator/#style-207) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/207.mp4)
- **208** [Torch calligraphy](https://usmanmahfooz.github.io/claude-3d-animator/#style-208) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/208.mp4)
- **209** [Greenwood ribbon carving](https://usmanmahfooz.github.io/claude-3d-animator/#style-209) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/209.mp4)
- **210** [Contours of sunlight](https://usmanmahfooz.github.io/claude-3d-animator/#style-210) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/210.mp4)
- **211** [Fluted slab serifs](https://usmanmahfooz.github.io/claude-3d-animator/#style-211) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/211.mp4)
- **212** [A glacier turns turtle](https://usmanmahfooz.github.io/claude-3d-animator/#style-212) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/212.mp4)
- **213** [Spun aerial perspective](https://usmanmahfooz.github.io/claude-3d-animator/#style-213) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/213.mp4)
- **214** [Chisel charcoal](https://usmanmahfooz.github.io/claude-3d-animator/#style-214) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/214.mp4)
- **215** [Whip blades](https://usmanmahfooz.github.io/claude-3d-animator/#style-215) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/215.mp4)
- **216** [Split bamboo thunder](https://usmanmahfooz.github.io/claude-3d-animator/#style-216) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/216.mp4)
- **217** [Unfolded fault atlas](https://usmanmahfooz.github.io/claude-3d-animator/#style-217) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/217.mp4)
- **218** [Monoline punctuation rigging](https://usmanmahfooz.github.io/claude-3d-animator/#style-218) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/218.mp4)
- **219** [The red bank peels](https://usmanmahfooz.github.io/claude-3d-animator/#style-219) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/219.mp4)
- **220** [Stolen depth](https://usmanmahfooz.github.io/claude-3d-animator/#style-220) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/220.mp4)
- **221** [Swell cut engraving](https://usmanmahfooz.github.io/claude-3d-animator/#style-221) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/221.mp4)
- **222** [Scarifier sunrise](https://usmanmahfooz.github.io/claude-3d-animator/#style-222) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/222.mp4)
- **223** [Eccentric wheel throwing](https://usmanmahfooz.github.io/claude-3d-animator/#style-223) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/223.mp4)
- **224** [Following cutaway](https://usmanmahfooz.github.io/claude-3d-animator/#style-224) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/224.mp4)
- **225** [Arts and Crafts](https://usmanmahfooz.github.io/claude-3d-animator/#style-225) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/225.mp4)
- **226** [Tendril springs](https://usmanmahfooz.github.io/claude-3d-animator/#style-226) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/226.mp4)
- **227** [Handcrafted low poly animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-227) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/227.mp4)
- **228** [Drypoint burr](https://usmanmahfooz.github.io/claude-3d-animator/#style-228) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/228.mp4)
- **229** [Rolling copper](https://usmanmahfooz.github.io/claude-3d-animator/#style-229) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/229.mp4)
- **230** [Sgraffito in the round](https://usmanmahfooz.github.io/claude-3d-animator/#style-230) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/230.mp4)
- **231** [Exploded axial drawing](https://usmanmahfooz.github.io/claude-3d-animator/#style-231) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/231.mp4)
- **232** [Vienna Secession](https://usmanmahfooz.github.io/claude-3d-animator/#style-232) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/232.mp4)
- **233** [Piano of shadows](https://usmanmahfooz.github.io/claude-3d-animator/#style-233) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/233.mp4)
- **234** [Voxel art animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-234) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/234.mp4)
- **235** [Open bite etching](https://usmanmahfooz.github.io/claude-3d-animator/#style-235) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/235.mp4)
- **236** [Bottling foam](https://usmanmahfooz.github.io/claude-3d-animator/#style-236) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/236.mp4)
- **237** [Coil-built stairwell](https://usmanmahfooz.github.io/claude-3d-animator/#style-237) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/237.mp4)
- **238** [Ghost casing and solid air](https://usmanmahfooz.github.io/claude-3d-animator/#style-238) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/238.mp4)
- **239** [Psychedelic poster](https://usmanmahfooz.github.io/claude-3d-animator/#style-239) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/239.mp4)
- **240** [Bamboo shedding its armour](https://usmanmahfooz.github.io/claude-3d-animator/#style-240) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/240.mp4)
- **241** [Miniature diorama animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-241) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/241.mp4)
- **242** [Roulette engraving](https://usmanmahfooz.github.io/claude-3d-animator/#style-242) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/242.mp4)
- **243** [Concrete tide](https://usmanmahfooz.github.io/claude-3d-animator/#style-243) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/243.mp4)
- **244** [Combed slipware breakers](https://usmanmahfooz.github.io/claude-3d-animator/#style-244) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/244.mp4)
- **245** [Inside-out pipe drawing](https://usmanmahfooz.github.io/claude-3d-animator/#style-245) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/245.mp4)
- **246** [Memphis design](https://usmanmahfooz.github.io/claude-3d-animator/#style-246) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/246.mp4)
- **247** [Water in a desert rosette](https://usmanmahfooz.github.io/claude-3d-animator/#style-247) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/247.mp4)
- **248** [Hand-painted 3D animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-248) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/248.mp4)
- **249** [Impressionism](https://usmanmahfooz.github.io/claude-3d-animator/#style-249) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/249.mp4)
- **250** [Film noir](https://usmanmahfooz.github.io/claude-3d-animator/#style-250) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/250.mp4)

</details>

<details>
<summary><b>Styles 251 to 300 (50 animations)</b></summary>

- **251** [Bobbin lace ballroom](https://usmanmahfooz.github.io/claude-3d-animator/#style-251) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/251.mp4)
- **252** [Crush-cell section](https://usmanmahfooz.github.io/claude-3d-animator/#style-252) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/252.mp4)
- **253** [Zebra reflection studio](https://usmanmahfooz.github.io/claude-3d-animator/#style-253) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/253.mp4)
- **254** [A lake on one eyelid](https://usmanmahfooz.github.io/claude-3d-animator/#style-254) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/254.mp4)
- **255** [Box-shaped pressure waves](https://usmanmahfooz.github.io/claude-3d-animator/#style-255) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/255.mp4)
- **256** [Pointillism](https://usmanmahfooz.github.io/claude-3d-animator/#style-256) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/256.mp4)
- **257** [Golden Age Hollywood musical](https://usmanmahfooz.github.io/claude-3d-animator/#style-257) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/257.mp4)
- **258** [Knotted rope architecture](https://usmanmahfooz.github.io/claude-3d-animator/#style-258) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/258.mp4)
- **259** [Granular force chains](https://usmanmahfooz.github.io/claude-3d-animator/#style-259) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/259.mp4)
- **260** [Split chevron camouflage](https://usmanmahfooz.github.io/claude-3d-animator/#style-260) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/260.mp4)
- **261** [Two drums at dusk](https://usmanmahfooz.github.io/claude-3d-animator/#style-261) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/261.mp4)
- **262** [Harmonic brickwork](https://usmanmahfooz.github.io/claude-3d-animator/#style-262) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/262.mp4)
- **263** [Post-Impressionism](https://usmanmahfooz.github.io/claude-3d-animator/#style-263) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/263.mp4)
- **264** [Three-strip Technicolor](https://usmanmahfooz.github.io/claude-3d-animator/#style-264) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/264.mp4)
- **265** [Weighted round braid](https://usmanmahfooz.github.io/claude-3d-animator/#style-265) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/265.mp4)
- **266** [Strain grid in gel](https://usmanmahfooz.github.io/claude-3d-animator/#style-266) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/266.mp4)
- **267** [Streamlining by light pipe](https://usmanmahfooz.github.io/claude-3d-animator/#style-267) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/267.mp4)
- **268** [A moustache on the seabed](https://usmanmahfooz.github.io/claude-3d-animator/#style-268) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/268.mp4)
- **269** [Standing-wave parquet](https://usmanmahfooz.github.io/claude-3d-animator/#style-269) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/269.mp4)
- **270** [Fauvism](https://usmanmahfooz.github.io/claude-3d-animator/#style-270) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/270.mp4)
- **271** [Tilt-shift miniatures](https://usmanmahfooz.github.io/claude-3d-animator/#style-271) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/271.mp4)
- **272** [Bugle bead rain](https://usmanmahfooz.github.io/claude-3d-animator/#style-272) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/272.mp4)
- **273** [Laminated failure](https://usmanmahfooz.github.io/claude-3d-animator/#style-273) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/273.mp4)
- **274** [Drafting tape coachwork](https://usmanmahfooz.github.io/claude-3d-animator/#style-274) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/274.mp4)
- **275** [Inches of moonlight](https://usmanmahfooz.github.io/claude-3d-animator/#style-275) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/275.mp4)
- **276** [Frost at the nodes](https://usmanmahfooz.github.io/claude-3d-animator/#style-276) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/276.mp4)
- **277** [Monotype ghost pull](https://usmanmahfooz.github.io/claude-3d-animator/#style-277) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/277.mp4)
- **278** [Chiaroscuro cinematography](https://usmanmahfooz.github.io/claude-3d-animator/#style-278) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/278.mp4)
- **279** [Japanese origami](https://usmanmahfooz.github.io/claude-3d-animator/#style-279) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/279.mp4)
- **280** [Zebra deflectometry](https://usmanmahfooz.github.io/claude-3d-animator/#style-280) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/280.mp4)
- **281** [Magnetic flip signs](https://usmanmahfooz.github.io/claude-3d-animator/#style-281) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/281.mp4)
- **282** [Hair ice on black alder](https://usmanmahfooz.github.io/claude-3d-animator/#style-282) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/282.mp4)
- **283** [Travelling seasons](https://usmanmahfooz.github.io/claude-3d-animator/#style-283) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/283.mp4)
- **284** [Blind embossed white](https://usmanmahfooz.github.io/claude-3d-animator/#style-284) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/284.mp4)
- **285** [Hyperreal macro photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-285) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/285.mp4)
- **286** [Mexican papel picado](https://usmanmahfooz.github.io/claude-3d-animator/#style-286) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/286.mp4)
- **287** [Air-gap interference](https://usmanmahfooz.github.io/claude-3d-animator/#style-287) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/287.mp4)
- **288** [Vacuum fluorescent dashboard](https://usmanmahfooz.github.io/claude-3d-animator/#style-288) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/288.mp4)
- **289** [Travertine spillways](https://usmanmahfooz.github.io/claude-3d-animator/#style-289) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/289.mp4)
- **290** [Local slow motion](https://usmanmahfooz.github.io/claude-3d-animator/#style-290) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/290.mp4)
- **291** [Bridged stencil print](https://usmanmahfooz.github.io/claude-3d-animator/#style-291) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/291.mp4)
- **292** [Climbing photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-292) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/292.mp4)
- **293** [Korean jogakbo](https://usmanmahfooz.github.io/claude-3d-animator/#style-293) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/293.mp4)
- **294** [Shadow moiré](https://usmanmahfooz.github.io/claude-3d-animator/#style-294) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/294.mp4)
- **295** [Electrophoretic luggage tags](https://usmanmahfooz.github.io/claude-3d-animator/#style-295) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/295.mp4)
- **296** [Hopper salt](https://usmanmahfooz.github.io/claude-3d-animator/#style-296) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/296.mp4)
- **297** [Suspended cascade](https://usmanmahfooz.github.io/claude-3d-animator/#style-297) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/297.mp4)
- **298** [Grease lithograph](https://usmanmahfooz.github.io/claude-3d-animator/#style-298) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/298.mp4)
- **299** [Split-level underwater photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-299) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/299.mp4)
- **300** [Chinese paper lantern making](https://usmanmahfooz.github.io/claude-3d-animator/#style-300) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/300.mp4)

</details>

<details>
<summary><b>Styles 301 to 350 (50 animations)</b></summary>

- **301** [Speckle interferogram](https://usmanmahfooz.github.io/claude-3d-animator/#style-301) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/301.mp4)
- **302** [Edge-lit acrylic annunciators](https://usmanmahfooz.github.io/claude-3d-animator/#style-302) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/302.mp4)
- **303** [The icicle beneath the ice](https://usmanmahfooz.github.io/claude-3d-animator/#style-303) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/303.mp4)
- **304** [Stratified age](https://usmanmahfooz.github.io/claude-3d-animator/#style-304) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/304.mp4)
- **305** [Ukiyo-e woodblock printing](https://usmanmahfooz.github.io/claude-3d-animator/#style-305) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/305.mp4)
- **306** [Sliding clay](https://usmanmahfooz.github.io/claude-3d-animator/#style-306) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/306.mp4)
- **307** [Dry stone coursing](https://usmanmahfooz.github.io/claude-3d-animator/#style-307) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/307.mp4)
- **308** [Projection workshop](https://usmanmahfooz.github.io/claude-3d-animator/#style-308) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/308.mp4)
- **309** [Lipstick relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-309) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/309.mp4)
- **310** [Liquid armour on sea kale](https://usmanmahfooz.github.io/claude-3d-animator/#style-310) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/310.mp4)
- **311** [Hinged water mirrors](https://usmanmahfooz.github.io/claude-3d-animator/#style-311) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/311.mp4)
- **312** [Javanese batik](https://usmanmahfooz.github.io/claude-3d-animator/#style-312) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/312.mp4)
- **313** [Arena snow](https://usmanmahfooz.github.io/claude-3d-animator/#style-313) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/313.mp4)
- **314** [Ribbed vault centring](https://usmanmahfooz.github.io/claude-3d-animator/#style-314) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/314.mp4)
- **315** [Ruled brass throat](https://usmanmahfooz.github.io/claude-3d-animator/#style-315) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/315.mp4)
- **316** [Pressed powder architecture](https://usmanmahfooz.github.io/claude-3d-animator/#style-316) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/316.mp4)
- **317** [A web made of suns](https://usmanmahfooz.github.io/claude-3d-animator/#style-317) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/317.mp4)
- **318** [Dissenting convex mirrors](https://usmanmahfooz.github.io/claude-3d-animator/#style-318) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/318.mp4)
- **319** [Egyptian sunken relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-319) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/319.mp4)
- **320** [Foam quarry](https://usmanmahfooz.github.io/claude-3d-animator/#style-320) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/320.mp4)
- **321** [Soapstone captive links](https://usmanmahfooz.github.io/claude-3d-animator/#style-321) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/321.mp4)
- **322** [Constant-width road](https://usmanmahfooz.github.io/claude-3d-animator/#style-322) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/322.mp4)
- **323** [Inlaid manicure](https://usmanmahfooz.github.io/claude-3d-animator/#style-323) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/323.mp4)
- **324** [Virga over the badlands](https://usmanmahfooz.github.io/claude-3d-animator/#style-324) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/324.mp4)
- **325** [Tilting silver rooms](https://usmanmahfooz.github.io/claude-3d-animator/#style-325) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/325.mp4)
- **326** [Brazilian cordel woodcut](https://usmanmahfooz.github.io/claude-3d-animator/#style-326) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/326.mp4)
- **327** [Woven rebound](https://usmanmahfooz.github.io/claude-3d-animator/#style-327) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/327.mp4)
- **328** [Terrazzo fault line](https://usmanmahfooz.github.io/claude-3d-animator/#style-328) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/328.mp4)
- **329** [Dissection by shadow](https://usmanmahfooz.github.io/claude-3d-animator/#style-329) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/329.mp4)
- **330** [Waterline fragrance](https://usmanmahfooz.github.io/claude-3d-animator/#style-330) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/330.mp4)
- **331** [Rain writes in dust](https://usmanmahfooz.github.io/claude-3d-animator/#style-331) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/331.mp4)
- **332** [Sunken mirror extensions](https://usmanmahfooz.github.io/claude-3d-animator/#style-332) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/332.mp4)
- **333** [Renaissance](https://usmanmahfooz.github.io/claude-3d-animator/#style-333) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/333.mp4)
- **334** [Hand-tinted silent comedy](https://usmanmahfooz.github.io/claude-3d-animator/#style-334) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/334.mp4)
- **335** [Islamic geometric pattern](https://usmanmahfooz.github.io/claude-3d-animator/#style-335) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/335.mp4)
- **336** [Wind tunnel comb](https://usmanmahfooz.github.io/claude-3d-animator/#style-336) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/336.mp4)
- **337** [Gothic](https://usmanmahfooz.github.io/claude-3d-animator/#style-337) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/337.mp4)
- **338** [Light through a molehill](https://usmanmahfooz.github.io/claude-3d-animator/#style-338) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/338.mp4)
- **339** [Pleated city distance](https://usmanmahfooz.github.io/claude-3d-animator/#style-339) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/339.mp4)
- **340** [Baroque chiaroscuro](https://usmanmahfooz.github.io/claude-3d-animator/#style-340) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/340.mp4)
- **341** [Neon cyberpunk](https://usmanmahfooz.github.io/claude-3d-animator/#style-341) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/341.mp4)
- **342** [Korean inlaid celadon](https://usmanmahfooz.github.io/claude-3d-animator/#style-342) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/342.mp4)
- **343** [Magnetic compass carpet](https://usmanmahfooz.github.io/claude-3d-animator/#style-343) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/343.mp4)
- **344** [Streamline Moderne](https://usmanmahfooz.github.io/claude-3d-animator/#style-344) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/344.mp4)
- **345** [A cave hung with fishing lines](https://usmanmahfooz.github.io/claude-3d-animator/#style-345) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/345.mp4)
- **346** [Expanding airshaft](https://usmanmahfooz.github.io/claude-3d-animator/#style-346) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/346.mp4)
- **347** [Rococo](https://usmanmahfooz.github.io/claude-3d-animator/#style-347) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/347.mp4)
- **348** [Panning sports photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-348) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/348.mp4)
- **349** [Vietnamese lacquer painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-349) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/349.mp4)
- **350** [Dye lamellae](https://usmanmahfooz.github.io/claude-3d-animator/#style-350) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/350.mp4)

</details>

<details>
<summary><b>Styles 351 to 400 (50 animations)</b></summary>

- **351** [International Style glass architecture](https://usmanmahfooz.github.io/claude-3d-animator/#style-351) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/351.mp4)
- **352** [Wing leather at dawn](https://usmanmahfooz.github.io/claude-3d-animator/#style-352) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/352.mp4)
- **353** [Knotted terrain](https://usmanmahfooz.github.io/claude-3d-animator/#style-353) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/353.mp4)
- **354** [Romanticism](https://usmanmahfooz.github.io/claude-3d-animator/#style-354) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/354.mp4)
- **355** [Split-diopter suspense](https://usmanmahfooz.github.io/claude-3d-animator/#style-355) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/355.mp4)
- **356** [Filipino capiz shell windows](https://usmanmahfooz.github.io/claude-3d-animator/#style-356) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/356.mp4)
- **357** [Oil streaks on a hull](https://usmanmahfooz.github.io/claude-3d-animator/#style-357) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/357.mp4)
- **358** [High-tech architecture](https://usmanmahfooz.github.io/claude-3d-animator/#style-358) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/358.mp4)
- **359** [The spiral room](https://usmanmahfooz.github.io/claude-3d-animator/#style-359) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/359.mp4)
- **360** [Pinched horizon](https://usmanmahfooz.github.io/claude-3d-animator/#style-360) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/360.mp4)
- **361** [Cubism](https://usmanmahfooz.github.io/claude-3d-animator/#style-361) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/361.mp4)
- **362** [Rotor curtain](https://usmanmahfooz.github.io/claude-3d-animator/#style-362) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/362.mp4)
- **363** [Play-Doh stop motion](https://usmanmahfooz.github.io/claude-3d-animator/#style-363) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/363.mp4)
- **364** [Nodal sand table](https://usmanmahfooz.github.io/claude-3d-animator/#style-364) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/364.mp4)
- **365** [Cellular running soles](https://usmanmahfooz.github.io/claude-3d-animator/#style-365) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/365.mp4)
- **366** [A thousand little eclipses](https://usmanmahfooz.github.io/claude-3d-animator/#style-366) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/366.mp4)
- **367** [Hollow antlers](https://usmanmahfooz.github.io/claude-3d-animator/#style-367) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/367.mp4)
- **368** [Dada](https://usmanmahfooz.github.io/claude-3d-animator/#style-368) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/368.mp4)
- **369** [Ballroom tide](https://usmanmahfooz.github.io/claude-3d-animator/#style-369) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/369.mp4)
- **370** [Claymation](https://usmanmahfooz.github.io/claude-3d-animator/#style-370) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/370.mp4)
- **371** [String envelopes](https://usmanmahfooz.github.io/claude-3d-animator/#style-371) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/371.mp4)
- **372** [Racquet string graphics](https://usmanmahfooz.github.io/claude-3d-animator/#style-372) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/372.mp4)
- **373** [A hillside turns silver](https://usmanmahfooz.github.io/claude-3d-animator/#style-373) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/373.mp4)
- **374** [Emptiness under pressure](https://usmanmahfooz.github.io/claude-3d-animator/#style-374) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/374.mp4)
- **375** [Surrealism](https://usmanmahfooz.github.io/claude-3d-animator/#style-375) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/375.mp4)
- **376** [Runway shimmer](https://usmanmahfooz.github.io/claude-3d-animator/#style-376) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/376.mp4)
- **377** [Stop-motion puppetry](https://usmanmahfooz.github.io/claude-3d-animator/#style-377) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/377.mp4)
- **378** [Tuned mass section](https://usmanmahfooz.github.io/claude-3d-animator/#style-378) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/378.mp4)
- **379** [Segmented armour tailoring](https://usmanmahfooz.github.io/claude-3d-animator/#style-379) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/379.mp4)
- **380** [The green well](https://usmanmahfooz.github.io/claude-3d-animator/#style-380) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/380.mp4)
- **381** [Negative tailoring](https://usmanmahfooz.github.io/claude-3d-animator/#style-381) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/381.mp4)
- **382** [Futurism](https://usmanmahfooz.github.io/claude-3d-animator/#style-382) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/382.mp4)
- **383** [Extraction dusk](https://usmanmahfooz.github.io/claude-3d-animator/#style-383) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/383.mp4)
- **384** [Replacement animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-384) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/384.mp4)
- **385** [Stroboscopic whirl](https://usmanmahfooz.github.io/claude-3d-animator/#style-385) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/385.mp4)
- **386** [Banded pole graphics](https://usmanmahfooz.github.io/claude-3d-animator/#style-386) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/386.mp4)
- **387** [The bark remembers fire](https://usmanmahfooz.github.io/claude-3d-animator/#style-387) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/387.mp4)
- **388** [Dry cavities in motion](https://usmanmahfooz.github.io/claude-3d-animator/#style-388) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/388.mp4)
- **389** [Northern Renaissance](https://usmanmahfooz.github.io/claude-3d-animator/#style-389) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/389.mp4)
- **390** [Blister mosaic](https://usmanmahfooz.github.io/claude-3d-animator/#style-390) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/390.mp4)
- **391** [Ghanaian kente weaving](https://usmanmahfooz.github.io/claude-3d-animator/#style-391) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/391.mp4)
- **392** [Queue architecture](https://usmanmahfooz.github.io/claude-3d-animator/#style-392) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/392.mp4)
- **393** [Translucent candy electronics](https://usmanmahfooz.github.io/claude-3d-animator/#style-393) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/393.mp4)
- **394** [Cold fire in the bow wave](https://usmanmahfooz.github.io/claude-3d-animator/#style-394) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/394.mp4)
- **395** [Nested removals](https://usmanmahfooz.github.io/claude-3d-animator/#style-395) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/395.mp4)
- **396** [Dutch Golden Age still life](https://usmanmahfooz.github.io/claude-3d-animator/#style-396) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/396.mp4)
- **397** [Butter strata](https://usmanmahfooz.github.io/claude-3d-animator/#style-397) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/397.mp4)
- **398** [Chulucanas pottery](https://usmanmahfooz.github.io/claude-3d-animator/#style-398) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/398.mp4)
- **399** [Braided sorting machine](https://usmanmahfooz.github.io/claude-3d-animator/#style-399) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/399.mp4)
- **400** [Coaxial precision controls](https://usmanmahfooz.github.io/claude-3d-animator/#style-400) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/400.mp4)

</details>

<details>
<summary><b>Styles 401 to 450 (50 animations)</b></summary>

- **401** [Sand wings](https://usmanmahfooz.github.io/claude-3d-animator/#style-401) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/401.mp4)
- **402** [Landscapes inside jaws](https://usmanmahfooz.github.io/claude-3d-animator/#style-402) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/402.mp4)
- **403** [Pre-Raphaelite](https://usmanmahfooz.github.io/claude-3d-animator/#style-403) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/403.mp4)
- **404** [Cloud in broth](https://usmanmahfooz.github.io/claude-3d-animator/#style-404) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/404.mp4)
- **405** [Hawaiian quilting](https://usmanmahfooz.github.io/claude-3d-animator/#style-405) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/405.mp4)
- **406** [Gravity histogram](https://usmanmahfooz.github.io/claude-3d-animator/#style-406) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/406.mp4)
- **407** [Soft key monolith](https://usmanmahfooz.github.io/claude-3d-animator/#style-407) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/407.mp4)
- **408** [Baleen waterfalls](https://usmanmahfooz.github.io/claude-3d-animator/#style-408) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/408.mp4)
- **409** [Recursive floodwater](https://usmanmahfooz.github.io/claude-3d-animator/#style-409) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/409.mp4)
- **410** [Symbolism](https://usmanmahfooz.github.io/claude-3d-animator/#style-410) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/410.mp4)
- **411** [Kitchen thunder](https://usmanmahfooz.github.io/claude-3d-animator/#style-411) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/411.mp4)
- **412** [Brazilian golden grass weaving](https://usmanmahfooz.github.io/claude-3d-animator/#style-412) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/412.mp4)
- **413** [Sightline auditorium](https://usmanmahfooz.github.io/claude-3d-animator/#style-413) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/413.mp4)
- **414** [Flush black glass](https://usmanmahfooz.github.io/claude-3d-animator/#style-414) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/414.mp4)
- **415** [Sky cut from duckweed](https://usmanmahfooz.github.io/claude-3d-animator/#style-415) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/415.mp4)
- **416** [Palm-sized stage recursion](https://usmanmahfooz.github.io/claude-3d-animator/#style-416) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/416.mp4)
- **417** [Subtractive shadow printing](https://usmanmahfooz.github.io/claude-3d-animator/#style-417) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/417.mp4)
- **418** [Camera obscura](https://usmanmahfooz.github.io/claude-3d-animator/#style-418) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/418.mp4)
- **419** [Needle-felt stop motion](https://usmanmahfooz.github.io/claude-3d-animator/#style-419) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/419.mp4)
- **420** [Stylus topography](https://usmanmahfooz.github.io/claude-3d-animator/#style-420) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/420.mp4)
- **421** [Culinary colour sections](https://usmanmahfooz.github.io/claude-3d-animator/#style-421) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/421.mp4)
- **422** [Sidewinder calligraphy](https://usmanmahfooz.github.io/claude-3d-animator/#style-422) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/422.mp4)
- **423** [Wrinkle transfer](https://usmanmahfooz.github.io/claude-3d-animator/#style-423) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/423.mp4)
- **424** [Cut light portraiture](https://usmanmahfooz.github.io/claude-3d-animator/#style-424) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/424.mp4)
- **425** [1980s music video](https://usmanmahfooz.github.io/claude-3d-animator/#style-425) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/425.mp4)
- **426** [Dimensional paper animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-426) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/426.mp4)
- **427** [Dark-field suspension](https://usmanmahfooz.github.io/claude-3d-animator/#style-427) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/427.mp4)
- **428** [Radial breakfast layout](https://usmanmahfooz.github.io/claude-3d-animator/#style-428) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/428.mp4)
- **429** [Running on holes](https://usmanmahfooz.github.io/claude-3d-animator/#style-429) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/429.mp4)
- **430** [A skyline with a bite](https://usmanmahfooz.github.io/claude-3d-animator/#style-430) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/430.mp4)
- **431** [Reflected colour painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-431) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/431.mp4)
- **432** [Natural-light social documentary](https://usmanmahfooz.github.io/claude-3d-animator/#style-432) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/432.mp4)
- **433** [1930s rubber hose animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-433) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/433.mp4)
- **434** [Selective photobleaching](https://usmanmahfooz.github.io/claude-3d-animator/#style-434) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/434.mp4)
- **435** [Suspended noodle calligraphy](https://usmanmahfooz.github.io/claude-3d-animator/#style-435) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/435.mp4)
- **436** [A carpet against the grain](https://usmanmahfooz.github.io/claude-3d-animator/#style-436) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/436.mp4)
- **437** [Sympathetic embroidery](https://usmanmahfooz.github.io/claude-3d-animator/#style-437) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/437.mp4)
- **438** [Expanding penumbra wash](https://usmanmahfooz.github.io/claude-3d-animator/#style-438) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/438.mp4)
- **439** [German Expressionist cinema](https://usmanmahfooz.github.io/claude-3d-animator/#style-439) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/439.mp4)
- **440** [Sand animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-440) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/440.mp4)
- **441** [Stacked focal relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-441) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/441.mp4)
- **442** [Staggered shear in pastry](https://usmanmahfooz.github.io/claude-3d-animator/#style-442) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/442.mp4)
- **443** [Cliff chalk](https://usmanmahfooz.github.io/claude-3d-animator/#style-443) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/443.mp4)
- **444** [Paired armour](https://usmanmahfooz.github.io/claude-3d-animator/#style-444) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/444.mp4)
- **445** [Expressionism](https://usmanmahfooz.github.io/claude-3d-animator/#style-445) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/445.mp4)
- **446** [Laminated impact](https://usmanmahfooz.github.io/claude-3d-animator/#style-446) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/446.mp4)
- **447** [Parabolic mirror cabinet](https://usmanmahfooz.github.io/claude-3d-animator/#style-447) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/447.mp4)
- **448** [Capillary staircase](https://usmanmahfooz.github.io/claude-3d-animator/#style-448) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/448.mp4)
- **449** [Editorial halftone](https://usmanmahfooz.github.io/claude-3d-animator/#style-449) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/449.mp4)
- **450** [A lake keeps the stars](https://usmanmahfooz.github.io/claude-3d-animator/#style-450) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/450.mp4)

</details>

<details>
<summary><b>Styles 451 to 500 (50 animations)</b></summary>

- **451** [An auditorium of muscle](https://usmanmahfooz.github.io/claude-3d-animator/#style-451) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/451.mp4)
- **452** [Abstract Expressionism](https://usmanmahfooz.github.io/claude-3d-animator/#style-452) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/452.mp4)
- **453** [Peeling picture house](https://usmanmahfooz.github.io/claude-3d-animator/#style-453) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/453.mp4)
- **454** [Two-way louvre carving](https://usmanmahfooz.github.io/claude-3d-animator/#style-454) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/454.mp4)
- **455** [Hydraulic jump relief](https://usmanmahfooz.github.io/claude-3d-animator/#style-455) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/455.mp4)
- **456** [Pop Art](https://usmanmahfooz.github.io/claude-3d-animator/#style-456) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/456.mp4)
- **457** [Eyes along the flood line](https://usmanmahfooz.github.io/claude-3d-animator/#style-457) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/457.mp4)
- **458** [Sleepy masonry](https://usmanmahfooz.github.io/claude-3d-animator/#style-458) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/458.mp4)
- **459** [Suprematism](https://usmanmahfooz.github.io/claude-3d-animator/#style-459) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/459.mp4)
- **460** [Spalling pier](https://usmanmahfooz.github.io/claude-3d-animator/#style-460) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/460.mp4)
- **461** [False-depth peepshow](https://usmanmahfooz.github.io/claude-3d-animator/#style-461) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/461.mp4)
- **462** [Viscous rope coiling](https://usmanmahfooz.github.io/claude-3d-animator/#style-462) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/462.mp4)
- **463** [Op Art](https://usmanmahfooz.github.io/claude-3d-animator/#style-463) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/463.mp4)
- **464** [Night in the rotten log](https://usmanmahfooz.github.io/claude-3d-animator/#style-464) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/464.mp4)
- **465** [Watchful gantries](https://usmanmahfooz.github.io/claude-3d-animator/#style-465) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/465.mp4)
- **466** [Precisionism](https://usmanmahfooz.github.io/claude-3d-animator/#style-466) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/466.mp4)
- **467** [Quick change](https://usmanmahfooz.github.io/claude-3d-animator/#style-467) · Textile · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/467.mp4)
- **468** [Hinged looking-glass chorus](https://usmanmahfooz.github.io/claude-3d-animator/#style-468) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/468.mp4)
- **469** [Soap-film saddle](https://usmanmahfooz.github.io/claude-3d-animator/#style-469) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/469.mp4)
- **470** [Risograph](https://usmanmahfooz.github.io/claude-3d-animator/#style-470) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/470.mp4)
- **471** [A fire crosses a grass sea](https://usmanmahfooz.github.io/claude-3d-animator/#style-471) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/471.mp4)
- **472** [Shivering colonnades](https://usmanmahfooz.github.io/claude-3d-animator/#style-472) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/472.mp4)
- **473** [Chinese ink wash painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-473) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/473.mp4)
- **474** [Wet-plate collodion portraiture](https://usmanmahfooz.github.io/claude-3d-animator/#style-474) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/474.mp4)
- **475** [Hand-inked cel animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-475) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/475.mp4)
- **476** [Structured-light repair](https://usmanmahfooz.github.io/claude-3d-animator/#style-476) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/476.mp4)
- **477** [Stadium seat choreography](https://usmanmahfooz.github.io/claude-3d-animator/#style-477) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/477.mp4)
- **478** [Frozen plumes](https://usmanmahfooz.github.io/claude-3d-animator/#style-478) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/478.mp4)
- **479** [Flour silhouettes](https://usmanmahfooz.github.io/claude-3d-animator/#style-479) · Surrealism · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/479.mp4)
- **480** [Persian miniature painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-480) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/480.mp4)
- **481** [Analogue video art](https://usmanmahfooz.github.io/claude-3d-animator/#style-481) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/481.mp4)
- **482** [Feature CGI with squash and stretch](https://usmanmahfooz.github.io/claude-3d-animator/#style-482) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/482.mp4)
- **483** [Event camera chase](https://usmanmahfooz.github.io/claude-3d-animator/#style-483) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/483.mp4)
- **484** [Peeling blacklight tape](https://usmanmahfooz.github.io/claude-3d-animator/#style-484) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/484.mp4)
- **485** [Tide marks above the desert](https://usmanmahfooz.github.io/claude-3d-animator/#style-485) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/485.mp4)
- **486** [Invisible rain shelter](https://usmanmahfooz.github.io/claude-3d-animator/#style-486) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/486.mp4)
- **487** [Kalighat painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-487) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/487.mp4)
- **488** [Swing-lens panoramic photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-488) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/488.mp4)
- **489** [Cinematic anime](https://usmanmahfooz.github.io/claude-3d-animator/#style-489) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/489.mp4)
- **490** [Blind cane terrain](https://usmanmahfooz.github.io/claude-3d-animator/#style-490) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/490.mp4)
- **491** [Concert scrim architecture](https://usmanmahfooz.github.io/claude-3d-animator/#style-491) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/491.mp4)
- **492** [A migrating river](https://usmanmahfooz.github.io/claude-3d-animator/#style-492) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/492.mp4)
- **493** [Imprints in living grass](https://usmanmahfooz.github.io/claude-3d-animator/#style-493) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/493.mp4)
- **494** [Mexican muralism](https://usmanmahfooz.github.io/claude-3d-animator/#style-494) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/494.mp4)
- **495** [Photo booth portraiture](https://usmanmahfooz.github.io/claude-3d-animator/#style-495) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/495.mp4)
- **496** [Comic book animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-496) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/496.mp4)
- **497** [Binocular salvage](https://usmanmahfooz.github.io/claude-3d-animator/#style-497) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/497.mp4)
- **498** [Inflatable finish architecture](https://usmanmahfooz.github.io/claude-3d-animator/#style-498) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/498.mp4)
- **499** [A roof of scarlet](https://usmanmahfooz.github.io/claude-3d-animator/#style-499) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/499.mp4)
- **500** [Electrical contact drawing](https://usmanmahfooz.github.io/claude-3d-animator/#style-500) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/500.mp4)

</details>

<details>
<summary><b>Styles 501 to 550 (50 animations)</b></summary>

- **501** [Expressive feature animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-501) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/501.mp4)
- **502** [Minimalist character animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-502) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/502.mp4)
- **503** [Wet streets at night](https://usmanmahfooz.github.io/claude-3d-animator/#style-503) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/503.mp4)
- **504** [High-key black-and-white photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-504) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/504.mp4)
- **505** [Reflections in a train window](https://usmanmahfooz.github.io/claude-3d-animator/#style-505) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/505.mp4)
- **506** [White seamless packshot](https://usmanmahfooz.github.io/claude-3d-animator/#style-506) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/506.mp4)
- **507** [Black-on-black rim lighting](https://usmanmahfooz.github.io/claude-3d-animator/#style-507) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/507.mp4)
- **508** [Tone-on-tone studio colour](https://usmanmahfooz.github.io/claude-3d-animator/#style-508) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/508.mp4)
- **509** [Two-tone graphic silhouettes](https://usmanmahfooz.github.io/claude-3d-animator/#style-509) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/509.mp4)
- **510** [Digital rain](https://usmanmahfooz.github.io/claude-3d-animator/#style-510) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/510.mp4)
- **511** [Black ink stippling](https://usmanmahfooz.github.io/claude-3d-animator/#style-511) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/511.mp4)
- **512** [LiDAR point cloud](https://usmanmahfooz.github.io/claude-3d-animator/#style-512) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/512.mp4)
- **513** [Volumetric LED sculpture](https://usmanmahfooz.github.io/claude-3d-animator/#style-513) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/513.mp4)
- **514** [Pierced modernist sculpture](https://usmanmahfooz.github.io/claude-3d-animator/#style-514) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/514.mp4)
- **515** [Colour Field soak-stain](https://usmanmahfooz.github.io/claude-3d-animator/#style-515) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/515.mp4)
- **516** [Japanese gyotaku fish printing](https://usmanmahfooz.github.io/claude-3d-animator/#style-516) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/516.mp4)
- **517** [Sachplakat object poster](https://usmanmahfooz.github.io/claude-3d-animator/#style-517) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/517.mp4)
- **518** [Groomed fur in feature animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-518) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/518.mp4)
- **519** [Golden age animal cel animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-519) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/519.mp4)
- **520** [Layered plumage in feature animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-520) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/520.mp4)
- **521** [Variable-width kinetic typography](https://usmanmahfooz.github.io/claude-3d-animator/#style-521) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/521.mp4)
- **522** [Didone fashion masthead](https://usmanmahfooz.github.io/claude-3d-animator/#style-522) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/522.mp4)
- **523** [Y2K liquid chrome lettering](https://usmanmahfooz.github.io/claude-3d-animator/#style-523) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/523.mp4)
- **524** [Hand-bent neon script](https://usmanmahfooz.github.io/claude-3d-animator/#style-524) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/524.mp4)
- **525** [Hidden-line instruction drawing](https://usmanmahfooz.github.io/claude-3d-animator/#style-525) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/525.mp4)
- **526** [Engineering blueprint](https://usmanmahfooz.github.io/claude-3d-animator/#style-526) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/526.mp4)
- **527** [Isometric architectural cutaway](https://usmanmahfooz.github.io/claude-3d-animator/#style-527) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/527.mp4)
- **528** [Functionalist industrial design](https://usmanmahfooz.github.io/claude-3d-animator/#style-528) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/528.mp4)
- **529** [Kinetic action anime](https://usmanmahfooz.github.io/claude-3d-animator/#style-529) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/529.mp4)
- **530** [Retro mecha anime](https://usmanmahfooz.github.io/claude-3d-animator/#style-530) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/530.mp4)
- **531** [Romantic fairy-tale CGI](https://usmanmahfooz.github.io/claude-3d-animator/#style-531) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/531.mp4)
- **532** [Gothic stop-motion puppetry](https://usmanmahfooz.github.io/claude-3d-animator/#style-532) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/532.mp4)
- **533** [Colour ASCII art](https://usmanmahfooz.github.io/claude-3d-animator/#style-533) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/533.mp4)
- **534** [One-bit ordered dithering](https://usmanmahfooz.github.io/claude-3d-animator/#style-534) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/534.mp4)
- **535** [Isometric pixel art](https://usmanmahfooz.github.io/claude-3d-animator/#style-535) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/535.mp4)
- **536** [Hidden-line wireframe](https://usmanmahfooz.github.io/claude-3d-animator/#style-536) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/536.mp4)
- **537** [Soft 3D app icon](https://usmanmahfooz.github.io/claude-3d-animator/#style-537) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/537.mp4)
- **538** [Frosted glass interface](https://usmanmahfooz.github.io/claude-3d-animator/#style-538) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/538.mp4)
- **539** [Mesh gradient abstraction](https://usmanmahfooz.github.io/claude-3d-animator/#style-539) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/539.mp4)
- **540** [Responsive modular layout](https://usmanmahfooz.github.io/claude-3d-animator/#style-540) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/540.mp4)
- **541** [Botanical cyanotype](https://usmanmahfooz.github.io/claude-3d-animator/#style-541) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/541.mp4)
- **542** [Grisaille illusion painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-542) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/542.mp4)
- **543** [American Tonalism](https://usmanmahfooz.github.io/claude-3d-animator/#style-543) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/543.mp4)
- **544** [Bent wire portraiture](https://usmanmahfooz.github.io/claude-3d-animator/#style-544) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/544.mp4)
- **545** [Tidal land art](https://usmanmahfooz.github.io/claude-3d-animator/#style-545) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/545.mp4)
- **546** [Sculpted cartoon caricature](https://usmanmahfooz.github.io/claude-3d-animator/#style-546) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/546.mp4)
- **547** [Anthropomorphic feature comedy](https://usmanmahfooz.github.io/claude-3d-animator/#style-547) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/547.mp4)
- **548** [Luminous elemental animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-548) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/548.mp4)
- **549** [Mechanical pantomime](https://usmanmahfooz.github.io/claude-3d-animator/#style-549) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/549.mp4)
- **550** [Painterly dramatic animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-550) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/550.mp4)

</details>

<details>
<summary><b>Styles 551 to 600 (50 animations)</b></summary>

- **551** [Early ray-traced CGI](https://usmanmahfooz.github.io/claude-3d-animator/#style-551) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/551.mp4)
- **552** [Synthwave](https://usmanmahfooz.github.io/claude-3d-animator/#style-552) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/552.mp4)
- **553** [Digital glitch](https://usmanmahfooz.github.io/claude-3d-animator/#style-553) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/553.mp4)
- **554** [Lorenz strange attractor](https://usmanmahfooz.github.io/claude-3d-animator/#style-554) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/554.mp4)
- **555** [Circuit board macro](https://usmanmahfooz.github.io/claude-3d-animator/#style-555) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/555.mp4)
- **556** [Knolling](https://usmanmahfooz.github.io/claude-3d-animator/#style-556) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/556.mp4)
- **557** [Editorial duotone](https://usmanmahfooz.github.io/claude-3d-animator/#style-557) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/557.mp4)
- **558** [Split-screen match cut](https://usmanmahfooz.github.io/claude-3d-animator/#style-558) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/558.mp4)
- **559** [Gatefold magazine cover](https://usmanmahfooz.github.io/claude-3d-animator/#style-559) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/559.mp4)
- **560** [Sports broadcast opener](https://usmanmahfooz.github.io/claude-3d-animator/#style-560) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/560.mp4)
- **561** [Micro-CT slice stack](https://usmanmahfooz.github.io/claude-3d-animator/#style-561) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/561.mp4)
- **562** [Doppler velocity radar](https://usmanmahfooz.github.io/claude-3d-animator/#style-562) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/562.mp4)
- **563** [Force-directed network](https://usmanmahfooz.github.io/claude-3d-animator/#style-563) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/563.mp4)
- **564** [Global flow map](https://usmanmahfooz.github.io/claude-3d-animator/#style-564) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/564.mp4)
- **565** [Spectral waterfall](https://usmanmahfooz.github.io/claude-3d-animator/#style-565) · Science · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/565.mp4)
- **566** [Low-pressure sodium night](https://usmanmahfooz.github.io/claude-3d-animator/#style-566) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/566.mp4)
- **567** [Epic moonlit silhouette](https://usmanmahfooz.github.io/claude-3d-animator/#style-567) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/567.mp4)
- **568** [Single practical lighting](https://usmanmahfooz.github.io/claude-3d-animator/#style-568) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/568.mp4)
- **569** [Searchlight in sea fog](https://usmanmahfooz.github.io/claude-3d-animator/#style-569) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/569.mp4)
- **570** [Long-lens aerial perspective](https://usmanmahfooz.github.io/claude-3d-animator/#style-570) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/570.mp4)
- **571** [Pushed black-and-white 35 mm](https://usmanmahfooz.github.io/claude-3d-animator/#style-571) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/571.mp4)
- **572** [Reflected infrared photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-572) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/572.mp4)
- **573** [Tungsten-balanced colour negative](https://usmanmahfooz.github.io/claude-3d-animator/#style-573) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/573.mp4)
- **574** [Bleach bypass print](https://usmanmahfooz.github.io/claude-3d-animator/#style-574) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/574.mp4)
- **575** [Super 8 daylight reversal](https://usmanmahfooz.github.io/claude-3d-animator/#style-575) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/575.mp4)
- **576** [Reduction linocut](https://usmanmahfooz.github.io/claude-3d-animator/#style-576) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/576.mp4)
- **577** [Sculptural encaustic painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-577) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/577.mp4)
- **578** [Haitian cut iron sculpture](https://usmanmahfooz.github.io/claude-3d-animator/#style-578) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/578.mp4)
- **579** [Historiated initial](https://usmanmahfooz.github.io/claude-3d-animator/#style-579) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/579.mp4)
- **580** [Polish theatre poster](https://usmanmahfooz.github.io/claude-3d-animator/#style-580) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/580.mp4)
- **581** [Rotating polariser](https://usmanmahfooz.github.io/claude-3d-animator/#style-581) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/581.mp4)
- **582** [Anamorphic focus pull](https://usmanmahfooz.github.io/claude-3d-animator/#style-582) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/582.mp4)
- **583** [Vertigo dolly zoom](https://usmanmahfooz.github.io/claude-3d-animator/#style-583) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/583.mp4)
- **584** [Rear-curtain flash](https://usmanmahfooz.github.io/claude-3d-animator/#style-584) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/584.mp4)
- **585** [Petzval portrait](https://usmanmahfooz.github.io/claude-3d-animator/#style-585) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/585.mp4)
- **586** [Bright-field glass photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-586) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/586.mp4)
- **587** [Cloud tank effects photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-587) · Atmosphere · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/587.mp4)
- **588** [Hard sunlight still life](https://usmanmahfooz.github.io/claude-3d-animator/#style-588) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/588.mp4)
- **589** [Dappled daylight](https://usmanmahfooz.github.io/claude-3d-animator/#style-589) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/589.mp4)
- **590** [Split lighting with colour gels](https://usmanmahfooz.github.io/claude-3d-animator/#style-590) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/590.mp4)
- **591** [Mid-century limited animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-591) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/591.mp4)
- **592** [Chibi anime](https://usmanmahfooz.github.io/claude-3d-animator/#style-592) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/592.mp4)
- **593** [Anime background painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-593) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/593.mp4)
- **594** [Newspaper comic strip](https://usmanmahfooz.github.io/claude-3d-animator/#style-594) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/594.mp4)
- **595** [Preschool playdough animation](https://usmanmahfooz.github.io/claude-3d-animator/#style-595) · Puppetry · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/595.mp4)
- **596** [Japanese minimalism](https://usmanmahfooz.github.io/claude-3d-animator/#style-596) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/596.mp4)
- **597** [Scandinavian interior design](https://usmanmahfooz.github.io/claude-3d-animator/#style-597) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/597.mp4)
- **598** [Memphis Milano](https://usmanmahfooz.github.io/claude-3d-animator/#style-598) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/598.mp4)
- **599** [Googie roadside architecture](https://usmanmahfooz.github.io/claude-3d-animator/#style-599) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/599.mp4)
- **600** [White architectural model photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-600) · Architecture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/600.mp4)

</details>

<details>
<summary><b>Styles 601 to 630 (30 animations)</b></summary>

- **601** [Low-poly landscape](https://usmanmahfooz.github.io/claude-3d-animator/#style-601) · Nature · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/601.mp4)
- **602** [Early home-console 3D](https://usmanmahfooz.github.io/claude-3d-animator/#style-602) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/602.mp4)
- **603** [Grey clay render](https://usmanmahfooz.github.io/claude-3d-animator/#style-603) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/603.mp4)
- **604** [Lenticular 3D print](https://usmanmahfooz.github.io/claude-3d-animator/#style-604) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/604.mp4)
- **605** [Glossy eco-futurism](https://usmanmahfooz.github.io/claude-3d-animator/#style-605) · Optics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/605.mp4)
- **606** [Gond animal painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-606) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/606.mp4)
- **607** [İznik underglaze ceramics](https://usmanmahfooz.github.io/claude-3d-animator/#style-607) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/607.mp4)
- **608** [Tingatinga enamel painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-608) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/608.mp4)
- **609** [Ayacucho retablo](https://usmanmahfooz.github.io/claude-3d-animator/#style-609) · Sculpture · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/609.mp4)
- **610** [Byzantine icon painting](https://usmanmahfooz.github.io/claude-3d-animator/#style-610) · Painting · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/610.mp4)
- **611** [Automotive strip lighting](https://usmanmahfooz.github.io/claude-3d-animator/#style-611) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/611.mp4)
- **612** [Tilt-shift time-lapse photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-612) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/612.mp4)
- **613** [Luxury watch photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-613) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/613.mp4)
- **614** [Backlit beverage photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-614) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/614.mp4)
- **615** [Aerial wildlife tracking](https://usmanmahfooz.github.io/claude-3d-animator/#style-615) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/615.mp4)
- **616** [Negative-space logo reveal](https://usmanmahfooz.github.io/claude-3d-animator/#style-616) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/616.mp4)
- **617** [Industrial design marker sketch](https://usmanmahfooz.github.io/claude-3d-animator/#style-617) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/617.mp4)
- **618** [Levitating food photography](https://usmanmahfooz.github.io/claude-3d-animator/#style-618) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/618.mp4)
- **619** [Schematic transit map](https://usmanmahfooz.github.io/claude-3d-animator/#style-619) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/619.mp4)
- **620** [Folding carton mock-up](https://usmanmahfooz.github.io/claude-3d-animator/#style-620) · Paper · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/620.mp4)
- **621** [Editorial double exposure](https://usmanmahfooz.github.io/claude-3d-animator/#style-621) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/621.mp4)
- **622** [Product colourway lineup](https://usmanmahfooz.github.io/claude-3d-animator/#style-622) · Cinematography · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/622.mp4)
- **623** [Gold foil stationery](https://usmanmahfooz.github.io/claude-3d-animator/#style-623) · Print · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/623.mp4)
- **624** [Isotype pictorial statistics](https://usmanmahfooz.github.io/claude-3d-animator/#style-624) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/624.mp4)
- **625** [Inflatable typography](https://usmanmahfooz.github.io/claude-3d-animator/#style-625) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/625.mp4)
- **626** [Neumorphic controls](https://usmanmahfooz.github.io/claude-3d-animator/#style-626) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/626.mp4)
- **627** [Turned wooden toys](https://usmanmahfooz.github.io/claude-3d-animator/#style-627) · Materials · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/627.mp4)
- **628** [Long-shadow graphics](https://usmanmahfooz.github.io/claude-3d-animator/#style-628) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/628.mp4)
- **629** [Wayfinding pictograms](https://usmanmahfooz.github.io/claude-3d-animator/#style-629) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/629.mp4)
- **630** [Liquid motion graphics](https://usmanmahfooz.github.io/claude-3d-animator/#style-630) · Graphics · [Play MP4](https://usmanmahfooz.github.io/claude-3d-animator/animated-previews/hd/630.mp4)

</details>

The [built-in library](docs/built-in-styles.md) remains available for offline examples. See the [Core API](3d-animator/references/styles.md) and [Library guide](3d-animator/references/library.md) for those editable scenes.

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
| Built-in library look | renders a built-in look numbered 17 to 30, then swaps in your subject; these IDs are separate from Style Atlas | `scripts/library.sh` |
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
