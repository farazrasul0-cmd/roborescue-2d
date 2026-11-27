# Week 12 — Phase 2 platform prototype

**Date:** 2026-11-26 (draft; official course week to confirm)  
**Student / ID:** Not provided  
**Build evidence commit:** `91443dc39f9b7b85cff4acda4c5f716a6c74f1eb` on Windows CI. Local GCC tests ran on the same source workspace before publication.

## 1. Objectives

Implement player gravity/jump, static tile collision, a wider laboratory test map, horizontal camera, hazards and energy values. Preserve Phase 1 movement behavior. Build and package a Windows prototype for human acceptance.

## 2. Implemented work

Added a 64 × 23 original text map, SFML-independent `TileMap`, two-dimensional `Player` movement, `World` state, camera clamping, geometric tile/hazard/pickup rendering, fixed HUD, failure overlay and R reset. The window uses an ASCII title. There is one test level, not a production level or completed rescue mission.

## 3. Physics equations and jump reach

At each fixed 1/60-second step, horizontal delta is `axis × 180 × dt`, where opposing inputs produce axis zero. Jump sets vertical velocity to -390 px/s on a new Space press only while grounded. Gravity adds `980 × dt` px/s to vertical velocity; fall speed is capped at 900 px/s. Vertical delta is `vy × dt`. Theoretical continuous maximum rise is `390²/(2×980) = 77.6 px`; same-height airtime is `2×390/980 = 0.796 s`, with 143.3 px horizontal travel at 180 px/s. Actual discrete steps differ slightly. The planned platforms 64 px above adjacent ground and 96 px ground gaps fit within this range. Deterministic tests reach the first elevated platform and traverse the map end to end using a reproducible jump sequence; a human graphical check remains pending.

## 4. Collision algorithm and limits

Move horizontally, inspect overlapped 32 px solid tiles and snap the player edge to the nearest blocking wall; clamp world x. Apply gravity and move vertically, snap to solid ceiling or floor, zero vertical velocity on contact, set grounded only for downward contact. Grounded is recalculated every step, so leaving a platform causes falling. AABB overlap uses exclusive right/bottom edges. The 900 px/s cap limits vertical advance to 15 px per fixed step, below tile width. This discrete algorithm is intended for static tiles and fixed steps; it does not support moving platforms or arbitrary large time steps.

## 5. Tile map structure and validation

`assets/maps/laboratory.txt` contains equal-width 32 px cells: `.` empty, `#` solid, `P` spawn, `!` hazard, `E` energy pickup. `X` and `R` are reserved Phase 3 markers with no current behavior. The loader rejects missing or empty files, blank/inconsistent rows, unsupported characters, missing/duplicate spawn, maps too small for the player and spawn placement inside solid or outside world geometry. The map file is copied relative to the executable by CMake and included in the Windows ZIP.

## 6. Camera, health and energy

Camera x is `clamp(playerCenter - viewportWidth/2, 0, max(0, worldWidth-viewportWidth))`; player physics retains world coordinates. HUD draws in screen coordinates and shows HP/ENERGY. Health starts at 3; hazard AABB contact removes one HP and starts one second of invulnerability. Falling below the map sets health to zero. At zero health simulation stops and a visible restart prompt appears. Energy starts at 50/100; cells award 25 up to 100 and disappear once collected. R clears input and resets player position/velocity, HP, energy, invulnerability and pickups; camera recomputes from player.

## 7. Automated verification

Linux GCC 14.2.0 with `-std=c++17 -Wall -Wextra -Wpedantic -Werror` compiled SFML-free simulation/tests. Direct invocation passed 46/46 cases: eight Phase 1 regressions and 38 Phase 2 map, physics, collision, gameplay and camera checks. The actual laboratory map loads; simulation checks reach the first elevated platform and traverse to the far side without failure. A full SFML/CMake build cannot run in this local Linux executor because CMake/SFML are absent. [Windows CI run 45824107184](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45824107184) at `91443dc` configured and built Debug/Release successfully, passed 46/46 CTest cases in each configuration, including the full-route test and uploaded [artifact 15118783453](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45824107184/artifacts/15118783453). The ZIP was downloaded and inspected: `roborescue.exe` (312,320 bytes), `assets/maps/laboratory.txt`, ten app-local VC runtime DLLs, launch guide, commit file, dependency audit and 15/15 matching SHA-256 checksums. It has not been launched interactively.

## 8. Graphical evidence / P2 acceptance

At the initial report date, P2-01 through P2-20 were **NOT RUN**. Subsequent operator-reported Windows 11 results for commit `179db79dc2f8ea8e45471c6b1ba8169f64f7b1b7` are recorded in the Phase 2.1 update below. No screenshot or FPS measurement was supplied. `docs/PHASE2_WINDOWS_LAUNCH.txt` lists the checks for an operator to run from the artifact. A compiled binary is not a gameplay pass.

## 9. Problems and solutions

An early map draft put a low ceiling over the spawn-to-first-platform approach, obstructing a 64 px rise. The ceiling was moved to a later section, and the first platform is verified reachable in the actual-map simulation test. The title uses ASCII to avoid the earlier Phase 1 title-bar encoding artifact. The reported background capture dimensions were not used to change the 1280 × 720 configured client size.

## 10. Limitations and next milestone

Static AABB collisions are not a general physics engine. The map has gaps leading to failure; a scripted end-to-end route and individual geometry cases have automated checks; alternate routes are unverified. The full route, package launch and P2 graphical behavior await operator review. The full menu/game-over state, enemies, rescue objectives, exit and multiple production levels remain Phase 3 or later. Begin Phase 3 only after reviewing Phase 2 acceptance results and correcting any reproducible defects.

## Phase 2.1 correction and operator acceptance update

The operator tested original Phase 2 commit `179db79dc2f8ea8e45471c6b1ba8169f64f7b1b7` on Windows 11. The report above predates this evidence. The operator supplied these results without screenshots or per-check observations:

| Original-build checks | Result | Count |
| --- | --- | ---: |
| P2-01–P2-04 | PASS | 4 |
| P2-05 | NOT RUN | 1 |
| P2-06–P2-20 | PASS | 15 |
| Total | 19 PASS, 0 FAIL, 1 NOT RUN | 20 |

The operator observed: “Most yellow energies are put under tiles, robot is too big to go under tiles.” BUG-002 is confirmed for **two of five** original cells. Tile (21,17) was between a row-16 ceiling and row-18 platform; tile (31,19) was below a row-18 platform and above row-20 ground. Each space was only 32 px high, while the player is 72 px tall. The other cells at (6,19), (41,17), (60,17) were collected on a legitimate simulated route. Collision correctly refused the 32 px spaces; no collision weakening was needed.

The corrected 64 × 23 map moves the first two cells to (21,16) and (31,17), moves the ground cell one tile left to (5,19) to make room for a new 32 px introductory step at (6,19), and fills inaccessible under-platform pockets. The row-16 ceiling above (21,17) was raised to row 14, creating 96 px of clearance over row-18 platform. A distinct row-16 ceiling above row-20 floor at columns 46–48 still has 96 px of clearance for head-bump tests. Original wall, hazards, three 96 px ground gaps, 2048 px map width and camera test space remain. The player stays 56 × 72 px with gravity 980 px/s², jump velocity -390 px/s and move speed 180 px/s. Actual fixed-step telemetry on an unobstructed jump measures a 74.37 px rise and 141 px horizontal travel over 47 steps (0.7833 s); this supports both the 32 px and 64 px approaches and the 96 px gap with a running jump.

Automated map tests follow a deterministic legitimate-input route from spawn, land on the introductory step and next raised platform, walk off the step, collect **each** of the five cells, avoid solid penetration, reach the far-right edge, verify cap/disappearance, and restart to restore all cells. There is no player teleport. The revised package includes the updated map and a coordinate-based `LAUNCH.txt` walkthrough. The newly revised executable's P2-01–P2-20 are all **NOT RUN** until separate operator graphical checks; original-build PASS results are not transferred. No revised-build screenshots or frame measurements have been supplied. Phase 3 remains deferred.
