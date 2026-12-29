# Moonchase
Reusable C++17 character animation. Start with README.md and .claude/skills/animate-lady/SKILL.md.
The original front face and vector layers are in Face.hpp and Layers.hpp. Profiles.hpp draws side and back views. Poses.jpeg is the reference. Use model_sheet.cpp for the three-view animation. Film.hpp selects the shot and movement, and main.cpp supplies the timeline and voice envelope.
Rebuild animate.exe, track.exe and sheet.exe after a C++ change. Keep Vivian.wav separate from Mix.wav so the music never drives the mouth. Render to fresh paths. The reference PNG is included for visual checks and is not required at runtime.

Edit contact timing and foot paths in Stride.hpp, hair dynamics in Silk.hpp and the robe in Profiles.hpp. Compile and run check.cpp after gait changes. Use render.py track Review.mp4 to inspect side motion against the ground.

Use the continuous Flow actions in Sequence.hpp for starts, acceleration, braking and stops. Use cruisewalk and cruiserun for matching loops. See the beginning of README.md for directions, commands, displacement CSVs and C++ examples. Tempo.hpp and Footsteps.hpp define the timing and foot contacts. Run check_flow.cpp and render the journey demo to review a change to the transitions.

For the matched running angles, use runfront, runrear, runleft and runright. The views action exports the landscape showcase. Read ../README.md from Source, edit RunViews.hpp and rebuild with ../Build.ps1.
