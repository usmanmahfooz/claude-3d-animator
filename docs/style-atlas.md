# Visual style atlas

[Back to Claude 3D Animator](../README.md) · [Searchable index of all 630 styles](../3d-animator/styles-catalog/CATALOG.md) · [Installation and extraction guide](../3d-animator/references/style-catalog.md) · [Animated previews (515/630)](animated-previews/README.md)

All 630 numbered reference looks, presented as seven visual contact sheets. Open a sheet for its full-resolution image. Use the numeric ID to inspect the recipe and extract its complete C++ project. The 30 built-in styles use their own numbering.

| Styles | Visual sheet |
|---|---|
| 001–090 | [Open sheet](#001-090) |
| 091–180 | [Open sheet](#091-180) |
| 181–270 | [Open sheet](#181-270) |
| 271–360 | [Open sheet](#271-360) |
| 361–450 | [Open sheet](#361-450) |
| 451–540 | [Open sheet](#451-540) |
| 541–630 | [Open sheet](#541-630) |

## Use a look

```bash
cd 3d-animator
python3 scripts/style_catalog.py show 630
python3 scripts/style_catalog.py install
python3 scripts/style_catalog.py extract 630 ./study-630
```

Each contact sheet uses the original reference stills from the pinned upstream style library. See the [MIT license](atlas/LICENSE) and [source information](../3d-animator/references/style-catalog.md).

---

## 001-090

<details><summary>Expand styles 001–090</summary>

[<img src="atlas/001-090.webp" alt="90 visual reference styles, numbers 1 through 90" width="100%">](atlas/001-090.webp)

</details>

[Full-resolution sheet](atlas/001-090.webp) · [Back to index](#visual-style-atlas)

## 091-180

<details><summary>Expand styles 091–180</summary>

[<img src="atlas/091-180.webp" alt="90 visual reference styles, numbers 91 through 180" width="100%">](atlas/091-180.webp)

</details>

[Full-resolution sheet](atlas/091-180.webp) · [Back to index](#visual-style-atlas)

## 181-270

<details><summary>Expand styles 181–270</summary>

[<img src="atlas/181-270.webp" alt="90 visual reference styles, numbers 181 through 270" width="100%">](atlas/181-270.webp)

</details>

[Full-resolution sheet](atlas/181-270.webp) · [Back to index](#visual-style-atlas)

## 271-360

<details><summary>Expand styles 271–360</summary>

[<img src="atlas/271-360.webp" alt="90 visual reference styles, numbers 271 through 360" width="100%">](atlas/271-360.webp)

</details>

[Full-resolution sheet](atlas/271-360.webp) · [Back to index](#visual-style-atlas)

## 361-450

<details><summary>Expand styles 361–450</summary>

[<img src="atlas/361-450.webp" alt="90 visual reference styles, numbers 361 through 450" width="100%">](atlas/361-450.webp)

</details>

[Full-resolution sheet](atlas/361-450.webp) · [Back to index](#visual-style-atlas)

## 451-540

<details><summary>Expand styles 451–540</summary>

[<img src="atlas/451-540.webp" alt="90 visual reference styles, numbers 451 through 540" width="100%">](atlas/451-540.webp)

</details>

[Full-resolution sheet](atlas/451-540.webp) · [Back to index](#visual-style-atlas)

## 541-630

<details><summary>Expand styles 541–630</summary>

[<img src="atlas/541-630.webp" alt="90 visual reference styles, numbers 541 through 630" width="100%">](atlas/541-630.webp)

</details>

[Full-resolution sheet](atlas/541-630.webp) · [Back to index](#visual-style-atlas)

## Animated showcase

The two README GIFs are silent, three-second excerpts rendered from the same pinned editable C++ projects. They are not imported MP4 previews. The exact frame selections at 384 pixels wide are:

| Study | Start | Frames | Command after extraction |
|---|---:|---:|---|
| 503 | 42 | 72 | `bash run.sh --width 384 --start 42 --frames 72 --output showcase.mp4` |
| 630 | 44 | 72 | `bash run.sh --width 384 --start 44 --frames 72 --output showcase.mp4` |

The GIFs use 12 fps for compact README playback; the source studies run at 24 fps. See the [MIT notice](atlas/LICENSE).
