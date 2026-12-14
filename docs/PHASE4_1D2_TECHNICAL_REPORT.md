# D2 laboratory engineering report

The operator launched D1 (134cdc19540b766c6af20978429e54d19b4e033d), saw E release the chains and the survivor stand in place, and requested simpler rescue and more challenge. Other D1 checks remain unconfirmed. The earlier C approval covers only HIGH/LOW and three floors on its own build.

## Changes and local checks

Each stage compiled the SFML-independent simulation with GCC 14.2 on Linux using C++17, -Wall -Wextra -Wpedantic -Werror. Cases were run directly using the CMake registration list. CMake and graphical Windows execution were unavailable locally.

| Stage | Evidence |
| --- | --- |
| A | 131/131. Replaced E assumptions with wall, contact, movement, pause, evacuation and restart assertions. Credit on overlap. The release lasts 0.4 s and recovery continues to 1 s. |
| B | 138/138. Lengthened the approach by 24 tiles. Two hounds, two rescues, five cells, one kit, four circuits, a sliding motor, a timed barrier and a one-way deck. Moved the ground hound two tiles right after a route probe showed insufficient landing time. |
| C | 148/148. Added shift dash and F pulse. The original strict comparison of floating-point dash distance was replaced by a 0.001 px tolerance around 67.5 px. |
| D | 150/150. Statistics, rescues across levels, no farming, wall occlusion and timer checks. Python validated all three production maps and synthesized eleven WAV files. Windows build and package evidence is tracked on draft PR #6. |

## Route and balance

The 104 by 32 laboratory preserves the 56 by 72 box, 32 px tiles and 1.17 camera zoom. From rest, each jump updates vertical velocity from -390 by 980/60 before moving. The first 23 upward displacements sum to about 74.37 px. The steps rise 64 px. No platform position or required object depends on RNG. The motor uses seed 4102 and stays between x=384 and 432. The shuttle spans 96 px and travels 64 px. It carries via actual displacement through horizontal tile resolution and only catches descending feet. It cannot push a player up into a ceiling. Vertical elevators remain future work.

The gate cycles through 120 inactive, 45 warning, 60 live and 15 cooling ticks. An 88 px crossing at 180 px/s takes under half a second. Damage protection remains one second. A kit is consumed even at full HP, with score capped by one collection. The campaign awards 500 per rescue, 50 per cell, 25 per kit and 1,000 per exit. Current-level restart discards the attempt including elapsed time. Completed levels are retained.

PhaseD2Tests uses only inputs after spawn. basic_route starts at zero energy, walks and jumps, finishing in 1,064 ticks. tactical_route starts at 50, uses F at x>=540 and Shift at x>=750, and finishes in 1,051 ticks. Both collect all five cells and the kit, rescue both units and exit for 2,275 points with zero damage. These are simulation ticks, not performance measurements. Phase4Tests separately checks the floors, camera, later levels, seven rescues, Victory and replay.

## Limits

F8 sight rectangles show the forward envelope before wall clipping. Abilities, detailed extraction and new machinery are laboratory-only. The later maps keep their older graphics and patrols. Their rescue is also automatic. Audio cues are synthesized sketches. Missing WAVs are skipped, but OpenAL is a required Windows runtime. No D2 screenshot, listening test, FPS measurement or graphical PASS is claimed. Follow PHASE4_1D2_WINDOWS_LAUNCH.txt before campaign expansion.
