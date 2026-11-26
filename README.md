# RoboRescue 2D

**Status:** Phase 1 movement prototype implemented in source; Windows build and graphical behavior await verification. This is not the complete rescue game.

RoboRescue is an original C++17 / SFML 2.6.0 platform game in development for *Practices in Software Development*. The current 1280 × 720 prototype draws a geometric robot and floor, supports horizontal movement, and closes on Escape or window close. The long-term design is in [docs/GAME_DESIGN.md](docs/GAME_DESIGN.md); the [Week 11 report](docs/weekly_reports/WEEK_11.md) records evidence and unverified checks.

## Prerequisites — Windows x64

- Visual Studio 2022 with **Desktop development with C++** and the Windows SDK.
- CMake 3.21 or later and Git on `PATH` (Visual Studio's bundled CMake may be used in its developer shell).
- Network access to `github.com/SFML/SFML` on the first configure. CMake fetches the exact SFML 2.6.0 commit `11b73743c42cf7ecd7c596ba83fdbf1150ffa96c`, builds its Graphics/Window/System libraries as static libraries and caches it under `build/_deps/`. No manual SFML installer, images, fonts or audio files are required.

Open **Developer PowerShell for VS 2022** in this repository's root. Do not mix a 32-bit shell with the x64 generator.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure
& .\build\bin\Debug\roborescue.exe
```

For Release:

```powershell
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
& .\build\bin\Release\roborescue.exe
```

To reconfigure completely, delete the generated `build` directory and run the configure command again. If dependency fetching is blocked, the SFML-free simulation tests can be configured separately with `-DROBORESCUE_BUILD_GAME=OFF`; this **does not** build or verify the graphical application.

## Controls

| Key | Prototype behavior |
| --- | --- |
| A or Left Arrow | Move left |
| D or Right Arrow | Move right |
| Both directions | Cancel movement |
| Release directions | Stop |
| Escape | Close prototype |
| Window close button | Close prototype |

Losing window focus clears held input. On returning, press a direction again to resume. The robot is clamped between the floor guide's endpoints.

## Manual verification on Windows

After building, launch the executable and record the current `git rev-parse HEAD`, OS/compiler and actual result for P1-01 through P1-10 in the Week 11 report. Check launch, visible robot, both keys for each direction, release, simultaneous opposing keys, both edges, focus loss, Escape and window close. Take a screenshot only from the running prototype. CI builds and tests without a graphical desktop; its success alone is not proof of the visual checks.

## Troubleshooting

- **CMake or compiler not found:** install the C++ workload and launch the VS 2022 developer shell; check `cmake --version` and `cl`.
- **SFML fetch fails:** check Git and access to GitHub, delete the partial `build/_deps/sfml-*` directories or use a fresh build directory, then reconfigure. The pinned source is fetched during configure.
- **Wrong architecture or generator:** remove `build` and configure again with `-A x64`; CMake cannot change generator in an existing build tree.
- **Executable not found:** build the requested configuration and use its `build/bin/Debug` or `build/bin/Release` path. A successful test-only build with `ROBORESCUE_BUILD_GAME=OFF` does not create the game executable.
- **Graphics/window cannot initialize:** run in an interactive desktop session with working graphics drivers; headless CI does not run the graphical program.

## Current limits and project documents

No jump, gravity, collision, maps, camera, enemies, energy, rescues, levels or menus exist yet. The fixed robot height and ground are visual references only. The future game plan is in [proposal](docs/PROJECT_PROPOSAL.md), [requirements](docs/REQUIREMENTS.md), [architecture](docs/ARCHITECTURE.md), [roadmap](docs/ROADMAP.md) and [contributor instructions](AGENTS.md). Official deadline, report format and submission method remain to be confirmed.
