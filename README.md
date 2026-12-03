# RoboRescue 2D

**Status:** A Phase 3 single-mission prerequisite is implemented for graphical acceptance; Phase 4 is blocked pending its acceptance and Phase 2.1 follow-up. Phase 1 prototype accepted on operator-reported Windows checks P1-01–P1-10. Phase 2 commit `179db79dc2f8ea8e45471c6b1ba8169f64f7b1b7` received operator-reported P2 results: 19 PASS, 0 FAIL, 1 NOT RUN (P2-05). Phase 2.1 corrects map accessibility and needs separate graphical acceptance. Neither milestone is the final rescue game.

The Phase 2 test map has gravity, jumping, solid platforms, gaps, hazards, energy pickups, a horizontal camera, health/energy display and reset. The player is an original geometric robot. No external graphics, font or audio files are required. The map is text data bundled beside the executable.


## Phase 3 single-mission acceptance package

The Phase 3 prerequisite adds a menu, instructions, a 48 × 23 laboratory mission, one reachable stranded robot, one patrolling enemy, three energy cells, hazards, a locked exit, pause/resume, failure/restart and mission completion. It is **one level**, with original geometric rendering. Phase 4 three-level progression, sprites and parallax are not implemented. The original `assets/maps/laboratory.txt` remains for regression. The newly added Phase 3 executable has **no operator graphical PASS results yet**.

From the [Phase 3 draft PR](https://github.com/farazrasul0-cmd/roborescue-2d/pull/4), open its successful **Windows Phase 3 Prerequisite** check, download `RoboRescue-Phase3-Windows-x64`, extract the whole ZIP, read `BUILD-COMMIT.txt` and run `roborescue.exe`. Follow bundled `LAUNCH.txt`. Windows x64 supplies system DLLs and Universal CRT; app-local Visual C++ runtime DLLs are bundled. This is a prebuilt launch, not a clean local source build.

**Phase 3 controls:** Enter starts/replays, I opens instructions, Backspace returns from instructions, A/Left and D/Right move, Space jumps, P pauses/resumes, R restarts, M returns to menu, Q exits from menu, and Escape or window close exits safely. The HUD shows HP, ENERGY and RESCUES. Touch the green stranded robot, then the exit door; an unrescued target keeps it locked.

## Download and run the Windows x64 prototype

Open [Phase 2 PR #3](https://github.com/farazrasul0-cmd/roborescue-2d/pull/3) → **Checks** → the latest successful **Windows Phase 2.1** run → **Artifacts** → `RoboRescue-Phase2.1-Windows-x64`. Download and extract the ZIP, keeping `assets/maps/laboratory.txt` and all DLLs beside the EXE in their extracted layout. Double-click `roborescue.exe` on Windows 10/11 x64. `LAUNCH.txt` includes the 20 manual checks, and `BUILD-COMMIT.txt` identifies the source revision. No compiler or SFML installation is required to run this package. The artifact expires 30 days after its CI run.

This prebuilt executable has a separate verification status from a clean local source build. Windows supplies system DLLs and Universal CRT; the ZIP bundles app-local Visual C++ runtime DLLs. If the game fails to start, report the exact error and confirm that `assets/maps/laboratory.txt` exists beside the executable at that relative path.

## Source build (Windows x64)

Install Visual Studio 2022 with **Desktop development with C++**, Windows SDK, CMake 3.21+ and Git. Initial configure fetches pinned SFML 2.6.0 source commit `11b73743c42cf7ecd7c596ba83fdbf1150ffa96c`. From Developer PowerShell for VS 2022, in the repository root:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure
& .\build\bin\Debug\roborescue.exe
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
& .\build\bin\Release\roborescue.exe
```

The build copies `assets/maps/` beside both executable configurations. The SFML-independent simulation tests can be built without fetching SFML by configuring with `-DROBORESCUE_BUILD_GAME=OFF`, but that does not verify the graphical game.

## Controls and rules

| Input | Action |
| --- | --- |
| A / Left Arrow | Move left |
| D / Right Arrow | Move right |
| Space | Jump once per new press while grounded |
| R | Reset test map, health, energy, input and camera |
| Escape / window close | Exit |

Walk to the right across the 2048-pixel laboratory test map. The ground has gaps that can cause failure if the player falls out of the map. Red triangles cause damage; the robot is immune for one second after a hit. Yellow energy cells award 25 up to 100, once each. Health begins at 3, energy at 50. At zero health, the game freezes and displays **SYSTEM OFFLINE / PRESS R TO RESTART**. The camera follows horizontally; the health and energy display stays fixed on screen. This is a mechanics test level, not a completed rescue mission.

## Acceptance and known limits

Phase 1 operator-reported checks are recorded in [Week 11](docs/weekly_reports/WEEK_11.md). For the original Phase 2 commit, P2-01–P2-04 and P2-06–P2-20 were operator-reported PASS; P2-05 was NOT RUN. For the revised Phase 2.1 executable, P2-01–P2-20 are **NOT RUN** pending graphical acceptance. Report results with the `BUILD-COMMIT.txt` SHA and Windows version. Capture only genuine screenshots from the running game. See [Week 12](docs/weekly_reports/WEEK_12.md) and the bundled `LAUNCH.txt`.

A clean-machine launch of the Phase 2 package, exact graphical behavior, screenshot and frame-rate measurement remain pending. Enemy AI, rescue objectives, exit/level progression, full menus, audio and animations are future work. The original map had two cells in 32 px-high spaces inaccessible to the 72 px robot. Phase 2.1 moves those cells onto reachable surfaces, fills under-platform pockets, adds an introductory step and gives the row-14 ceiling 96 px clearance. A scripted fixed-step simulation collects all five cells and traverses the map end to end; human play and alternate routes remain unverified. Official course submission details remain to be confirmed.

## Project records

[Proposal](docs/PROJECT_PROPOSAL.md) · [Game design](docs/GAME_DESIGN.md) · [Requirements](docs/REQUIREMENTS.md) · [Architecture](docs/ARCHITECTURE.md) · [Roadmap](docs/ROADMAP.md) · [Contributor guidance](AGENTS.md).
