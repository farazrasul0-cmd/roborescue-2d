# RoboRescue 2D

**Status** — Phase 5.2 release candidate 3 awaits Windows operator review. The integrated Phase 4.1E campaign passed with reported intermittent jump lag. Operator-reported Phase 2.1 P2-05 and all five energy cells PASS on commit `65633598cf0281f0fc87808acac9b5e445549eae`; Phase 3 P3-01–P3-18 all PASS on commit `af1a27a80104e52c42b54f1d3b646301dc7727de`. No failures were reported. Windows version and screenshots were not supplied for those retests. **The operator reported P4-01–P4-21 and P4-23–P4-25 PASS (24 PASS, 0 FAIL); P4-22 NOT RUN on baseline commit `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`. Historical results apply only to the named builds.**

## Review RC3.1

Start windowed. Click Maximize or double-click the title bar to fill the Windows work area. Restore returns to the previous size. Drag any edge to resize. Press **Alt+Enter** anywhere or **V** from the menu, briefing or pause. The current setting appears on those screens. Borderless fullscreen fills the primary display at its current resolution. A centered 16:9 viewport preserves the HUD and visible world. Re-press movement keys after switching. The setting lasts for this session.

[RC2 reference](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49544207173/artifacts/16881796718)

[Course evidence and review questions](docs/ACADEMIC_COMPLIANCE_AUDIT.md) · [Preserved RC1](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49521668801/artifacts/16868919716)

The default build uses direct SFML drawing. Custom GLSL is opt-in through a separate build with `-DROBORESCUE_CUSTOM_SHADER=ON`. Practice.cmd starts an optional generated drill. From PowerShell use `.\roborescue.exe --practice 4102` for a fixed seed. Each motor can earn one clearance per sector without adding points.

Optional Python exercise from the repository root, using Python 3.11 and a separate virtual environment if desired. Run `python -m pip install pgzero==1.2.1`, then `python scripts/course_gate_demo.py`. Use the arrow keys. Run `python scripts/test_course_gate.py` without Pygame Zero for logic tests.

Download **RoboRescue-v1.0.0-RC3.1-CourseAligned-Windows-x64** from a successful Windows RC3.1 run on [draft PR #6](https://github.com/farazrasul0-cmd/roborescue-2d/pull/6). Extract the entire ZIP and run roborescue.exe with assets, OpenAL and VC runtime DLLs beside it. Windows 10/11 x64 supplies system DLLs and Universal CRT. Python, SFML and Visual Studio are unnecessary for the prebuilt package. Check BUILD-COMMIT.txt before reporting results.

[Walkthrough](docs/PHASE5_WINDOWS_LAUNCH.txt) · [Engineering report](docs/PHASE5_TECHNICAL_REPORT.md) · [Lecture examples](docs/COURSE_KNOWLEDGE_MAPPING.md)

Phase 4.1C HIGH/LOW and all three floors passed operator checks at 8a76f9928101a8b2184341ab046827e87b759ff0. On D1 (134cdc19540b766c6af20978429e54d19b4e033d), the operator confirmed that E freed the chains and the unit stood in place. Other D1 checks were unreported. D2 restores contact rescue and adds automatic extraction.

The operator reported “all passed” for the D2 gameplay review at 2c0df9d29ea1550a251470ad831f452609b8d9a7. [Previous Windows package](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49291078842/artifacts/16752013046). No per-check results, screenshots, OS version or measurements were supplied. The operator reported all campaign checks passed at fe8660b62b0bd7e47b6be3eecb7d7e95c60fc8c2, with occasional lag during jumps or landings. No frame timings were supplied. The follow-up build needs a focused retest. Q02 remains pending.

## Performance review

Press F8 in play to start sampling. Repeat a jump, then press F12 immediately after a hitch to save the last 240 frames beside the executable as RC3-frames.csv. Export replaces the previous snapshot. Copy it before another run. Toggle F8 off/on to clear. Try HIGH and LOW separately. The target is 60 FPS. GPU time and actual input latency have not been measured.

[Acceptance checklist](docs/FINAL_ACCEPTANCE_CHECKLIST.md) · [Known limitations](docs/KNOWN_LIMITATIONS.md) · [Class demonstration](docs/TECHNICAL_DEMONSTRATION_GUIDE.md) · [Week 15](docs/weekly_reports/WEEK_15.md)

## Interface, scanners and upper floors

Menu, briefing, pause, failure and results share the rescue-unit panel. Press I for controls, P to pause or resume and R to retry a failed sector. The gameplay HUD appears only during play. Listen for the scanner sweep, rising detection tones and discharge burst in Control Center.

Both upper walkways in Factory and Control now have two jumpable strips each. Walk through tall electrical gates on SAFE. WAIT precedes LIVE. Factory has one gate per walkway. Control has one on the return deck and two on the roof. See LAUNCH.txt for coordinates. Visual and listening acceptance is pending.

## Stacked deck revision

Factory and Control now end with two additional overhead walkways. At the far right, jump onto the low lift. Ride up, go left for the final rescue, then take the left lift up and head right to the roof exit. Listen for docking and follow the signs. Sector results and Victory show the cumulative score, elapsed time and rescued units beside the player sprite. Windows visual and listening review is pending.

## Current gameplay

Start from the menu and rescue every stranded robot before touching each level's exit. The order is **LABORATORY → FACTORY → CONTROL CENTER → Victory**. Touch 2, 3 and 4 captives respectively. Credit is immediate and the one-second extraction continues as you move. Press E at the Factory console and both Control Center consoles. Each exit checks every rescue and console in that map. Collect 5, 7 and 9 amber cells (+25 energy up to 100) and 1, 2 and 2 repair kits. Damage grants one second of protection. Zero HP stops play.

Entering a new level restores HP 3 and energy 50 while retaining mission progression. Restart restores the **current** level's initial state, pickups, rescues and patrols. Returning to menu resets progression to Level 1. The original 64 × 23 `laboratory.txt` and Phase 3 `mission_lab.txt` remain regression resources; the executable loads `level1_laboratory.txt`, `level2_factory.txt` and `level3_control.txt`.

All sectors use the same 56 × 72 collision box, animated PNGs, metallic autotiles, scrolling layers, foreground highlights and direct SFML background tint. Watch for hounds in the lab, guards and drones in the Factory and scanning turrets plus a guardian in Control. Jump onto each lift during its low stop. See [asset credits](docs/ASSET_CREDITS.md).

| Input | Action |
| --- | --- |
| Enter | Start, continue after Levels 1/2, replay after Victory |
| I / Backspace | Show instructions / return to menu |
| A or Left / D or Right | Move left / right |
| Space | Jump once per fresh press while grounded |
| Shift / F | Dash for 20 energy / disable nearby visible machines for 25 |
| F8 | Toggle bounds, AI state, camera, seed and peak frame interval |
| F12 with F8 enabled | Export recent frame timings |
| [ / ] | Lower / raise music relative to master |
| F9 / F10 / F11 | Mute / volume down / volume up |
| E | Activate a nearby visible security console |
| P | Pause / resume |
| R | Restart current level |
| M | Return to main menu and reset progression |
| F1 / F2 | Cycle High/Medium/Low / reduce particles and pickup motion |
| F3 / F4 | Lower / raise brightness (80–120%; default 100%) |
| F5 / F6 | Lower / raise background ambient (55–100%; default 86%) |
| F7 | Toggle optional local glow |
| Q (menu) / Escape / window close | Exit |

## Source build and tests on Windows x64

Install Visual Studio 2022 with **Desktop development with C++**, Windows SDK, CMake 3.21+, Python 3.9+ on PATH for audio generation, and Git. Initial configuration fetches the pinned SFML 2.6.0 source commit `11b73743c42cf7ecd7c596ba83fdbf1150ffa96c`. In Developer PowerShell for VS 2022 at the repository root:

```powershell
python scripts/validate_maps.py
python scripts/test_validate_maps.py
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure
& .\build\bin\Debug\roborescue.exe
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
& .\build\bin\Release\roborescue.exe
```

CMake copies all required assets beside both executable configurations. Simulation tests can be built without SFML or a display with `-DROBORESCUE_BUILD_GAME=OFF`, which does **not** verify graphical launch. CI builds Debug and Release, runs CTest, audits executable dependencies and packages the Release build with checksums.

## Windows troubleshooting

Extract to a writable local folder. Keep assets and DLLs together. To diagnose launch errors, run .\roborescue.exe from PowerShell inside the extracted directory. Use .\roborescue.exe --check-assets to check map parsing and PNG decoding. Re-extract if resources are missing. F1 selects LOW to reduce optional effects. If the game is silent, check F9, F11 and the Windows output device. Python and build tools are for source builds only.

## Acceptance and limits

The reported Phase 2.1 and Phase 3 PASS results apply only to their specified commits. The operator reported 24 applicable Phase 4 checks PASS and P4-22 NOT RUN on `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`. **Phase 4.1C visibility/floor checks were operator-reported PASS on its own commit; D2 approval is recorded above. E passed with the reported lag. See the jump retest in LAUNCH.txt.** No revised-build screenshot, FPS measurement or independent clean-machine build result has been supplied for this slice. RC3 is a review build. Final release and submission are pending.

[Proposal](docs/PROJECT_PROPOSAL.md) · [Game design](docs/GAME_DESIGN.md) · [Requirements](docs/REQUIREMENTS.md) · [Architecture](docs/ARCHITECTURE.md) · [Roadmap](docs/ROADMAP.md) · [Week 14](docs/weekly_reports/WEEK_14.md) · [Contributor guidance](AGENTS.md).

## Limited graphics drivers

The initial Windows runner exposed a 1024 px texture limit. Larger uploads prevented startup even in fallback mode. RC2 now caps each uploaded dimension to the driver limit and remaps atlas coordinates and background scaling. Files, world dimensions and physics are unchanged. Very limited drivers can show reduced detail, direct rendering and no vertical sync. The hosted graphics check uses SFML texture capture and null audio.
