# Workflow, step by step

## 1. Script and voice

- Write short lines, one idea each. A 20-second Short is about 45-55 words.
- Generate the narration with a TTS you have rights to (for example Kokoro, Apache-2.0). Never clone a real
  person's voice without their consent.
- Trim each line, join them with small gaps (0.25-0.6 s, longer before a new chapter) and save `timing.json`.
- Get word times with Whisper (`word_timestamps=True`). Use them for cuts, captions and music accents.

## 2. Shot list

Write a table: start, end, what we see, camera move, which style. Put the cut times in one array in the C++
(`CUT[]` in `film.cpp`) and the same array in the overlay. Every shot gets a local 0..1 time (`SHT`) for its move.

## 3. Build and prove

- Copy the closest example. Change the set, then the light, then the camera, then the timing.
- `scripts/still.sh ./film W H 60 sheet.jpg t1 t2 ...` renders single frames. Look at them.
- Use `DBG=1 ./film frames N 1 W H` to see materials when something is missing.
- Check the hardest beat in motion with a short render of just that range.

## 4. Render

`scripts/render.sh ./film W H FRAMES 60 CHUNKS out.mp4`. Use about one chunk per CPU core.
Rough speed with 2x supersampling: 1152x720 ~ 6 s/frame/core; 1080x1920 simple room ~ 2 s.

## 5. Overlays, music, composite

- Render overlays (see `overlays.md`).
- `python scripts/score.py --dur 21.5 --vo vo.wav --accents 10.0,10.8,11.6,12.6 --lift 7.0 --land 16.2`
  Read the printed table: the music column should be 10-20 dB below the voice column in every second with speech.
- `scripts/compose.sh inner.mp4 room.mp4 "<corners>" mix.wav out/name hud.mov outer.mov`
  (`./room corners 1080 1920` prints the screen corners).

## 6. Review and deliver

- `scripts/review.sh out/name_web.mp4` -> read every contact sheet.
- Fix, re-render only the affected chunk or overlay, re-compose, re-check that moment.
- Keep earlier exports; new versions get new names (`_v2`, `_v3`).
- Deliver the web file and say what you checked. Ask the user to listen once.
