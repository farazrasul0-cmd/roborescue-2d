# Week 14 — Phase 4 three-level prototype

## Objectives and completed work

Extend the accepted Phase 3 rescue mission into three sequential playable levels with distinct visuals, repeatable victory, automated route verification and a Windows acceptance package. The production maps are `level1_laboratory.txt`, `level2_factory.txt` and `level3_control.txt`; the Phase 2/3 maps remain regression resources. The mission requires 1, 2 and 3 rescues respectively. Levels 2 and 3 include wider jumps, hazards, energy pickups and patrols. Existing 56 × 72 px hitbox, 32 px tiles and 1/60 s simulation step remain in force.

## Technical implementation

`MissionSession` validates each level and owns ordered progression. The exit unlocks after all rescues in its level, and entering it advances to the next level or the final Victory screen. Enter replays from Level 1 after Victory. R restarts the current level, and M resets the campaign to Level 1. Each level starts with 3 HP and 50 energy. The display-only `Animation` component advances in simulation steps, selecting idle, run, jump, fall and damage. `Art` generates an original pixel atlas once at runtime; the game draws player, rescue, patrol, energy, hazard and door sprites from it. Background silhouettes use camera offsets at 0.2× and 0.5× for parallax. The fixed HUD reports active level, health, energy and rescue progress. All image art is original and generated in code; see `docs/ASSET_CREDITS.md`.

## Validation and test results

The deterministic movement-input routes in `tests/Phase4Tests.cpp` exercise all three maps, all rescues and energy cells, level transitions, restart and Victory. They do not teleport the player. Phase 1–3 regression tests remain registered. Windows CI is configured to build and test Debug and Release, inspect dependencies, checksum the package and upload `RoboRescue-Phase4-Windows-x64`. The CI run and artifact should be checked on the final PR head; a configured workflow is not itself a successful Windows build. No Phase 4 graphical acceptance result or screenshot has been provided; P4-01 through P4-25 remain NOT RUN. Optional moving platforms (P4-22) and pursuit are deferred.

## Operator evidence received

The operator reported Phase 2.1 P2-05 and all five energy cells PASS on `65633598cf0281f0fc87808acac9b5e445549eae`, and Phase 3 P3-01–P3-18 all PASS on `af1a27a80104e52c42b54f1d3b646301dc7727de`, with no failures. The Windows version and screenshots for these retests were not supplied. These results belong to their stated commits and are not transferred to this revision.

## Problems, limitations and next milestone

The original third-level exit could be crossed while airborne without landing in its overlap region. It was placed near the right boundary, and a movement-only route now reaches it after landing. The revised maps retain patrol and hazard testing while leaving a survivable route. No performance measurement or manual visual verification has been made. After Phase 4 graphical acceptance, Phase 5 can consider optional moving platforms, more presentation polish and final packaging; none is implemented here.

## Phase 4 acceptance and Phase 4.1 continuation

The operator subsequently reported P4-01–P4-21 and P4-23–P4-25 PASS (24 PASS, 0 FAIL), with P4-22 NOT RUN, on Phase 4 commit `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`. The operator judged the functional prototype visually too basic. Phase 4.1 creates a **Level 1 visual approval candidate** with PNG artwork, atmospheric background, authored parallax layers and font-based UI. It deliberately leaves Levels 2/3 and advanced gameplay unchanged until visual approval. A newer Windows build and graphical evaluation must be recorded separately; none is inferred from the older PASS report. See `docs/PHASE4_1_TECHNICAL_REPORT.md`.

Phase 4.1 candidate Windows CI on commit `be9a5366458d0b10cebf199f3954b338d6fbc3b2` compiled Debug and Release with MSVC 19.44.35230/SFML 2.6.0 and passed 99/99 CTest in each. Its artifact was downloaded and audited for the executable, assets, runtime DLLs and 32 checksums. This evidence belongs to that commit; the final documentation commit requires a separate run. No graphical launch or performance measurement was performed.

## Phase 4.1B graphics follow-up

The operator launched the first Level 1 candidate at `d58cea5c97e971443998060c10e9a5b6b4a79f80`, supplied a genuine screenshot and asked for more advanced graphics. The screenshot is preserved at `docs/evidence/phase4_1_before.webp`. The revision replaces the similar front-facing figures with side-view robot poses, dark quadruped sentry and wheeled survivor, joins terrain tiles through neighbor-aware UV selection, adds physical lab machinery and overhead ducts, compact mission HUD and optional composited lighting. Animation, particles and camera are display state separate from mission physics. All new art is AI-assisted and documented in `docs/ASSET_CREDITS.md`.

The existing 99 regression cases remain and 13 display/topology/asset tests have been added. Local and Windows CI results must be attached to the final revision commit; no result for an earlier commit is transferred. The previous screenshot is evidence of the problem, not a screenshot of the revised build. Graphical behavior, output quality and FPS remain pending operator Windows review. Levels 2/3, moving platforms, pursuit, audio and Phase 5 were not started. See `docs/PHASE4_1B_TECHNICAL_REPORT.md` and the new Windows launch guide.

Phase 4.1B implementation commit `2e211ff2f3b5f07e2a1af0f481dc8d1c662645a3` passed local GCC 14.2 C++17 tests 112/112. [Windows CI](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/48622226645) compiled Debug and Release with MSVC 19.44.35230 and pinned SFML 2.6.0, passed 112/112 CTest in each configuration, audited runtime DLLs and uploaded the Release artifact. The ZIP was downloaded: 33 members including an MZ executable, three production maps, revised art and shader, ten app-local VC runtime DLLs, BUILD-COMMIT and 32 verified checksums. No graphical launch or FPS test was performed. If this report is committed separately, check CI against the new final head.

## Phase 4.1C readability and multi-floor follow-up

The operator launched Phase 4.1B, supplied a genuine screenshot (`docs/evidence/phase4_1b_before.webp`) and conditionally accepted its direction while reporting a faded gameplay foreground and mostly flat route. The shared background/world shader reduced already dark foreground colors to ambient 0.68 on High. Phase 4.1C separates background compositing from full-contrast gameplay, adds platform edge highlights and visual support beams, actor rim/sensor accents, amber/red object markers, settings and a 1.17× vertical camera. The revised 80 × 32 laboratory has middle/upper walkways connected by 64-pixel risers. The fixed-step jump rises about 74.37 px; a legitimate movement route collects four cells, rescues the target and exits. Local GCC 14.2 C++17 tests passed 118/118. Windows CI, package audit, after screenshot and operator graphical acceptance must be recorded against the final commit separately. Levels 2/3 and Phase 5 remain outside this gate.

Phase 4.1C implementation commit `2e1fa7a0462114524f041c197f2e5628cd2e0ab1` passed [Windows CI](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/48628146760): MSVC 19.44.35230 Debug/Release, 118/118 CTest per configuration and Release package upload with ten app-local VC runtime DLLs. A final hazard-sprite bounds correction follows; CI and ZIP inspection for its final head are separate. No Phase 4.1C graphical screenshot or FPS result exists yet.

## Phase 4.1D D1 interactive rescue follow-up

The operator reported Phase 4.1C HIGH/LOW visibility and all three Level 1 floors PASS on `8a76f9928101a8b2184341ab046827e87b759ff0`; no screenshot/Windows version/FPS was supplied. D1 adds a laboratory E-key interaction within 76 px and clear tile line, a 1.0 s interruptible restraint release, 0.8 s recovery and exactly-once confirmation. A new AI-assisted six-cell sheet shows the chained, unlocking, recovering and standing survivor. The hound gains forward sight, warning, pursuit, search and bounded return. Levels 2/3 retain their accepted contact-rescue rules. Local GCC 14.2 C++17 tests pass 131/131, preserving 118 previous cases and adding 13 D1 cases. Windows CI, ZIP audit and D1 graphical acceptance remain pending on its final commit. No dash/EMP, guardian, moving platform, audio or Phase 5 work has begun.

## D2 follow-up

On D1 134cdc19540b766c6af20978429e54d19b4e033d the operator saw chains release and a standing unit remain. No full D1 acceptance was reported. The teacher requested “Try using what we have learned throughout the semester to create the game.” D2 restores automatic rescue, adds a shuttle, active hazards, skills, score and sound, and maps exercises to code. Local GCC 14.2 passed 150 cases. Both ordinary and tactical routes reached both targets, all five cells and the kit without damage. Python validated three maps. Windows run evidence belongs to PR #6. D2 screenshots, listening, balance and operator approval remain pending before 4.1E.

## Phase 4.1E campaign update

The operator reported “all passed” for the D2 gameplay review at 2c0df9d29ea1550a251470ad831f452609b8d9a7. [Previous Windows package](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49291078842/artifacts/16752013046). No per-check results, screenshots, OS version or measurements were supplied. Integrated E acceptance remains pending.

The goal was to bring both remaining sectors up to the laboratory standard. Shared physics and presentation now serve all three. A 128 px rise exceeds the 74 px jump, so the new sectors use moving lifts with safe low boarding stops. Timed vents, surveillance and console-controlled access add difficulty without requiring energy. The old fixed objective totals would have allowed premature exits. Map counts and security state now determine clearance.

Local GCC simulation runs passed 165 cases, including complete play and replay. Python accepted three maps and rejected 13 invalid examples. See the [technical report](../PHASE4_1E_TECHNICAL_REPORT.md) for routes and the Windows workflow for build evidence. Audio quality, visual legibility and difficulty await operator feedback. No E gameplay captures or performance measurements are available.

## Phase 4.1E jump follow-up

The operator reported all campaign checks passed at fe8660b62b0bd7e47b6be3eecb7d7e95c60fc8c2, with occasional lag during jumps or landings. No frame timings were supplied. The follow-up build needs a focused retest. Q02 remains pending.

A fixed-step visual probe on an unclamped same-floor jump measured 67.8 px of camera motion before and zero after. Takeoff and landing each show for two ticks, previously seven and six. The view follows new floors, lifts and long drops. Particle bursts now share a draw call. F9 skips muted effect starts. F8 displays the peak frame interval while playing. These are presentation changes. Physics is unchanged and the cause of intermittent frame stalls remains unconfirmed.

## Stacked decks and mission results

The prior screen showed dense statistics over an active HUD. The new design separates results from play. Factory and Control now double back over the same footprint with independent stops for recovery and evacuation. Local input routes reached both roofs without damage. No new visual or audio acceptance is claimed.

## Interface and upper-floor revision

Operator screenshots showed older menu and failure panels over the HUD. Both now share the results layout, as do briefing and pause. Scanner state changes trigger three sound cues. Each upper walkway gained a second jump strip and timed gates. Local tests passed 172 cases. Manual visual and listening review is pending.

## Phase 5 RC1

The last 4.1E reference was aa5e452461de2cd03d911d9ccff2b74a7054c0da. “done. next?” authorized Phase 5. No detailed manual results were supplied for that commit. See [Week 15](WEEK_15.md).
