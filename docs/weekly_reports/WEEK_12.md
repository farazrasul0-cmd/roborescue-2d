# Week 12 — Phase 2 platform prototype

**Date:** 2026-11-26 (draft; official course week to confirm)  
**Student / ID:** Not provided  
**Build evidence commit:** `bea8c8e046da75dd150f4dacb4e9e3576d67a85d` on Windows CI. Local GCC tests ran on the same source workspace before publication.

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

Linux GCC 14.2.0 with `-std=c++17 -Wall -Wextra -Wpedantic -Werror` compiled SFML-free simulation/tests. Direct invocation passed 46/46 cases: eight Phase 1 regressions and 38 Phase 2 map, physics, collision, gameplay and camera checks. The actual laboratory map loads; simulation checks reach the first elevated platform and traverse to the far side without failure. A full SFML/CMake build cannot run in this local Linux executor because CMake/SFML are absent. [Windows CI run 45823205272](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45823205272) at `bea8c8e` configured and built Debug/Release successfully, passed 45/45 CTest cases in each configuration at that code commit; the subsequent full-route test requires a new CI run and uploaded [artifact 15119690057](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45823205272/artifacts/15119690057). The ZIP was downloaded and inspected: `roborescue.exe` (312,320 bytes), `assets/maps/laboratory.txt`, ten app-local VC runtime DLLs, launch guide, commit file, dependency audit and 15/15 matching SHA-256 checksums. It has not been launched interactively.

## 8. Graphical evidence / P2 acceptance

P2-01 through P2-20: **NOT RUN**. There is no Phase 2 screenshot, interactive play result, Windows version or FPS measurement. `docs/PHASE2_WINDOWS_LAUNCH.txt` lists the checks for an operator to run from the artifact. A compiled binary is not a gameplay pass.

## 9. Problems and solutions

An early map draft put a low ceiling over the spawn-to-first-platform approach, obstructing a 64 px rise. The ceiling was moved to a later section, and the first platform is verified reachable in the actual-map simulation test. The title uses ASCII to avoid the earlier Phase 1 title-bar encoding artifact. The reported background capture dimensions were not used to change the 1280 × 720 configured client size.

## 10. Limitations and next milestone

Static AABB collisions are not a general physics engine. The map has gaps leading to failure; a scripted end-to-end route and individual geometry cases have automated checks; alternate routes are unverified. The full route, package launch and P2 graphical behavior await operator review. The full menu/game-over state, enemies, rescue objectives, exit and multiple production levels remain Phase 3 or later. Begin Phase 3 only after reviewing Phase 2 acceptance results and correcting any reproducible defects.
