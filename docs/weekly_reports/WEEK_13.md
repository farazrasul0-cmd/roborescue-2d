# Week 13 — Single-mission prerequisite candidate

**Course week/date and student ID:** Not provided. This report records implementation evidence, not instructor approval.

## Objectives and completed work

Phase 4 prerequisite inspection found no Phase 3 implementation branch, PR or acceptance record. A new single-level laboratory mission candidate adds menu/instructions, one rescue target, a locked exit, a bounded enemy patrol, pause/resume, failure/restart and completion. The 64 × 23 Phase 2.1 mechanics map remains as regression data; the production candidate is a separate 48 × 23 map. Three sequential levels, sprites and parallax are not claimed.

## Technical implementation

`MissionSession` controls six states and runs `World::step` only while Playing. `TileMap` reads `R`, `X` and `M` markers. `World` records one-time rescues, pickup flags, patrol positions and completion. The exit unlocks after the rescue; hazards and enemy contact share the one-second damage interval. R restores the mission's initial HP/energy and all entities; M returns to a reset main menu. Fixed 1/60-second simulation and accepted collision dimensions/speeds remain unchanged. Game rendering uses original geometric shapes and bitmap text, with an explicit LOCKED/OPEN label.

## Accessibility and route

The map has a clear 32 px first step and raised platforms with sufficient room for the 56 × 72 px player. A movement-only deterministic route jumps near player-left x=120, 200, 355, 500, 700, 850, 1080 and 1170, collecting all three energy cells, rescuing the target and reaching the far-right exit without solid penetration. The route can take patrol/hazard damage but retains HP; the package guide explains manual navigation. It does not teleport the player.

## Verification and problems

Linux GCC 14.2.0 compiled the SFML-independent simulation with C++17 and `-Wall -Wextra -Wpedantic -Werror`. Direct invocation of the 60 previous cases plus 16 new cases passed 76/76 before Windows CI. The local environment lacks CMake and a Windows graphical desktop; the full SFML Debug/Release build and package audit must be verified in CI. A first route trigger at x=890 could not be reached because a step blocked the player at x=872; moving the jump trigger to x=850 produced a legitimate traversable route. No screenshot or performance measurement has been produced.

## Acceptance and limitations

P3-01–P3-18 are all NOT RUN for operator graphical acceptance. Phase 2.1 revised graphical checks are also still pending. The project does not have three levels, sprite animation, backgrounds, parallax, pursuit or moving platforms. The new mission is a prerequisite candidate; do not start Phase 4 before operator review. Next work, once accepted, is the Phase 4 three-level expansion and visual system.
