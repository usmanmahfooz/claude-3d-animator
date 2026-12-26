# Engine notes (`engine/stage.hpp`)

A small software rasteriser with a shadow map, derived from an MIT-licensed
third-party engine. See the [original license](../engine/LICENSE_cpp-3d-styles.txt)
and [source notice](source-notices.md). Keep the original notice when sharing code.

## Coordinates and camera

- `V` is a 3-vector. In these examples **Z is up**; pass `Z` as the camera up vector.
- `View(W, H, eye, focus, lens, Z)`: `lens` is focal length as a fraction of image width (1.0 = wide, 2.5 = tele).
- The floor is analytic: pixels that hit nothing and look down are shaded as the plane z = 0 with material 1.
- `Stage s(w, h, ss, t, look)`: `ss` is supersampling per axis (2 is a good default). Rasterise at `s.W x s.H`.

## Building geometry

- `s.grid(nu, nv, mat, fn)`: the workhorse. `fn(u, v)` returns `Point(pos, colour, u, v)`. Normals are automatic.
- `box`, `cylinder`, `lathe` (around local Y), `cord`/`tube` (a path with radius), `orb`/`egg`, `arc`.
- `Local l(s, pose(p, yaw, pitch, roll))` places everything inside the scope. With Z up, **turning on a desk is
  `roll`** (the third angle). `yaw` and `pitch` tilt things over.
- Materials are ints. `mat >= 100` does not cast shadows (use for emissive things, walls lit procedurally, glass).

## Pitfalls

- A triangle with any corner behind the camera is dropped whole. Big walls and long thin parts disappear when the
  camera is close. Build them as grids (`s.grid(48, 20, ...)`) or split them.
- Windows stdout must be binary: `_setmode(_fileno(stdout), _O_BINARY)` (already in the examples).
- If light vanishes, check what sits between the light and the scene (a wall behind the sun direction) and
  render with `DBG=1` to colour every surface by material.

## Shading pattern used in the examples

```cpp
float vis = ST->visibility(p + n * .002f);         // shadow map
float st  = blinds(p) * windowMask(p);             // procedural light shape
V c = albedo * (ambient + sun * max(0, dot(n, L)) * vis * st) + sun * spec * vis * st;
```

Return linear colour from the shader, then tone map at the end:
`1 - exp(-c * exposure)`, gamma 1/2.2, bloom from a blurred copy of the highlights, vignette, grain.

## Text inside the 3D world

- `gen_assets.py` writes `atlas.pgm` (monospace glyphs) and masks for extruded titles.
- `textAt(lines, u, v, cols, rows)` draws text on any surface from its uv (paper, screens, walls).
- `heightText(s, mask, frame, width, depth, ...)` builds standing extruded letters from a mask.
