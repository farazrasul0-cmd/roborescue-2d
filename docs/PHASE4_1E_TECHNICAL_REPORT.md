# Phase 4.1E | Integrated rescue campaign

The operator reported “all passed” for D2 at 2c0df9d29ea1550a251470ad831f452609b8d9a7. [Reference build](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49291078842/artifacts/16752013046). That report gave no individual results or measurements. E needs its own [Windows review](PHASE4_1E_WINDOWS_LAUNCH.txt).

## Input-only evidence

The lab map is byte-identical to D2. PhaseD2Tests.cpp and CampaignRoute.hpp drive keys from spawn, observing coordinates and device phases. Ordinary runs start with zero power and use no abilities. Tactical runs start at 50 and use one dash and one EMP. E activates consoles in both routes. These are simulated ticks, independent of rendering.

| Sector | Foot elevations on main route (px) | Ordinary / tactical ticks | Rescue / cell / kit | Score |
| --- | --- | --- | --- | --- |
| Lab | 960, 832, 704, back to 832 via steps | 1064 / 1051 | 2 / 5 / 1 | 2275 |
| Factory | 1024, 896, 832, 768 | 1509 / 1509 | 3 / 7 / 2 | 2900 |
| Control | 1024, 960, 896, 768, 640 | 2567 / 2567 | 4 / 9 / 2 | 3500 |

All six finished with zero damage. Waiting for timed machinery can erase a dash advantage. The continuous campaign test also checks scoring, completion and replay. One successful schedule demonstrates reachability. Human timing, arbitrary backtracking, audio, rendering and frame rates require separate review.

## Demonstration and source index

| Source and principle | Demonstration | Test and limit |
| --- | --- | --- |
| src/core/Game.cpp Game::run and src/entities/Player.cpp Player. Update velocity by 980/60 then position by velocity/60 from -390. Sum the 23 ascending steps for 74.37 px. Axis-separated boxes use 56 × 72 px against 32 px tiles. | F8, tap Space, climb a two-tile step. | p4_multifloor_jump_budget. A 128 px step needs transport. |
| src/core/Machinery.cpp Rail and Lift. Move by speed times dt, clamp and reverse. Decks travel 128 px vertically at 60 px/s, wait 60 ticks and reverse before carrying a rider into a tile. | Stand on the low deck at Factory x1024. Let it return. | campaign_lift_cycle, lift_ceiling, lift_pause and d2_carry. One-way boarding, authored shafts only. |
| Machinery::advance and World::step. Wrap a 240-tick counter. Steam offsets the clock by 90 ticks. Contact checks use live fields. Seed 4102 drives mt19937 motor speed from 36 to 48 px/s. | Watch the motor on retry and wait at the vent. | campaign_seed_replay and d2_barrier. No randomized topology or goals. |
| src/core/World.cpp World::advanceHound. Per-entity state and tile sight checks bound pursuit. Guards move slower. Drones adjust altitude with collision checks. Scanners alternate facing, warn for 1.25 s and discharge for 0.75 s before recovery. | Trigger detection, break sight, pulse the scanner and wait for recovery. | campaign_drone, guard, scanner, scanner_emp. Local perception only, no pathfinding. |
| World::step and InputState. Edge-triggered abilities debit power with cooldowns. Contact credits once before cosmetic evacuation. | Keep moving through a captive, then pulse a guard. | d2_no_farming, dash_wall, emp_wall and tactical routes. EMP requires visibility. |
| World::nearbyTerminal and security. Euclidean range at most 74 px plus clear sight. Set a single flag, remove the barrier and unlock TileMap when all flags are set. | Press E from afar, then close. Inspect the second door before and after the last switch. | campaign_terminal_wall and door. Switches are one-shot per attempt. |
| World::coreState. Approach starts a 300-tick cycle of 75 warning, 60 active and 165 cooling ticks. Only the active 64 × 96 field damages. | Cross during cooling and use the second console. | campaign_guardian. Stationary timed defense, no combat health bar. |
| src/core/MissionSession.cpp MissionSession and World.hpp score. Add completed levels once. Score = 500R + 50E + 25H + 1000 per evacuation. | Retry Factory, finish Control and press Enter. | p4_restart_level and p4_victory_replay. Session totals only. |
| src/core/LaboratoryVisuals.cpp prepare, background, objects, hud and src/core/SceneRenderer.cpp finish. Cache autotiles, offset distant art and nearer machinery by different fractions of camera travel, shade scenery before actors. | Compare HIGH and LOW while riding. | Autotile and camera tests cover geometry. Pixels and fallback need manual verification. |
| scripts/synthesize.py and src/core/Audio.cpp Audio. Generate PCM and react to sector and state changes. | Compare loops and toggle F9. | Build and package check resources. Listening quality remains open. |
| scripts/validate_maps.py. Check rectangular grids, marker counts, clearance and sweep extents before building. | Run both Python commands in README. | Three maps accepted and 13 malformed examples rejected. Route tests separately establish movement feasibility. |

Local Linux GCC 14.2 passed 165 simulation cases including 15 new campaign cases. The Windows workflow is authoritative for the packaged executable. See [course mapping](COURSE_KNOWLEDGE_MAPPING.md) and [AI and asset credits](ASSET_CREDITS.md). No E screenshots or FPS observations are claimed. Phase 5 waits for operator approval.

## Phase 4.1E jump follow-up

The operator reported all campaign checks passed at fe8660b62b0bd7e47b6be3eecb7d7e95c60fc8c2, with occasional lag during jumps or landings. No frame timings were supplied. The follow-up build needs a focused retest. Q02 remains pending.

A fixed-step visual probe on an unclamped same-floor jump measured 67.8 px of camera motion before and zero after. Takeoff and landing each show for two ticks, previously seven and six. The view follows new floors, lifts and long drops. Particle bursts now share a draw call. F9 skips muted effect starts. F8 displays the peak frame interval while playing. These are presentation changes. Physics is unchanged and the cause of intermittent frame stalls remains unconfirmed.

## Stacked decks and mission results

This supersedes the original route timings above. Both ordinary and tactical routes rode all three Factory lifts and all four Control lifts. Factory reached 576 and 384 px foot elevations and finished in 3151 ticks. Control reached 448 and 256 px and finished in 4095 ticks. Both routes recovered every pickup with zero damage. The Python validator checks W landing direction and shaft clearance. Review the new results layout, effects and cabin signs in the Windows package.

## Interface and upper-floor revision

Updated routes supersede the preceding timings. Factory took 3267 simulated ticks and Control took 4202 with and without abilities, collecting all rewards without damage. CampaignTests checks scanner events, gate phases, boundary contact and reset. All 172 local cases passed with undefined behavior checks. The validator accepted three maps and rejected 17 malformed fixtures. No new manual results or measured FPS.
