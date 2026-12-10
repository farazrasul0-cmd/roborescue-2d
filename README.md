# RoboRescue 2D

**Status:** Accepted Phase 4 gameplay baseline; Phase 4.1C Level 1 lighting and multi-floor candidate awaiting operator visual approval. Operator-reported Phase 2.1 P2-05 and all five energy cells PASS on commit `65633598cf0281f0fc87808acac9b5e445549eae`; Phase 3 P3-01–P3-18 all PASS on commit `af1a27a80104e52c42b54f1d3b646301dc7727de`. No failures were reported. Windows version and screenshots were not supplied for those retests. **The operator reported P4-01–P4-21 and P4-23–P4-25 PASS (24 PASS, 0 FAIL); P4-22 NOT RUN on baseline commit `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`. The new Level 1 visual slice has no manual acceptance result yet.**

## Review the Phase 4.1C Level 1 candidate

Download `RoboRescue-Phase4.1C-Windows-x64` from the latest successful **Windows Phase 4.1C Readability and Multilevel Laboratory** run on [draft PR #6](https://github.com/farazrasul0-cmd/roborescue-2d/pull/6). Extract the entire ZIP, confirm `BUILD-COMMIT.txt`, and run `roborescue.exe`; keep `assets/` and the DLLs beside it. The ZIP includes production maps, visual art, shader, OFL font/notice, launch guide and app-local VC runtime. Windows 10/11 x64 supplies system DLLs and Universal CRT. No separate Visual Studio or SFML installation is needed to run the prebuilt ZIP; this does not reproduce a clean source build.

The operator's genuine [Phase 4.1B screenshot](docs/evidence/phase4_1b_before.webp) showed a promising lab but excessively dark foreground and a mostly flat route. Phase 4.1C places gameplay terrain and sprites outside the background attenuation shader, adds direct metallic lip highlights and readable actor/object warning lights, and replaces Level 1 with an 80 × 32 ground/middle/upper route. The 1.17× camera follows vertically. The [technical report](docs/PHASE4_1C_TECHNICAL_REPORT.md) explains the cause, correction and physics; [LAUNCH](docs/PHASE4_1C_WINDOWS_LAUNCH.txt) provides exact coordinates for acceptance. The Phase 4.1B screenshot is the before evidence. Phase 4.1C implementation commit `2e1fa7a0462114524f041c197f2e5628cd2e0ab1` passed Windows Debug/Release and 118/118 tests per configuration; final-head CI is checked separately. A revised-build screenshot, FPS measurement and visual approval are pending. Levels 2 and 3 retain Phase 4 presentation and routes.

## Accepted Phase 4 package

Open the [Phase 4 draft PR](https://github.com/farazrasul0-cmd/roborescue-2d/pulls), select its latest successful **Windows Phase 4** check, and download `RoboRescue-Phase4-Windows-x64` from **Artifacts**. Extract the whole ZIP, read `BUILD-COMMIT.txt`, then double-click `roborescue.exe` on Windows 10/11 x64. Keep all DLLs and `assets/maps/` in their extracted layout. `LAUNCH.txt` gives the three routes and P4-01–P4-25 manual checks. No Visual Studio or SFML installation is needed to run the prebuilt ZIP; Windows supplies system DLLs and Universal CRT. Downloading it does not reproduce a clean local source build. The CI artifact is retained for 30 days.

## Current gameplay

Start from the menu and rescue every stranded robot before touching each level's exit. The order is **LABORATORY → FACTORY → CONTROL CENTER → Victory**. The levels require one, two and three rescues, respectively. A locked door displays `LOCKED`; it changes to `OPEN` when the local rescue count is complete. Four, four and four yellow energy cells are available across the levels; each adds 25, capped at 100, and disappears when collected. Red hazards and patrolling enemies remove health with a one-second damage protection interval. The HUD displays the active level, HP, energy and rescues. Zero HP freezes the mission until restart or return to menu.

Entering a new level restores HP 3 and energy 50 while retaining mission progression. Restart restores the **current** level's initial state, pickups, rescues and patrols. Returning to menu resets progression to Level 1. The original 64 × 23 `laboratory.txt` and Phase 3 `mission_lab.txt` remain regression resources; the executable loads `level1_laboratory.txt`, `level2_factory.txt` and `level3_control.txt`.

For Levels 2/3, the original player, rescue, patrol, energy, hazard and door pixel sprites share a runtime-generated SFML texture atlas. Fixed-step animation selects idle, running, jump, fall and damage frames. Each level has a distinct procedural background with two parallax layers at 0.2× and 0.5× camera speed. The 56 × 72 px player collision box remains independent of sprite dimensions. The Level 1 revision loads PNG assets and a bundled OFL font, with optional shader lighting. No audio is required. See [asset credits](docs/ASSET_CREDITS.md). Moving platforms and enemy pursuit are deferred.

| Input | Action |
| --- | --- |
| Enter | Start, continue after Levels 1/2, replay after Victory |
| I / Backspace | Show instructions / return to menu |
| A or Left / D or Right | Move left / right |
| Space | Jump once per fresh press while grounded |
| P | Pause / resume |
| R | Restart current level |
| M | Return to main menu and reset progression |
| F1 / F2 (Level 1) | Cycle High/Medium/Low / reduce particles and pickup motion |
| F3 / F4 (Level 1) | Lower / raise brightness (80–120%; default 100%) |
| F5 / F6 (Level 1) | Lower / raise background ambient (55–100%; default 86%) |
| F7 (Level 1) | Toggle optional local glow |
| Q (menu) / Escape / window close | Exit |

## Source build and tests on Windows x64

Install Visual Studio 2022 with **Desktop development with C++**, Windows SDK, CMake 3.21+ and Git. Initial configuration fetches the pinned SFML 2.6.0 source commit `11b73743c42cf7ecd7c596ba83fdbf1150ffa96c`. In Developer PowerShell for VS 2022 at the repository root:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure
& .\build\bin\Debug\roborescue.exe
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
& .\build\bin\Release\roborescue.exe
```

CMake copies all required assets beside both executable configurations. Simulation tests can be built without SFML or a display with `-DROBORESCUE_BUILD_GAME=OFF`, which does **not** verify graphical launch. CI builds Debug and Release, runs CTest, audits executable dependencies and packages the Release build with checksums.

## Acceptance and limits

The reported Phase 2.1 and Phase 3 PASS results apply only to their specified commits. The operator reported 24 applicable Phase 4 checks PASS and P4-22 NOT RUN on `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`. **No Phase 4.1C graphical acceptance has run yet.** P4-22 moving platforms are optional and deliberately deferred. No revised-build screenshot, FPS measurement or independent clean-machine build result has been supplied for this slice. Phase 5 audio polish and final submission packaging have not begun.

[Proposal](docs/PROJECT_PROPOSAL.md) · [Game design](docs/GAME_DESIGN.md) · [Requirements](docs/REQUIREMENTS.md) · [Architecture](docs/ARCHITECTURE.md) · [Roadmap](docs/ROADMAP.md) · [Week 14](docs/weekly_reports/WEEK_14.md) · [Contributor guidance](AGENTS.md).
