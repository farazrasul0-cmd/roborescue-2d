# Requirements and acceptance matrix

`MUST` is the intended minimum; `SHOULD` adds polish after a full mission works; `COULD` is explicitly optional. IDs stay stable if implementation changes. The table describes final targets; Phase 1 status is recorded separately below.

| ID | Priority | Requirement | Acceptance evidence |
| --- | --- | --- | --- |
| F01 | MUST | Start menu and control instructions | Launch shows menu; instructions list current bindings; Start begins Level 1. |
| F02 | MUST | Horizontal movement, jump and gravity | Robot moves both directions, jumps from ground, falls and lands reliably at variable frame rates. |
| F03 | MUST | Solid tile/platform collision | Cannot pass through walls/floors; edge landing and head bumps resolve without sticking. |
| F04 | MUST | Health and damage | Enemy/hazard contact reduces health once per invulnerability interval; zero health opens Game Over. |
| F05 | MUST | Energy pickup and display | Pickup increases energy up to cap, disappears once and HUD updates. |
| F06 | MUST | Rescue objective and exit | Each target increments rescued count once; exit stays locked until all targets are rescued. |
| F07 | MUST | Three distinct sequential levels | Levels load in order with different maps/mechanics; Level 3 completion shows Victory. |
| F08 | MUST | Enemy patrol | Enemy patrols a defined safe range, changes direction at boundaries and damages on contact. |
| F09 | MUST | Pause, game over and restart | Simulation freezes during pause; restart resets mission entities and HUD; window closes safely. |
| F10 | MUST | Camera and HUD | Camera keeps player in view without showing outside map; level/health/energy/objectives stay readable. |
| F11 | SHOULD | Enemy detection and pursuit | Enemy enters pursuit inside detection radius and returns to patrol when player escapes. |
| F12 | SHOULD | Character animation, parallax, audio | Visuals/audio convey state without hiding hazards; missing audio is handled gracefully. |
| F13 | SHOULD | Moving platforms and level hazards | Platform carries player predictably; contact hazards damage according to F04. |
| F14 | COULD | Guardian encounter, A*, map editor, high scores | Only specify and test if independently implemented after all MUST features. |

## Quality requirements

| ID | Target | Verification |
| --- | --- | --- |
| Q01 | Reproducible C++17 build with pinned SFML 2.6.x | Document exact build commands; perform clean Windows build. |
| Q02 | Consistent simulation near intended 60 FPS on development PC | Use fixed update step; record real machine and measured FPS before making performance claims. |
| Q03 | Portable deliverable | Launch packaged build on a clean Windows environment; validate relative assets and DLLs. |
| Q04 | Originality and attribution | Provide asset/code source and license list; distinguish own work from borrowed resources. |
| Q05 | Explainable design | Report ties modules and algorithms to code, tests and course topics. |

## Manual acceptance scenarios

| Test | Requirements | Action and expected result |
| --- | --- | --- |
| T01 | F01 | Launch, read instructions, start Level 1. |
| T02–T04 | F02,F03 | Move, jump, land, hit wall/head and platform edge; no tunneling/sticking. |
| T05 | F04 | Contact enemy twice rapidly; health decreases once during invulnerability. |
| T06 | F05 | Collect energy at cap and below cap; value clamps and pickup vanishes. |
| T07–T08 | F06 | Touch locked exit; rescue all, revisit exit; advance once. |
| T09 | F07 | Finish all three levels in order; victory shown. |
| T10 | F08 | Observe patrol reversal and enemy contact damage. |
| T11–T12 | F09 | Pause movement/enemies, resume; lose health, restart and inspect reset. |
| T13 | F10 | Move to map edges; camera and HUD stay legible. |
| T14 | Q01,Q03 | Clean build and launch on another Windows setup with assets. |
| T15 | F11–F13 | If implemented: verify chase disengagement, moving platform and audiovisual behavior. |

Record date, build SHA, environment, observed result and screenshot/log for each executed test. A planned test is not a pass.

## Phase 1 traceability (2026-11-26)

| Requirement | Status | Evidence and gap |
| --- | --- | --- |
| F02 | Partially implemented | Phase 1 movement passed 8 simulation checks and operator-reported P1 movement checks; jump and gravity remain Phase 2. |
| F01,F03–F14 | Planned | No final-game feature claimed. Escape closes this prototype, not the future pause state in F09. |
| Q01 | Partially verified | Clean Windows 2022 CI configured and compiled Debug/Release with pinned SFML 2.6.0 and passed 8/8 tests per configuration at code commit `3bc8b8a`; local operator reproduction still pending. |
| Q02 | Partially implemented | Fixed 1/60 s loop coded; real FPS and graphical behavior not measured. |
| Q03 | Partially verified | The packaged Phase 1 executable launched in the operator's Windows test; clean-machine portability and the Phase 2 map package remain unverified. |
| Q04 | Partially implemented | Geometric art is original C++ drawing; full asset credit ledger deferred until assets exist. |
| Q05 | Partially implemented | Code and Week 11 notes document algorithms; final report pending. |

## Phase 2 traceability (implementation status, graphical checks pending)

| Requirement | Status | Evidence and limit |
| --- | --- | --- |
| F02 | Implemented in mechanics code; graphical check pending | Horizontal movement, gravity and edge-triggered grounded jump covered by automated simulation tests. Full player feel requires P2-02–P2-10. |
| F03 | Implemented in static tile scope; graphical check pending | AABB floor, wall, ceiling, platform and adjacent tile tests pass locally. Moving platforms are deferred. |
| F04 | Partially implemented | Hazard damage, one-second invulnerability and zero-health freeze exist; enemy damage and full game-over state are Phase 3. |
| F05 | Implemented in test-level scope; graphical check pending | Pickups add 25, clamp to 100, disappear and reset; energy is not a gameplay gate. |
| F09 | Partially implemented | R resets test world; no pause, menu or complete game state system. |
| F10 | Partially implemented | Horizontal camera and fixed HP/ENERGY HUD exist; no final level/objective HUD. |
| Q01 | Partially verified | [Phase 2 CI run 45824107184](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45824107184) built Debug/Release with pinned SFML and passed 46/46 CTest cases per configuration. Independent operator source build not verified. |
| Q03 | Partially verified | CI ZIP was downloaded and inspected: executable, map at expected relative path, ten runtime DLLs, guide and 15 matching checksums. A Phase 2 graphical launch on Windows remains pending. |
