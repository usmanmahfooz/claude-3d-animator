# Interactive style atlas

This browser-only gallery is served from `docs/index.html` using GitHub Pages. Select **Deploy from a branch**, **main**, **/docs** in the repository's Pages settings. No build workflow or backend is required.

- `catalog.json`: 630 searchable visual style recipes from the bundled pinned MIT-licensed catalog.
- `../atlas/`: existing static contact sheets used as responsive cropped reference thumbnails.
- `../animated-previews/manifest.json`: verified animation coverage and asset paths. The site loads the current manifest at runtime, so a new daily batch appears automatically when GitHub Pages republishes the docs folder.
- Current motion contact sheets use 416×348 pixels, two columns and two rows, with each 192×108 motion tile at (11,35), (213,35), (11,188) or (213,188). Preserve these dimensions or extend the gallery's `animationSpec` function when changing the layout. Each entry is counted once by its catalog ID. Existing individual GIF previews are also supported.

Search, filtering, local bookmarks and recipe copying happen entirely in the browser. No accounts, analytics, external JavaScript, media uploads, or user data collection are required.

The source recipes and reference materials are available under the included MIT [license](LICENSE). See the [pinned source and extraction guide](https://github.com/usmanmahfooz/claude-3d-animator/blob/main/3d-animator/references/style-catalog.md).

## Original motion artwork

The hero sculpture is an original silent C++20 motion study, independent of the extended style library. The renderer uses a smooth swept torus knot, perspective-correct normals, a depth buffer, studio environment lighting and a filmic tone curve. It is a 5-second loop; the site plays the optimized MP4 inline and pauses when offscreen or when a visitor prefers reduced motion.

Render the artwork locally from this folder:

```bash
g++ -std=c++20 -O3 motion/studio.cpp -o studio
./studio 960 672 120 | ffmpeg -f rawvideo -pixel_format rgb24 -video_size 960x672 -framerate 24 -i - -an -c:v libx264 -crf 22 -pix_fmt yuv420p -movflags +faststart motion/studio.mp4
```
