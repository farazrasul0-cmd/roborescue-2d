# Roadmap and evidence ledger

Dates are relative because the official deadline was not supplied. The course roadmap described Weeks 11–15 progress reports and a Week 16 final report; confirm the actual schedule with the instructor.

## Pre–Phase 1 — planning foundation

- [x] Record project concept, scope, success criteria and uncertainty in proposal.
- [x] Specify gameplay loop, controls, tentative rules and three-level plan.
- [x] Define stable requirement IDs, acceptance scenarios and architecture.
- [x] Establish contribution guidance and milestone gates.
- [ ] Confirm official deadline, format, student details and delivery channel with instructor.

The checked items mean documents exist and have been reviewed for consistency; no game code or executable is implied.

## Phase 1 / Week 11 — environment and minimal window

Set up Windows toolchain, pinned SFML 2.6.x, CMake and build instructions. Implement a window, input loop and basic movement. Capture a real launch screenshot and Week 11 report. **Gate:** clean local build; player moves; window closes safely. Record exact commands, machine, dependency provenance and commit SHA.

**2026-11-26 progress:** source, pinned dependency setup, input, fixed-step movement, geometric drawing, eight simulation tests, CI workflow and Week 11 report prepared. GCC compiled and passed eight simulation cases in the available Linux environment. Windows CI configured and built Debug/Release with SFML 2.6.0, passing eight CTest cases in each. Graphical launch, screenshot and manual gate checks remain pending; see `weekly_reports/WEEK_11.md`.

**Acceptance update:** The operator subsequently reported PASS for P1-01 through P1-10 on the packaged Windows prototype. Phase 1 is accepted at prototype scope. Screenshot, exact Windows version and independent local source build were not supplied. The 1280 × 720 configured resolution remains; a separate background capture's 1038 × 614 reading did not establish a defect.

## Phase 2 / Week 12 — platform physics

Add fixed-step jump/gravity, map loading, wall/floor collisions, camera, health and energy. **Gate:** F02–F05 and F10 scenarios checked on a playable map; record failures and fixes in Week 12 report.

**Phase 2 implementation:** fixed-step two-dimensional motion, AABB tile collisions, 64 × 23 laboratory test map, camera, hazard/energy values, reset and HUD are implemented. Local GCC checks and Windows Debug/Release CI pass 46/46 tests each, including a full-route simulation. The Windows artifact was downloaded and inspected, including the executable and map. Graphical P2-01–P2-20 acceptance is tracked in `weekly_reports/WEEK_12.md`; the gate remains open until the operator runs the map.

**Phase 2.1 correction:** On Windows 11, the operator reported 19 PASS, 0 FAIL and P2-05 NOT RUN on commit `179db79dc2f8ea8e45471c6b1ba8169f64f7b1b7`, with an observation about inaccessible energy cells. BUG-002 was traced to two 32 px-high pickup pockets under tiles. The map was revised for 72 px player clearance and an introductory platform; movement-based tests now exercise all five pickups, platform transitions and full route. Graphical acceptance of the revised executable remains a separate open gate. Do not begin Phase 3 until it is reviewed.

## Phase 3 / Week 13 — complete mission

Add enemy patrol, rescue items, locked exit, menu/game-over/restart. Pursuit is conditional on remaining time. **Gate:** complete one mission from menu through exit; no reset or duplicate pickup bug; Week 13 report.

## Phase 4 / Week 14 — level expansion

Build three traversable maps and transition sequence; add factory hazards and moving platform if stable. Add animation/parallax after map validation. **Gate:** a player can finish all levels and reach Victory; Week 14 report.

## Phase 5 / Week 15 — polish and release candidate

Improve HUD, optional audio, balance, regressions, clean Windows package and asset credits. Freeze feature additions. **Gate:** full test matrix recorded, three levels completable, no known blocker; Week 15 report.

## Phase 6 / Week 16 — final submission

Write final report with actual code excerpts, algorithm explanation, screenshots, test results, limitations and references. Prepare slides/demo if required. Verify packaging on a separate environment, then submit through instructor's confirmed channel. **Gate:** compare package contents and format against official instructions; record delivery evidence. Do not create a release or claim submission before verification.

## Evidence to record per milestone

| Item | Minimum evidence |
| --- | --- |
| Implementation | Commit SHA, changed requirement IDs, working feature description. |
| Build | Exact command, OS/compiler/CMake/SFML versions and result. |
| Play test | Test IDs, steps, observed result, date and screenshot/video when relevant. |
| Assets | Filename, creator, source URL, license and changes made. |
| Weekly report | Goals, completed work, technical notes, test evidence, problems and next work. |

## Open decisions

1. Confirm formal course requirements, deadline, report template and submission method.
2. Select an SFML 2.6.x patch version and supported Windows dependency workflow in Phase 1.
3. Confirm the student's details and the exact report language/format.
4. Decide whether optional guardian, pursuit, moving platforms and audio fit after the first complete mission.

## Phase 3 prerequisite gate update

At the Phase 4 prerequisite review, the only remote implementation was Phase 2.1 on draft PR #3; no Phase 3 branch, PR or Week 13 report existed. A separate single-mission Phase 3 acceptance candidate has therefore been prepared. It retains the laboratory mechanics map and adds menu, rescue, exit, patrol, pause and completion. Graphical operator acceptance of this new executable and the revised Phase 2.1 map remains outstanding. Phase 4 levels, sprite animation and parallax must wait for this gate; do not treat automated tests as graphical acceptance.

## Phase 4 implementation update

The operator reported Phase 2.1 introductory landing and all five pickups PASS, and Phase 3 P3-01–P3-18 all PASS with no failures. Exact Windows version and screenshots were not supplied. Phase 4 now has three production maps, sequential transition and final Victory, generated pixel sprites, fixed-step animation and two parallax layers. All required routes pass movement-only simulation; Windows CI and graphical P4 acceptance remain separate gates. Moving platforms and pursuit were deferred so they cannot destabilize the complete three-level path. No Phase 5 work has begun.

## Phase 4.1 visual quality checkpoint

The operator reported 24 applicable Phase 4 PASS, 0 FAIL and P4-22 NOT RUN on `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`, but requested a mature science-fiction visual direction. Prepare a visually redesigned Level 1 candidate on a dependent PR, run Windows CI, package all resources and obtain actual operator visual approval before applying the style to Levels 2/3 or building dash, AI, moving platforms, puzzles and guardian systems. Phase 5 has not started. Acceptance data for the old binary do not validate new visuals.

### Phase 4.1B revision status

Operator feedback on the genuine screenshot of the earlier Level 1 candidate (`d58cea5c97e971443998060c10e9a5b6b4a79f80`) requested more advanced graphics. The Level 1 revision includes distinct character art, continuous terrain, physical layered machinery, restrained composited lighting, HUD and bounded effects. It is a candidate until Windows CI and operator visual testing. Levels 2/3, Phase 5 and proposed gameplay additions remain outside this checkpoint.

### Phase 4.1C Level 1 readability and route checkpoint

Operator feedback on Phase 4.1B requested brighter gameplay elements and meaningful vertical exploration. Level 1 alone now has distinct ground/middle/upper traversable floors and separate background shading from gameplay foreground. Obtain final-head Windows build, package audit and genuine graphical approval before expanding this visual and floor design to Levels 2/3. Moving platforms, puzzles, intelligent pursuit and Phase 5 remain future work.

### Phase 4.1D D1 gate

After the operator-reported Phase 4.1C HIGH/LOW and floor approval, build and review the laboratory E-key captive release, timed survivor state machine and bounded hound intelligence. Keep Factory/Control Center rescue contracts unchanged for this D1 slice. The next gates are D2 tactical abilities and enemy systems after D1 graphical approval, then campaign expansion and final acceptance. Do not infer approval from automated tests or extend the new rescue art to Levels 2/3 prematurely.

## Phase 4.1D2 checkpoint

D1 feedback supersedes the E gate. D2 implements automatic extraction, a harder laboratory, energy abilities, score, sound and course examples. Review the packaged build before 4.1E. Factory elevators, new enemy classes and Control Center redesign remain future work. No Phase 5 or submission approval.

## Phase 4.1E campaign update

The operator reported “all passed” for the D2 gameplay review at 2c0df9d29ea1550a251470ad831f452609b8d9a7. [Previous Windows package](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49291078842/artifacts/16752013046). No per-check results, screenshots, OS version or measurements were supplied. Integrated E acceptance remains pending.

E1 unified gameplay and rendering. E2 added the Factory. E3 added the Control Center. E4 integrated scoring, transition tests and packaging. Stop for the [campaign review](PHASE4_1E_WINDOWS_LAUNCH.txt) before Phase 5.

## Phase 4.1E jump follow-up

The operator reported all campaign checks passed at fe8660b62b0bd7e47b6be3eecb7d7e95c60fc8c2, with occasional lag during jumps or landings. No frame timings were supplied. The follow-up build needs a focused retest. Q02 remains pending.

A fixed-step visual probe on an unclamped same-floor jump measured 67.8 px of camera motion before and zero after. Takeoff and landing each show for two ticks, previously seven and six. The view follows new floors, lifts and long drops. Particle bursts now share a draw call. F9 skips muted effect starts. F8 displays the peak frame interval while playing. These are presentation changes. Physics is unchanged and the cause of intermittent frame stalls remains unconfirmed.

## Stacked decks and mission results

The stacked routes, revised summary and sound effects await a fresh Windows review. The supplied image shows 8675 points and nine rescues on the previous layout. Its build identifier and jump smoothness are unconfirmed.

## Interface and upper-floor revision

Review the unified screens, scanner feedback and revised upper-floor obstacles in the latest Phase 4.1E package. Earlier acceptance evidence applies to its original builds.

## Phase 5 RC1

Phase 5 was authorized by “done. next?” against aa5e452461de2cd03d911d9ccff2b74a7054c0da. This establishes permission to proceed only. RC1 freezes the maps and awaits P5-01 through P5-18. No final approval, merge, publication or Phase 6 submission work.

## RC2 course review

Phase 5.1 adds the course alignment checkpoint. RC1 remains available. RC2 awaits operator review and instructor policy clarification.

## Phase 5.2 display review

RC3 continues the RC2 academic build with display switching and automated jump probes. Manual Windows review remains pending.

RC3.1 restores native maximize and resize. The operator confirmed Alt+Enter and V in RC3 and reported a disabled Maximize button. RC3-D tracks the retest.

## Phase 6 | v1.0.0 release preparation

Operator decision on c19b675e57a060bdbd59eea7419c7768742c2363 — “RC3.1 approved”. The direct descendant integration branch preserves the six development PRs. See [acceptance history](ACCEPTANCE.md), [technical reference](TECHNICAL_REFERENCE.md) and [draft notes](RELEASE_NOTES.md). Main merge, public release and academic submission remain separate pending decisions.
