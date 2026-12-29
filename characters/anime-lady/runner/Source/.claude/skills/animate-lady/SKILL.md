---
name: animate-lady
description: Generate an original shot with this project's Lady.png character, an installed Qwen Vivian voice, reusable C++ actions and transparent video.
argument-hint: "[action] [dialogue or shot description]"
---
Use the request in $ARGUMENTS. Read README.md for the commands and supported actions. Work from the folder containing Film.hpp.

1. For spoken dialogue, render the requested text with vivian.py first, or use the voice file supplied with the request. Measure the recording with ffprobe before choosing movement and edit times. The Windows Qwen environment and voice script are listed in README.md. Preserve the existing audio stems and use a new output name.
2. Choose an action from Film.hpp. Use side, walk or run with --left for the opposite direction, and back, backwalk or backrun for the rear. Follow Poses.jpeg. Modify side and rear poses in Profiles.hpp, front arms in Actions.hpp or adjust gestures in Film.hpp if the requested shot needs it. Rebuild all three renderers with the commands in README.md after changing C++. For a new multi-shot performance, edit the story timing, update the mix and ensure the full audio fits.
3. Render with render.py, passing --voice for a custom spoken line and --left when requested. Use a small test first. Review first, middle, contact and last frames to check hair and fingertips, foot planting and the mouth. Then render at the requested size. Standalone MOV actions have alpha. Use --png for a transparent image sequence.
4. Check the export with ffprobe and report the path, duration, frame size, audio and any limitations. Keep the same face, hair, earrings, robe and embroidered hem unless asked to redesign them.

Edit contact timing and foot paths in Stride.hpp, hair dynamics in Silk.hpp and the robe in Profiles.hpp. Compile and run check.cpp after gait changes. Use render.py track Review.mp4 to inspect side motion against the ground.

Use the continuous Flow actions in Sequence.hpp for starts, acceleration, braking and stops. Use cruisewalk and cruiserun for matching loops. See the beginning of README.md for directions, commands, displacement CSVs and C++ examples. Tempo.hpp and Footsteps.hpp define the timing and foot contacts. Run check_flow.cpp and render the journey demo to review a change to the transitions.

For the matched running angles, use runfront, runrear, runleft and runright. The views action exports the landscape showcase. Read ../README.md from Source, edit RunViews.hpp and rebuild with ../Build.ps1.
