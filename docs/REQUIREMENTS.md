# Requirements and acceptance matrix

For the frozen v1.0.0 baseline, see [current implementation](TECHNICAL_REFERENCE.md), [academic traceability](ACADEMIC_COMPLIANCE_AUDIT.md) and [acceptance history](ACCEPTANCE.md). Earlier milestone entries retain their original scope.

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

## Phase 2.1 traceability (revised graphical checks pending)

Operator-reported Windows 11 results apply only to Phase 2 commit `179db79dc2f8ea8e45471c6b1ba8169f64f7b1b7`: P2-01–P2-04 and P2-06–P2-20 PASS; P2-05 NOT RUN. The operator observed energy cells under tiles with insufficient clearance. The revised Phase 2.1 build has **no transferred manual PASS results**; all P2-01–P2-20 are NOT RUN for that build until retested.

| Requirement | Status | Evidence and limit |
| --- | --- | --- |
| F02 | Implemented in mechanics code; revised graphical check pending | Horizontal movement, gravity and grounded jump have automated checks; the original build's P2-05 was NOT RUN. Phase 2.1 adds an accessible introductory step and tests landings and walk-off with legitimate input. |
| F03 | Implemented in static tile scope; graphical check pending | AABB floor, wall, ceiling, platform and adjacent tile tests pass locally. Moving platforms are deferred. |
| F04 | Partially implemented | Hazard damage, one-second invulnerability and zero-health freeze exist; enemy damage and full game-over state are Phase 3. |
| F05 | Implemented in test-level scope; revised graphical check pending | All five real-map pickups are collected by a movement-only route, clamp to 100, disappear and reset. Original map cells at (21,17) and (31,19) were inaccessible; corrected coordinates are (21,16) and (31,17). Energy is not a gameplay gate. |
| F09 | Partially implemented | R resets test world; no pause, menu or complete game state system. |
| F10 | Partially implemented | Horizontal camera and fixed HP/ENERGY HUD exist; no final level/objective HUD. |
| Q01 | Partially verified | [Original Phase 2 CI run 45824107184](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/45824107184) built Debug/Release and passed 46/46 cases per configuration; Phase 2.1 CI results are tracked in the PR. Independent operator source build is pending. |
| Q03 | Partially verified | Original Phase 2 ZIP was inspected. The revised ZIP and graphical behavior require independent validation; the package cannot establish a clean local source build. |

## Phase 3 prerequisite traceability (graphical acceptance pending)

The single-mission implementation adds F01 menu/instructions, F06 one rescue and locked exit, F08 one bounded patrol, and F09 pause/failure/restart/menu. F02–F05 remain under regression. F10 adds RESCUES to the HUD; a level name and final objective presentation are Phase 4. F07 three levels is **not implemented**. F11 pursuit, F12 sprites/parallax/audio and F13 moving platforms are deferred. Tests verify the actual mission route and state transitions without a graphics window. The Phase 3 Windows executable requires operator acceptance; no P3 check is marked PASS on the new build. Q01 awaits its Windows CI result and an independent operator source build. Q03 clean-machine launch remains pending.

## Phase 4 implementation traceability (operator acceptance pending)

The operator reported P2-05 and all five corrected pickups PASS on Phase 2.1 commit `65633598cf0281f0fc87808acac9b5e445549eae`, and P3-01–P3-18 PASS with zero failures on Phase 3 commit `af1a27a80104e52c42b54f1d3b646301dc7727de`. The exact Windows version, screenshots and per-check observations were not provided for these retests. These PASS results are not transferred to the Phase 4 executable.

| Requirement | Phase 4 status | Evidence and limit |
| --- | --- | --- |
| F01,F02,F03,F04,F05,F06,F08,F09 | Implemented in current prototype; Phase 4 graphical check pending | Preserved Phase 3 menu, physics, rescue, patrol, pause and exit rules; regression suite retained. |
| F07 | Implemented in simulation; graphical check pending | Three data-driven production maps load sequentially; Level 3 completion enters Victory. Movement-only routes traverse each map, collect every cell and rescue every target. |
| F10 | Implemented in prototype scope; graphical check pending | Clamped camera and fixed text HUD show level, HP, energy and rescues. |
| F11 | Deferred | Phase 3 patrol has no pursuit behavior. |
| F12 | Partially implemented | Original generated sprites, fixed-step animation and parallax implemented. Audio deferred; graphical quality awaits operator check. |
| F13 | Partially implemented | Static environmental hazards remain. Moving platforms deferred after prioritizing reliable three-level completion. |
| Q01 | CI verification pending | C++17/SFML 2.6.0 pinned. A clean independent operator source build has not been reported. |
| Q02 | Partially implemented | Fixed 1/60 s simulation retained; no real FPS measurement. |
| Q03 | Package and launch pending | CI package audit and operator clean-machine launch required. |
| Q04,Q05 | Partially verified | Runtime-generated original pixel art and parallax documented in ASSET_CREDITS and Week 14; final assessment evidence remains pending. |

## Phase 4 acceptance and Phase 4.1 visual slice

The operator reported P4-01–P4-21 and P4-23–P4-25 PASS on accepted Phase 4 commit `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0` (24 PASS, 0 FAIL). P4-22 is NOT RUN because moving platforms do not exist. No Windows version, actual screenshots or measured FPS were supplied. This evidence does not transfer to the Phase 4.1 visual revision.

| Requirement | Phase 4.1 checkpoint status |
| --- | --- |
| F01–F10 | Accepted Phase 4 functionality preserved in source; Phase 4.1 graphical regression pending. |
| F11 | Pursuit/detection planned after visual approval. |
| F12 | Level 1 sprite art/animation and parallax improved; audio and 2/3 level art pending. |
| F13 | Static hazards retained; moving platforms pending. |
| F14 | Guardian optional and unimplemented. |
| Q01 | Phase 4 Windows clean CI passed; Phase 4.1 CI pending on its new commit. |
| Q02–Q04 | No measured performance or fresh graphical acceptance; original art and licensed font recorded in ASSET_CREDITS.md. |

## Phase 4.1B Level 1 visual revision

The operator provided a real screenshot of the earlier Phase 4.1 candidate and requested another graphics revision. The 24 PASS / 0 FAIL / 1 NOT RUN Phase 4 gameplay results remain attached to `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`. They are not Phase 4.1B acceptance.

| Requirement | Current evidence and limit |
| --- | --- |
| F01–F10 | Preserved gameplay code and automated regression coverage; revised Windows graphical regression pending. |
| F11 | Detection and pursuit remain deferred. |
| F12 | Level 1 has six side-view character poses, distinctive sentry/survivor, neighbor-aware terrain, parallax, compact HUD, optional lighting and visual effects. Audio and Levels 2/3 upgrade remain deferred. Visual acceptance pending. |
| F13–F14 | Static hazards retained; moving platforms, guardian and A* remain deferred. |
| Q01 | [Windows CI](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/48622226645) on implementation commit `2e211ff2f3b5f07e2a1af0f481dc8d1c662645a3` compiled Debug/Release with MSVC 19.44 and SFML 2.6.0 and passed 112/112 CTest per configuration. Independent operator source build and any later final-head CI remain separate. |
| Q02 | Fixed-step display effects; no real FPS measurement. |
| Q03 | Release ZIP from implementation commit was downloaded and audited for executable, assets, DLLs and 32 checksums. Operator graphical launch and clean-machine validation pending. |
| Q04–Q05 | AI-assisted generated art and OFL font credited; module/test explanation in Phase 4.1B technical report. Final assessment pending. |

## Phase 4.1C visual and map acceptance gate

The operator supplied a genuine Phase 4.1B screenshot and conditionally accepted its art direction, while noting that the foreground was faded and the route too flat. This is feedback, not a PASS result for Phase 4.1C. The new map is 80 × 32 with ground y=960, middle y=832 and upper y=704, joined by 64-pixel steps. Movement-only simulation collects all four Level 1 energy cells, rescues the target and reaches the exit, checking geometry penetration, health and camera coverage. F02/F03/F05/F06/F07/F10 remain automated-regression-verified in this revision; graphical checks are pending. F12 has improved display separation, optional glows and settings, but audio and graphical acceptance remain pending. [Windows CI](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/48628146760) on implementation commit `2e1fa7a0462114524f041c197f2e5628cd2e0ab1` passed MSVC Debug/Release and 118/118 CTest per configuration; Q01/Q03 still require final-head package audit and operator graphical launch; Q02 requires a real FPS measurement; Q04 credits remain in `docs/ASSET_CREDITS.md`. F11 pursuit, F13 moving platforms and F14 guardian are deferred. Earlier P4 PASS results belong only to their original commit.

## Phase 4.1D interactive laboratory checkpoint

The operator reported HIGH/LOW visibility and all three Level 1 floors PASS on Phase 4.1C commit `8a76f9928101a8b2184341ab046827e87b759ff0`. No screenshot, Windows version or FPS result was provided. This D0 approval is not D1 graphical acceptance. F06 in the Level 1 slice now requires clear-line, in-range E interaction followed by fixed-step release/recovery and one confirmation; factory/control survivors remain contact-based until a later gate, so full-campaign interactive rescue is pending. F08 adds a basic laboratory hound warning/chase/search/return controller with tile-occluded forward sight; other enemy types, EMP disablement and global AI remain pending under F11. F07 three-level progression and F02/F03 physics remain under regression. F12 uses a newly generated captive/recovery sprite sheet with honest asset credits; manual animation quality pending. Q01/Q03 require final D1 Windows CI and package audit; Q02 requires an actual FPS measurement.

## D2 current acceptance scope

D1 commit 134cdc19540b766c6af20978429e54d19b4e033d has partial operator evidence only. E released chains, the survivor stood and stayed there. The operator requested simpler rescue and a harder laboratory. D2 replaces the E contract.

F01–F10 now require immediate once-only contact credit, 2/2/3 rescue gates, health capped at three, repair, mission totals and reset. F11 covers independent bounded hounds and temporary EMP shutdown in Level 1. F12 includes ten cues, music and automatic evacuation. F13 includes a horizontal one-way shuttle, timed barrier and moving motor. F14 remains deferred. Q01/Q03 require the final Windows run and package check. Q02 is unmeasured. Q04/Q05 evidence is in the credits and course mapping. Run the [D2 checks](PHASE4_1D2_WINDOWS_LAUNCH.txt) for manual acceptance. All D2 graphical and listening results remain NOT RUN.

## Phase 4.1E campaign update

The operator reported “all passed” for the D2 gameplay review at 2c0df9d29ea1550a251470ad831f452609b8d9a7. [Previous Windows package](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49291078842/artifacts/16752013046). No per-check results, screenshots, OS version or measurements were supplied. Integrated E acceptance remains pending.

| IDs | Integrated implementation | Evidence still needed |
| --- | --- | --- |
| F01, F09, F10 | Sector briefing, pause, retry, HUD, camera and replay | Windows controls, transitions and legibility |
| F02–F05, F13 | Fixed physics, boarding and carrying, timed hazards and pickups | Human timing and feedback |
| F06, F07 | 2/3/4 contact rescues and 0/1/2 security links gate exits | Integrated playthrough |
| F08, F11 | Patrol, perception, vertical drones and directional scanners | Visual warnings |
| F12 | Three backgrounds, animations, sector loops and effects | Playback and shader fallback review |
| F14 | Guardian shutdown only | Encounter review. No A*, editor or saved highscores |

See [automated coverage](PHASE4_1E_TECHNICAL_REPORT.md). Performance and independent source reproduction remain unverified.

## Phase 4.1E jump follow-up

The operator reported all campaign checks passed at fe8660b62b0bd7e47b6be3eecb7d7e95c60fc8c2, with occasional lag during jumps or landings. No frame timings were supplied. The follow-up build needs a focused retest. Q02 remains pending.

A fixed-step visual probe on an unclamped same-floor jump measured 67.8 px of camera motion before and zero after. Takeoff and landing each show for two ticks, previously seven and six. The view follows new floors, lifts and long drops. Particle bursts now share a draw call. F9 skips muted effect starts. F8 displays the peak frame interval while playing. These are presentation changes. Physics is unchanged and the cause of intermittent frame stalls remains unconfirmed.

## Stacked decks and mission results

F06, F07 and F13 now require two additional lifts in each later sector. F10 and F12 include sector summaries and distinct docking, sector and campaign cues. Input-only routes cover every lift and pickup. Manual checks for this revision and Q02 timing remain open.

## Interface and upper-floor revision

F01/F09/F10 share the results layout for every full-screen state. F12 adds scanner sound transitions. F13 adds timed electrical gates and two jump strips per upper walkway. Graphical, audio and frame-time acceptance remain pending.

## Phase 5 RC1

F01–F13 retain campaign behavior under automated regression. F14 covers only the guardian. Q01 and Q03 have CI and package checks, with external machine reproduction still pending. Q02 remains unverified until measured on the intended Windows PC. Q04 and Q05 evidence includes credits, mapping and the demonstration guide. See [P5 checks](FINAL_ACCEPTANCE_CHECKLIST.md) for remaining operator evidence.

## RC2 course review

RC2 preserves F01–F14 scope. Q04 and Q05 now include the original-slide audit. The practice drill and non-scoring counter have separate manual checks RC2-A through RC2-C.

## Phase 5.2 display review

F01, F02, F09 and Q02 retain their original rules. RC3-A through RC3-C cover Alt+Enter and the V display setting, pause, HUD alignment, progress and audio continuity.
