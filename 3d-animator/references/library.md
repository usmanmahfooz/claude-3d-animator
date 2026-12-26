# Style library: styles 17-30

Fourteen complete scenes in `library/`, one folder per style. Each one builds on its own, renders a 6-second
reference shot and is meant to be adapted: keep the technique, swap in the user's subject and story.
These scenes are adapted from an MIT-licensed third-party C++ style library and trimmed to the selected take.
See the [original license](../engine/LICENSE_cpp-3d-styles.txt) and [source notice](source-notices.md).

## Render one

```bash
scripts/library.sh 27                         # 6 s clip, 1920x1080, CRF 15 -> 27-wet-streets.mp4
scripts/library.sh 23 still.png               # the recipe's poster frame
scripts/library.sh 28 fog.mp4 1280 720 48 72  # 3 s from frame 48 at 720p (fast preview)
```

Each program takes `take W H first count` and writes raw RGB24 frames to stdout. `library.sh` reads the take
letter and poster frame from `recipe.json`, compiles with `clang++` or `g++` (on Windows it adds
`engine/binstdout.h` so stdout is binary) and pipes the frames to ffmpeg. Most styles render a 1080p frame in
about a second; 27 (wet streets) takes about ten.

## Timing and format

- **24 fps clock.** These scenes count time in frames at 24 fps (144 frames = 6 s). Render them at 24 fps.
  For a 60 fps film, change the style's frame-to-time constant (`/24`, `143.f` or `/144`, search the folder)
  so `t` advances by 1/60 per frame, scale any cue written as a frame number (`f>96`) by 2.5, and render
  360 frames for 6 s. Check a frame sheet afterwards. Do not interpolate 24 to 60.
- **16:9 compositions.** Cameras are framed for 16:9, and rendering another aspect stretches some styles (23)
  or shows the edge of the set (28). For 9:16 Shorts, render 16:9 at 1920x1080 or larger and reframe: crop
  a moving 9:16 window, stack two shots, or map the clip onto a screen with `scripts/compose.sh` (style 13).
- **Recipe.** `recipe.json` holds the look's mechanism, risk, a check for review, and what to keep when adapting.
  Read `entry.start` and `entry.keep` before editing.

## The styles

| # | Style | What it looks like | Start editing at | Keep when adapting |
|---|-------|--------------------|------------------|--------------------|
| 17 | **Cel shading** | Flat bands of colour cut by window light, ink outlines, motion echoes | `d.hpp:403` `dShade`, `dFinish` | World-space window bars, three stepped tones |
| 18 | **Claymation** | Lumpy clay figures with finger marks; each push leaves a new pressed edge | `circus.hpp:254` `arm`, `slab`, `clown` | `slab` for clipped surfaces, local wax coordinates |
| 19 | **Watercolour storybook** | Pigment pools at the edges of each wash and catches on the paper grain | `a.hpp:280` `aShade`, `aFinish` | The two sampling distances in `aFinish`, white reserved for highlights |
| 20 | **Pop-up paper** | Cut-paper figures spring open on folds; pale cut cores flash at every edge | `fold.hpp:182` `farm::gore`, `farm::accordion` | Overlapping panels, pale edge strips |
| 21 | **Reduction linocut** | One carved block printed in passes: each colour removes more of the block | `block.hpp:15` `Plate::cut`, `carve` | A single plate that loses areas pass by pass |
| 22 | **Risograph** | Two grainy spot inks, slightly off register, mixing only where they overlap | `d.hpp:136` `Pose`, `jewel`, `run` | Two noisy ink layers, offset second depth lookup |
| 23 | **Isometric pixel art** | A tiny cutaway world on a 2:1 pixel grid with three-tone ramps and dark outlines | `main.cpp:101` `Lock::*` | Orthographic grid, one native resolution, crisp depth edges |
| 24 | **Low-poly landscape** | Big flat triangles, a few strong colours, mirrored in a faceted lake | `main.cpp:113` `Dawn::*` | Flat planes, same silhouettes in the reflection |
| 25 | **Mesh gradient** | One soft ribbon of merging colour pools twisting in white space | `main.cpp:23` `Ribbon::*` | Continuous colour field, soft light, slight edge thickness |
| 26 | **Tilt-shift miniature** | A real-looking street turned into a toy model by a tilted plane of focus | `village.hpp:230`, `theatre.hpp Film::lens` | Focus plane in world space |
| 27 | **Wet streets at night** | Rain-black asphalt pulling long streaks of neon and headlamp gold | `coach.hpp:46`, `main.cpp Night::*` | Matched shutter samples, light bound to the moving body |
| 28 | **Searchlight in fog** | A moving beam lights the air; anything crossing it casts a shadow through the fog | `main.cpp:11` `Flash::*` | One beam across several depths, a lit surface beyond the occluder |
| 29 | **Ripple caustics** | Bright arcs of light on a pool floor, moving with the waves above | `tank.hpp:172` `Tank::simulate`, `Tank::focus` | Run `focus` after `simulate` from the same wave slopes |
| 30 | **LiDAR point cloud** | A scene drawn as rows of glowing scan returns, with shadows where the scanner can't see | `main.cpp:63` `Sweep::lidar` | Separate camera and scanner poses, empty gaps kept empty |

## Which one for which video

- **Kids, storytelling, gentle brands**: 19 watercolour, 20 pop-up paper, 18 claymation.
- **Tech, AI, data, "how it works"**: 30 LiDAR, 23 pixel art, 25 mesh gradient as a background.
- **Cinematic hook or mood**: 27 wet streets, 28 searchlight in fog, 24 low-poly at sunrise.
- **Product and lifestyle**: 26 tilt-shift miniature, 29 caustics (water, drinks, summer), 22 risograph.
- **Gaming, action, anime-style**: 17 cel shading.
- **Posters, quotes, calm explainers**: 21 linocut, 22 risograph.

Pair them with styles 1-16: for example 3 (linework flash) into 30 (LiDAR) for a "scan" transition, or 13
(screen in screen) to put any library shot on the laptop in a vertical Short.

## Adapting a style to a new subject

1. Copy the folder (`cp -r library/27-wet-streets work/my-shot`) and keep the original untouched.
2. Read `recipe.json`: `entry.start` is where the subject is built, `entry.keep` is what makes the look.
3. Replace the subject geometry and the timing; leave the shading and finish functions alone at first.
4. Render a still (`library.sh my-shot still.png`), then a short clip, and run `recipe.check` on the frames.
5. Review with `scripts/review.sh` frame sheets before rendering the full film.
