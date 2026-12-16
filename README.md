# Claude 3D Animator

**Turn Claude into a 3D animator.** No Blender, no game engine: Claude writes the scene, the camera, the light,
the motion and the music in plain C++, renders every frame, and reviews the film before handing it to you.

[![Short made with this skill](docs/short.jpg)](https://www.youtube.com/@UsmanWith-Ai)

Made by **UsmanWithAi** · YouTube [@UsmanWith-Ai](https://www.youtube.com/@UsmanWith-Ai)

## What you get

- **A skill for Claude** (`3d-animator/`): the full pipeline from script to a reviewed MP4, written so Claude
  follows it step by step.
- **16 animation styles** as working code: golden blinds light, a flat "before" look, wireframe flashes, words
  written in light, extruded 3D lettering, a retro CRT terminal, a code wall with a whip pan, a cine lens hero shot,
  a glowing motion path, a waveform skyline, steam, a sunlit room with shallow focus, screen-in-screen, a
  dimensional paper map, labels that follow a 3D camera, and a film finish.
  See [the style library](3d-animator/references/styles.md).
- **Three complete example films** you can render tonight:
  - `desk-film`: the 21-second "No Blender. Just Claude" Short (15 shots).
  - `sunlit-room`: the bright desk with the laptop that the film plays on.
  - `paper-map`: a 3D paper-cut map of South Asia built from Natural Earth borders.
- **Scripts** to build, preview stills, render in parallel, composite, write music in code and review every frame.

![Six of the styles](docs/styles.jpg)

## Install

**Claude Code:** copy the `3d-animator` folder into `~/.claude/skills/` (or your project's `.claude/skills/`).

```bash
git clone https://github.com/<your-account>/claude-3d-animator
cp -r claude-3d-animator/3d-animator ~/.claude/skills/
```

**Claude.ai / Claude desktop:** zip the `3d-animator` folder and add it under *Settings → Capabilities → Skills*.

### Requirements

- A C++20 compiler (`g++` 11+ or `clang++`). Windows: WinLibs MinGW (`winget install BrechtSanders.WinLibs.POSIX.UCRT`).
- `ffmpeg`
- Python 3 with `numpy`, `soundfile`, `Pillow` (for music and text assets)
- Optional: Node 18+ and [HyperFrames](https://www.npmjs.com/package/hyperframes) for HTML motion-graphics overlays

## Use it

Ask Claude something like:

```text
Use the 3d-animator skill. Make a 20-second 9:16 Short about my coffee brand:
a dark kitchen, morning light through blinds, steam from the cup, the logo as
3D letters on the counter at the end. Suggest three styles and recommend one.
```

Claude will write the script, pick styles, build the scene, show you stills, render at 60 fps, add captions and
music, review every frame and give you the MP4 plus the editable C++.

### Render the example yourself

```bash
cd 3d-animator/examples/desk-film
python gen_assets.py
bash ../../scripts/build.sh film.cpp
bash ../../scripts/still.sh ./film 1152 720 60 sheet.jpg 0.8 11.0 17.5
bash ../../scripts/render.sh ./film 1152 720 1290 60 12 film.mp4
```

## Licence

MIT, see [LICENSE](LICENSE). The rendering engine is derived from
[cpp-3d-styles](https://github.com/petergpt/cpp-3d-styles) by petergpt (MIT; notice kept in
`3d-animator/engine/`). Map data from Natural Earth (public domain). Brand logos in the overlay example
belong to their owners and are only shown as an example.
