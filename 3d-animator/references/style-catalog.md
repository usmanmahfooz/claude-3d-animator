# Extended C++ style catalog

The 30 built-in looks remain unchanged. This extension adds the complete **630 numbered styles** from [PeterGPT's cpp-3d-styles](https://github.com/petergpt/cpp-3d-styles), including the recipes and 16 optional alternate-subject builds. Several overlap with the built-in library; these are not 660 unique looks. Upstream numbering is separate.

- [Browse all 630 entries](../styles-catalog/CATALOG.md) or [watch the original upstream gallery](https://cpp-3d-styles.petergostev.chatgpt.site/).
- All original recipe data ships in `styles-catalog/recipes.json.gz`. Python reads it offline without extra libraries.
- Install the upstream source and reference stills once, then extract individual editable projects. The source is pinned to [21d98c1](https://github.com/petergpt/cpp-3d-styles/tree/21d98c164488e72c8a36d21b4824247d39ea9118) for reproducibility. No video, audio, release media, or longer film files are copied.
- PeterGPT and contributors retain credit and their [MIT license](../styles-catalog/LICENSE). Extracted projects receive the license too.

From the `3d-animator/` folder (Python 3 and Git; Clang++ with C++20 support, Bash and FFmpeg for renders):

```bash
python3 scripts/style_catalog.py list
python3 scripts/style_catalog.py find neon rain reflections
python3 scripts/style_catalog.py show 503
python3 scripts/style_catalog.py code 503
python3 scripts/style_catalog.py install       # optional; network access & ~55 MB checkout + Git objects
python3 scripts/style_catalog.py extract 503 ./study-503
cd study-503
bash run.sh --help
bash run.sh --preview 76
bash run.sh                                  # render the selected reference study
```

The first four commands work with only Python and the bundled data. A source install is needed for extraction; thereafter the source cache works offline. `--cache PATH` (before the subcommand) selects another cache location. The install writes only into a new cache folder and validates the pinned revision. Existing output directories are not overwritten. Use `extract ID OUTPUT --new-subject` for any recipe containing an `other` field.

## Use a style in a new film

1. Find two or three fitting looks or use a requested upstream ID.
2. Read its form, surface, optics and timing recipe, then choose a look.
3. Extract only the chosen build. Read the extracted README, recipe and C++ entry before making edits. The upstream renderer is separate from the built-in animator's engine; retain each source project's build instructions rather than mixing incompatible headers.
4. Adapt the scene, camera, motion, timing and visual identity to the user's own original project. Preview the hardest motion before a full render. The upstream studies usually use 144 frames at 24 fps; match the desired delivery format by changing the actual shot timing and renderer where needed.
5. Render, check frames and encode. Create new audio only if needed; do not reuse third-party audio or footage. Include the upstream license with the source.

The optional source library is not bundled as a second copy in this repository, and the 1.1 GB upstream media package is not required.
