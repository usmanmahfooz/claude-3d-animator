# Style library

Styles 1-16 are below. Styles 17-30 (cel shading, claymation, watercolour, pop-up paper, linocut, risograph,
pixel art, low-poly, mesh gradient, tilt-shift, wet streets, searchlight in fog, caustics, LiDAR) are complete
scenes in `library/`: see [library.md](library.md).

Every style below is working code in `examples/`. To use one, copy the example and keep the named functions.
Mix styles freely: most shots in a film use two or three of them at once.

| # | Style | What it looks like | Where it lives |
|---|-------|--------------------|----------------|
| 1 | **Golden blinds** | Dark room, warm sun cut into soft stripes by window blinds, falling across every object | `desk-film/film.cpp`: `blinds()`, `windowMask()`, `shade()` |
| 2 | **Flat "no skill" render** | Grey background, flat colours, no shadows: the deliberately plain "before" | `film.cpp`: `flatLook()`, `flatAlbedo()` |
| 3 | **Technical linework** | White paper, black edges from normals/depth/material: a flash to the wireframe | `film.cpp`: `wireAmt()` + wire pass in `frame()` |
| 4 | **Words written in light** | A line of code (or any text) projected onto a wall inside a light stripe | `film.cpp`: `S_LIGHT` branch of `shade()` |
| 5 | **Extruded 3D lettering** | Thick letters standing on the desk, lit and shadowed like props | `film.cpp`: `heightText()` + `gen_assets.py` masks |
| 6 | **Retro CRT terminal** | Bulged glass, scanlines, typed text with cursor and header bar | `film.cpp`: `screenEmit()`, `typed()`, `buildText()` |
| 7 | **Code wall + whip** | A tilted glowing panel of real source code scrolling, then a motion-blur whip | `film.cpp`: `panelEmit()`, whip blur in `frame()` |
| 8 | **Cine lens hero** | Close-up of a camera lens with knurled ring, rim light and a warm glint | `film.cpp`: `S_CAM` props + rim term |
| 9 | **Motion path arc** | The camera path drawn as a glowing curve through the set | `film.cpp`: `S_MOTION` cord |
| 10 | **Waveform skyline** | Audio bars rising in a row along the desk | `film.cpp`: `S_SOUND` bars |
| 11 | **Steam and haze** | Soft rising steam computed per pixel against depth | `film.cpp`: steam block in `frame()` |
| 12 | **Sunlit room, shallow focus** | Bright wall with leaf-dappled sun, wood desk, plant, laptop; background and foreground soft | `sunlit-room/room.cpp`: `dapple()`, DOF in `frame()` |
| 13 | **Screen in screen** | Any film mapped perspective-correct onto a laptop/monitor in another shot | `room.cpp corners` + `scripts/compose.sh` |
| 14 | **Dimensional paper map** | Real borders (Natural Earth) as extruded paper slabs that lift, recolour, split and flip | `paper-map/map.cpp`, `prep.py` |
| 15 | **Map labels that follow the camera** | Labels pinned to places while the 3D camera moves | `map.cpp anchors` -> overlay |
| 16 | **Film finish** | Filmic tone curve, bloom on highlights, vignette, fine grain, warm grade | end of `frame()` in each example |

## Picking a look

- **Product / tool / "how it works"**: 1 + 6 + 3 flashes, end on 5.
- **Before vs after**: 2 then cut hard to 1 (light sweeps in).
- **Explainer with places**: 14 + 15, photos in between.
- **Phone-friendly hook**: 12 + 13 (a screen inside a real-looking room), text overlay on top.
- **Credits / call to action**: 5 in the key light, a wireframe flash, hold 2 seconds.

## Shot vocabulary used in the examples

Push in to a detail on the word that names it. Low dolly along the desk for scale. Slow orbit for a reveal.
Hard cut + light sweep for transformation. Whip blur to change subject. Every move is eased
(`smooth`/`S`), with a little handheld drift (`n2` noise, a few millimetres).
