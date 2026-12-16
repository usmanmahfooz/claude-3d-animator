# Text, captions and motion graphics

Two kinds of text:

1. **In the world** (made in C++): extruded titles, terminal text, paper notes, words in light. They get the
   scene's light, shadow and blur for free.
2. **On top** (a transparent overlay): captions, chapter labels, counters, icons, handles. Rendered as ProRes 4444
   with alpha at the film's size and frame rate, then composited.

## Overlay with HyperFrames (HTML, what the examples use)

`examples/desk-film/overlays/hud` (on the laptop screen, 1152x720) and `overlays/outer` (the 9:16 frame).
Each page drives everything from one `update(t)` function on a paused GSAP timeline, so any frame renders
deterministically.

```bash
cd examples/desk-film/overlays/hud
mkdir -p assets/fonts && cp node_modules/gsap/dist/gsap.min.js assets/   # after: npm i gsap
# add your fonts to assets/fonts (Inter and Geist Mono are free, OFL)
npx hyperframes lint
npx hyperframes snapshot -o snaps --at 1.9,10.1,14.5        # check stills first
npx hyperframes render -q delivery -f 60 --format mov -o ../../hud.mov
```

The outer overlay also needs an emoji font at `assets/fonts/emoji.ttf` if the caption uses one
(Windows: copy `Segoe UI Emoji`; Linux/macOS: Noto Color Emoji).

## Overlay without HTML

For simple captions, `ffmpeg drawtext` is enough. Keep it to short lines, use a bold font, a soft shadow,
and place it away from the subject.

## Caption rules

- Captions follow the voice word by word; times come from Whisper word timestamps, shifted to the line start.
- Never cover the subject or another label. Check every overlay over the real render, not over black.
- Labels on a moving 3D camera: export projected screen positions from the C++ (`map anchors`) and read them in
  the overlay.
