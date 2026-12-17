# Week 11 — Phase 1 progress report

**Project:** RoboRescue 2D  
**Reporting date:** 2026-11-26 (draft; official course week/date to confirm)  
**Student / ID:** Not supplied  
**Evidence commit:** `3bc8b8aff7bad9cd50d5bb542627ff0cc0436a08` for Windows CI. The direct GCC test ran before that commit from the same source workspace.

## 1. Weekly objectives

Set up the C++17/SFML 2.6.0/CMake project, implement an SFML window and original robot geometry, add event-driven horizontal movement, a fixed update loop, automated movement tests and a Windows CI build.

## 2. Completed work

Created the build definition, simulation/input module, SFML game loop, geometric drawing, eight simulation tests, CI workflow and documentation. The code is a Phase 1 movement-only prototype. It has not been graphically launched in this Linux environment.

## 3. Technical implementation

`InputState` records A/Left/D/Right presses, maps opposite directions to zero and clears all held input when focus is lost. `Player` stores horizontal position, moves at 180 px/s and clamps its left edge to `[32, 1192]` (1280 minus 32 margin and 56 robot width). `Game` owns the SFML window, input and player; rendering uses basic rectangle/circle geometry with no asset files.

## 4. Fixed-timestep loop

The event loop polls all pending events. It caps each observed frame interval to 0.25 s, accumulates elapsed time and advances `Player` in steps of `1/60` s. Rendering runs after simulation, so movement distance is based on simulated seconds, independent of draw count. An unfocused window clears input/accumulator and discards elapsed time. Escape and the window close event terminate the loop. No frame-rate measurement has been made.

## 5. Player movement algorithm

`axis = int(D || Right) - int(A || Left)`. For each step: `x = clamp(x + axis * 180 * dt, 32, 1192)`. Opposing inputs cancel, and releasing all keys makes `axis = 0`. All these calculations are in SFML-independent classes so they can be tested in a console process.

## 6. Build and test results

| Verification | Environment / command | Observed result |
| --- | --- | --- |
| Simulation compilation | Linux, GCC 14.2.0; `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/entities/Player.cpp src/core/InputState.cpp tests/PlayerTests.cpp -o ./roborescue_player_tests` | PASS; exit 0, no compiler warnings observed. Local uncommitted working tree. |
| Simulation checks | `./roborescue_player_tests` separately for `left right idle opposing left_boundary right_boundary equivalent_steps focus_loss` | PASS 8/8, FAIL 0. Local uncommitted working tree. |
| Full CMake/SFML compilation | `cmake -S . -B build -D...` | NOT RUN: CMake and SFML unavailable in this Linux environment. |
| Windows CI | [packaging run 45752375864](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45752375864), `windows-2022`, pinned SFML 2.6.0, source commit `f4c343a1cbf61a1b44869f9aa17bb217e51e91a0` | PASS: configure, Debug game build + 8/8 CTest, Release game build + 8/8 CTest, dependency audit and artifact upload. Graphical executable compiled but not launched. |
| Graphical launch | Operator's Windows environment; exact OS version not provided | PASS (operator reported); packaged prototype launched. |

## 7. Manual acceptance (P1)

**Operator acceptance (reported 2026-11-26):** All P1-01 through P1-10 were reported PASS on Windows for the packaged Phase 1 prototype. Exact Windows version, screenshot and independent local source-build reproduction were not supplied. The operator report does not independently verify the subsequent ASCII-only title change; CI checks that change separately. An earlier background capture reported 1038 × 614 and a misrendered em dash in the title. The capture did not establish a client-area resolution defect; the configured client size remains 1280 × 720.

The ASCII title closeout commit `b7a31b36821e6d3a15c4373124901da3e0d78675` passed [Windows CI run 45821531267](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45821531267); this is compilation/testing evidence, not a second operator visual test.

**Operator package:** [artifact 15085464520 from run 45752375864](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45752375864/artifacts/15085464520) was uploaded successfully and retrieved through the GitHub artifact download API. The job log lists the Release `roborescue.exe`, ten x64 app-local Visual C++ runtime DLLs, `LAUNCH.txt`, `BUILD-COMMIT.txt`, `DEPENDENCIES.txt` and `SHA256SUMS.txt`. Its import audit succeeded; Windows 10/11 x64 supplies OS DLLs and the Universal CRT. For a newer PR run, download `RoboRescue-Phase1-Windows-x64` under its Artifacts section. Extract the ZIP and follow `LAUNCH.txt`. Launching the prebuilt ZIP is separate from reproducing a clean source build. The later operator results are recorded below.

| ID | Status | Expected check / actual observation |
| --- | --- | --- |
| P1-01 | PASS (operator reported) | Packaged EXE launched without DLL/security error. |
| P1-02 | PASS (operator reported) | Robot visible; no screenshot supplied. |
| P1-03 | PASS (operator reported) | A and Left Arrow move left. |
| P1-04 | PASS (operator reported) | D and Right Arrow move right. |
| P1-05 | PASS (operator reported) | Key release stops movement. |
| P1-06 | PASS (operator reported) | Opposing keys cancel. |
| P1-07 | PASS (operator reported) | Horizontal boundaries respected. |
| P1-08 | PASS (operator reported) | Focus loss stops unintended movement. |
| P1-09 | PASS (operator reported) | Escape closes prototype. |
| P1-10 | PASS (operator reported) | Window close button exits safely. |

## 8. Problems and solutions

This Linux executor has GCC but no CMake, SFML development files or Windows desktop, so the simulation module was compiled and tested directly with GCC. The repository workflow then completed the full SFML build and CTest on `windows-2022`. The library version is pinned to the exact upstream 2.6.0 commit, avoiding an accidental SFML 3 build.

## 9. Remaining limitations

The clean Windows CI build and tests passed and the operator reported all ten visual acceptance checks PASS. Screenshot and exact Windows version remain unavailable; an independent local source build is not verified. The visual ground is not collision geometry. Jump/gravity, level maps, enemies, HUD, menu, health and rescue loop remain unimplemented. F02 is partial; Q01 has clean Windows CI evidence but local reproducibility awaits an operator build.

## 10. Next week

The operator-reported checks close the Phase 1 prototype acceptance. In Phase 2, implement jump/gravity, solid platforms and verified collision behavior; keep F02 pending until those pieces pass.
