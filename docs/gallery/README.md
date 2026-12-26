# Interactive style atlas

This browser-only gallery is served from `docs/index.html` using GitHub Pages. Select **Deploy from a branch**, **main**, **/docs** in the repository's Pages settings. No build workflow or backend is required.

- `catalog.json`: 630 searchable visual style recipes from the bundled pinned MIT-licensed catalog.
- `../atlas/`: existing static contact sheets used as responsive cropped reference thumbnails.
- `../animated-previews/manifest.json`: verified animation coverage and asset paths. The site loads the current manifest at runtime, so a new daily batch appears automatically when GitHub Pages republishes the docs folder.
- Current motion contact sheets use 416×348 pixels, two columns and two rows, with each 192×108 motion tile at (11,35), (213,35), (11,188) or (213,188). Preserve these dimensions or extend the gallery's `animationSpec` function when changing the layout. Each entry is counted once by its catalog ID. Existing individual GIF previews are also supported.

Search, filtering, local bookmarks and recipe copying happen entirely in the browser. No accounts, analytics, external JavaScript, media uploads, or user data collection are required.

The source recipes and reference materials are available under the included MIT [license](LICENSE). See the [pinned source and extraction guide](https://github.com/usmanmahfooz/claude-3d-animator/blob/main/3d-animator/references/style-catalog.md).

## Original motion artwork

The hero sculpture, Interwoven, is an original silent C++20 motion study, independent of the extended style library. Three braided ribbon strands sweep around a torus-knot spine, with differentiated surface normals, perspective-correct interpolation, depth buffering, studio lighting and a filmic tone curve. The selected works reel displays real catalog previews only while visible. It is a 5-second loop; the site plays the optimized MP4 inline and pauses when offscreen or when a visitor prefers reduced motion.

Render the artwork locally from this folder:

```bash
g++ -std=c++20 -O3 motion/kinetic.cpp -o kinetic
./kinetic 960 686 120 | ffmpeg -f rawvideo -pixel_format rgb24 -video_size 960x686 -framerate 24 -i - -an -c:v libx264 -crf 24 -pix_fmt yuv420p -movflags +faststart motion/kinetic.mp4
```

## Fast interactive atlas

The default view is an immersive, touch-enabled canvas with Globe, Bubbles and Drift layouts. It uses a single 1008×810 WebP texture for all 630 still thumbnails and a compact searchable index. There is no initial GIF, video or full-catalog download. Grid view loads optimized still sheets only for nearby cards; opening a style fetches a 30-recipe shard and a still image. Pressing Play loads that style's actual animated asset from the live manifest. The Studio view loads its cinematic hero and visible motion studies only after you enter it. The Pause and zoom controls, group filters, search, bookmarks, grid alternative and reduced-motion preference work on mobile and desktop.

Run `python3 docs/gallery/build_quick_assets.py` (requires Pillow) to rebuild the still texture, compact index, thumbnail sheets and recipe shards if the master `catalog.json` changes. Daily motion updates do not need to regenerate those assets; the dynamic manifest remains authoritative.
