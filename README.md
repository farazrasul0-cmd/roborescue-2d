# RoboRescue

**A three-sector rescue platformer for Windows x64** · C++17 · SFML 2.6.0 · v1.0.0 release review

A security lockdown has trapped nine service robots. Cross the laboratory, climb through the factory and shut down central security. Touch a captive to release it, then keep moving while the evacuation beam carries it away. Each exit stays locked until the sector's rescues and security links are complete.

![The rescue unit jumping in the Laboratory with health, power and the rescue counter visible](docs/evidence/window-jump.png)

[Launch and routes](docs/LAUNCH.txt) · [Build from source](docs/BUILD.md) · [Technical guide](docs/TECHNICAL_REFERENCE.md) · [Classroom evidence](docs/ACADEMIC_COMPLIANCE_AUDIT.md) · [Draft release notes](docs/RELEASE_NOTES.md)

## Play on Windows

1. Sign in to GitHub and open the successful [release verification workflow](https://github.com/farazrasul0-cmd/roborescue-2d/actions/workflows/windows.yml) for the integration PR. Under **Artifacts**, choose **RoboRescue-v1.0.0-Windows-x64**.
2. Extract the entire ZIP into a fresh writable folder. Keep the DLLs and assets beside **roborescue.exe**.
3. Run **roborescue.exe**. Press **I** for the briefing or **Enter** to deploy. The included **LAUNCH.txt** gives a route through all three sectors.

Windows 10/11 x64 supplies the system libraries. The archive includes the VC runtime and OpenAL. No compiler or Python installation is needed to play. For a missing resource, run `.\roborescue.exe --check-assets` from PowerShell in the extracted directory. If audio is silent, check the output device, F9 and F11.

## Campaign

| Sector | Rescue route | Units | Cells | Kits | Lifts |
|---|---|---:|---:|---:|---:|
| Laboratory | Cross the moving deck, evade the hounds and climb to the captives | 2 | 5 | 1 | 0 |
| Factory | Link the terminal, ride the lifts and double back along the return deck | 3 | 7 | 2 | 3 |
| Control Center | Time the scanners, deactivate two links and cross the guardian field | 4 | 9 | 2 | 4 |

A rescue earns 500 points, a cell 50, a repair kit 25 and an exit 1,000. Collect everything and evacuate all three sectors for **8,675 points**. Each motor crossed cleanly adds one to *Obstacles cleared*. This counter is separate from the score. Dash and EMP are optional. Retry resets the current sector and preserves completed sectors.

## Practice

![A generated practice route with separated platforms, rendered by RoboRescue](docs/evidence/drill-window.png)

Open **Practice.cmd** for a seven-platform drill. Hold right and jump near each edge. Reach the last board, free the robot and evacuate. To repeat a particular layout, run `.\roborescue.exe --practice 4102`. Practice is independent of campaign progress.

Both images are unchanged frames from the [approved RC3.1 executable](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49821954685/artifacts/17012711097), captured automatically on Windows using SFML. The game source and artwork are frozen at that revision.

## Controls

| Action | Keys |
|---|---|
| Move and jump | A / D or left / right arrows, Space |
| Dash and EMP | Shift costs 20 power, F costs 25 |
| Rescue and terminal | Touch a captive, press E at a console |
| Start, advance or replay | Enter |
| Briefing and return | I and Backspace |
| Pause, retry sector, return to menu | P, R, M |
| Exit | Escape, window close or Q in the menu |
| Switch display | Alt+Enter anywhere, V in menu, briefing or pause |
| Graphics, reduced motion, glow | F1, F2, F7 |
| Brightness and background lighting | F3/F4 and F5/F6 |
| Mute, master volume and music mix | F9, F10/F11 and [ / ] |
| Diagnostics and frame export | F8, then F12 to overwrite RC3-frames.csv |

Maximize, restore and drag the title bar edges in windowed mode. Borderless fullscreen uses the primary desktop. Black bars preserve the 16:9 frame. Re-press movement keys after a display change. Settings and progress last for the current session.

## How the game works

The [CMake build](CMakeLists.txt) pins SFML 2.6.0. The default build draws directly with SFML sprites, shapes and views. No custom shader is required. [Game](src/core/Game.cpp) polls input and runs a 60 Hz simulation. [MissionSession](src/core/MissionSession.cpp) manages progression. [World](src/core/World.cpp) resolves objectives and hazards. [Player](src/entities/Player.cpp) integrates velocity and resolves collisions. The renderer and audio observe the resulting state.

| Classroom topic | Implementation |
|---|---|
| Lectures 1–3 | RGB and bitmap drawing, jumps, obstacle counts, indexed tile arrays and seeded variation |
| Both Lecture 4 decks | Maps, barriers, enemies and a guardian encounter |
| Lectures 5–7 | PNG frame animation, audio, parallax and reachable platform sequences |
| Lecture 8 and SFML basics | Optional Python gate example, C++ window events, rendering and playback |

[Course mapping](docs/COURSE_KNOWLEDGE_MAPPING.md) separates lecture examples from project extensions such as fixed-step scheduling, visibility checks and automated replays.

## Verification and history

The approved RC3.1 [Windows run](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49821954685) passed 195 tests in each configuration. The release workflow repeats both suites, checks package imports and paths, exercises native window controls and captures gameplay. See **TEST-RESULTS.txt** in the source archive for that build's case list. The [acceptance record](docs/ACCEPTANCE.md) separates player reports from automated evidence. [Known limits](docs/KNOWN_LIMITATIONS.md) include hardware-dependent frame pacing and audio verification.

| Milestone | Result |
|---|---|
| 1–2.1 | Playable movement, jumping, collision, pickups and accessible laboratory |
| 3–4 | Rescue and exit rules, enemies, three sectors and replay |
| 4.1 | Multi-floor navigation, art, sound and security systems |
| 5–5.2 | Diagnostics, classroom practice, display switching and native maximize |
| 6 | Approved RC3.1 preserved for v1.0.0 integration review |

## Credits and acknowledgements

Codex assisted programming, verification, documentation and audio synthesis. The project uses AI-generated artwork. The screenshots show those assets rendered in the running game. See [asset provenance](docs/ASSET_CREDITS.md), [Liberation Sans OFL](assets/fonts/OFL-Liberation.txt) and [OpenAL LGPL](docs/OpenAL-LGPL-2.1.txt). The Windows ZIP includes the SFML license. No license for unrelated reuse of the whole project is implied. Operator approval covers RC3.1. Publication and academic evaluation are separate decisions.
