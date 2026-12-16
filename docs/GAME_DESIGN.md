# Game design — working specification

For the frozen v1.0.0 baseline, see [current implementation](TECHNICAL_REFERENCE.md), [academic traceability](ACADEMIC_COMPLIANCE_AUDIT.md) and [acceptance history](ACCEPTANCE.md). Earlier milestone entries retain their original scope.

## Core loop

From the menu, choose Start or Instructions. In each level, guide the robot over platforms, avoid hazards and enemy contact, collect energy cells when needed, rescue every stranded robot, then touch the exit. An incomplete objective keeps the exit locked and displays remaining rescues. Zero health opens Game Over; Restart resets that level. Completing Level 3 opens Victory.

## Controls and feedback

Planned keyboard controls: A/D or Left/Right to move, Space to jump, Esc to pause/resume, Enter to confirm menu selection and R to restart from Game Over. Show controls in game and in the README once implemented. HUD shows health, energy, rescues remaining and current level. A collision or pickup needs visible feedback; sound is supplementary, so progress must remain readable without audio.

**Phase 1 exception:** only A/D and Left/Right movement is implemented; Escape closes the prototype. Jump, pause and other controls remain future design, not current behavior.

**Phase 2 prototype:** A/D or Left/Right moves, Space jumps on a fresh press while grounded, R resets the laboratory test map, and Escape closes. A horizontal camera, solid tiles, hazards and energy pickups are active. There is no menu, pause, enemy, rescue or exit yet. The HUD shows health and energy; zero health freezes simulation with a restart prompt.

## Provisional tuning values

All values below are design defaults to validate through play, not tested final balances. Tile size 32 px; simulation 60 updates/s; horizontal speed 180 px/s; jump velocity -390 px/s; gravity 980 px/s²; player starts with 3 health and 50/100 energy. Damage has 1 second of invulnerability. An energy cell adds 25 up to 100. Jump does not consume energy in the first playable slice; energy can power a later optional mechanic only if it adds clear gameplay. Otherwise energy is a collected score resource, never an unexplained gate.

These values are implemented in Phase 2; their play balance still awaits graphical acceptance. The laboratory test map is 64 × 23 tiles (2048 × 736 px), wider than the 1280 × 720 viewport. Theoretical jump height is 390²/(2×980) = 77.6 px; same-height airborne time is 2×390/980 = 0.796 s, yielding 143.3 px at 180 px/s. Elevated platforms in this test map are 64 px above the ground; gaps are 96 px across. Deterministic tests reach the first platform and traverse the map end to end; human graphical play is still pending.

## Levels

| Level | Theme | Mechanics introduced | Completion |
| --- | --- | --- | --- |
| 1 — Laboratory | Damaged lab | Movement, jump, fixed platforms, two rescues | Rescue both then reach exit. |
| 2 — Factory | Industrial machinery | Moving platform, hazard tile, patrolling enemy, two rescues | Rescue both then reach exit. |
| 3 — Control center | Underground facility | Pursuing enemy and more complex platform layout, three rescues | Rescue all, avoid guardian or complete a simple encounter, reach exit. |

Level 3 guardian behavior is a planned enhancement; the exit route must remain completable if a boss encounter proves too expensive. Each map must provide a traversable path and a reachable rescue target; verify reachable platforms by play rather than relying on visual appearance.

## Rules and state transitions

`Menu -> Playing -> Paused -> Playing`, `Playing -> GameOver -> Playing`, and `Playing -> LevelComplete -> Playing(next level) -> Victory`. Returning to Menu should not resume a half-reset mission by accident. Reloading a level resets player, pickups, rescues, enemies and camera. Death takes precedence over an exit touched on the same simulation step. Escape from pause returns to play; window close exits safely from every state.

## Art and sound direction

Use readable robot silhouettes, distinct hazard colors and industrial backgrounds that do not obscure platforms. Prefer simple original geometric art until gameplay works. Add sprite frames, parallax and audio only after the core loop passes acceptance checks. Log asset origin, creator, URL and license before importing external files.

## Accessibility and clarity

Do not use color alone to communicate health, damage or a locked exit. The HUD uses text or icons plus colors. Provide a visible pause state and an instructions screen; keep challenge readable at the intended 1280×720 design resolution and test smaller window sizes before locking the release.

## Phase 3 single-mission prerequisite

The new `mission_lab.txt` is a 48 × 23 laboratory mission separate from the mechanics regression map. It has one stranded robot, three energy cells, one patrol, two hazards and one locked exit. Enter starts from menu; I displays instructions; Backspace returns to menu. P pauses/resumes, R restarts the current mission, M returns to menu, and Escape retains the accepted prototype behavior of closing the app. The HUD shows HP, ENERGY and RESCUES 0/1; the door labels itself LOCKED or OPEN. At zero HP the mission freezes until R or M. Enter from completion replays. Phase 3 has no next level or Victory state. This control exception keeps Escape shutdown from Phase 1/2 and uses P for pause. The mission begins with 3 HP/50 energy, and restart restores those values plus player, targets, pickups and patrol. Energy is collectible only, never an exit gate.

## Phase 4 implemented rules

Three production maps are loaded in sequence: LABORATORY (one rescue), FACTORY (two rescues and a 64 px floor gap), CONTROL CENTER (three rescues and two 96 px gaps). All required targets and energy cells are accessible in fixed-step movement-only test routes. The door labels itself LOCKED until the local rescue count is complete. Enter from a level completion screen loads the next map exactly once. Completing Level 3 enters Victory; Enter there replays from Level 1. R restores the current level's initial HP 3/energy 50 and its objects; each new level starts with HP 3/energy 50. M resets the mission to the menu and Level 1. Escape still exits as accepted previously; P pauses/resumes. Moving platforms and pursuit are deferred. Player, rescue and enemy pixel sprites share an original runtime-generated texture atlas; the collision box does not follow decorative sprite pixels. Parallax at 0.2×/0.5× camera motion affects rendering only.

## Phase 4.1 visual checkpoint

Level 1 alone adopts a grounded graphite-and-crimson laboratory style with actual PNG character sheets (96 × 128 frame), metal tile variants, a cinematic lab plate, three authored parallax layers, small bounded visual effects and a font-based HUD. Artwork does not modify the 56 × 72 player hitbox, fixed simulation step or input. This slice is awaiting operator visual approval; Levels 2 and 3 still use Phase 4 art. Enemy pursuit, dash, moving platforms, terminals, guardian, audio and ranking are future design proposals, not current gameplay.

## Phase 4.1B Level 1 visual revision

The Level 1 approval candidate now uses six side-view player poses, a dark quadruped sentry, a damaged wheeled survivor, contiguous terrain modules, physical machinery and duct planes, and a compact HUD. Cached tile quads, fixed-step visual animation and particles and optional shader lighting improve presentation without changing the collision box, movement or mission. F1 selects High/Medium/Low and F2 suppresses particle drawing. Actual Windows visual approval and frame-rate measurement are pending; Levels 2/3 retain the accepted Phase 4 presentation. See `docs/PHASE4_1B_TECHNICAL_REPORT.md`.

## Phase 4.1C vertical laboratory

Level 1 adds a long middle walkway and upper gallery, joined by accessible 64-pixel steps and descending exits. Four energy cells occupy different elevations; the rescue target sits on the upper gallery. A vertical 1.17× camera follows the fixed-step movement without affecting collision. The background lighting is separate from full-contrast terrain/actor rendering. Visual acceptance on the revised Windows executable is pending.

## D1 historical interaction (superseded)

A malfunctioning facility security network has detained ordinary service robots. A specialized rescue unit enters the laboratory, finds one restrained robot on the upper walkway and presses E at a clear-range prompt to release it. The mechanical lock opens over 1.0 s; the unit then recovers over 0.8 s, stands and remains visible before its rescue count updates. Leaving the interaction range or taking damage while unlocking restarts the attempt; recovery itself is committed. The laboratory hound guards the approach with forward tile-occluded sight and warning/pursuit states. Levels 2/3 still use contact rescue until separately approved. Later distinct rescues, tactical abilities and guardian are design intentions only.

## Current D2 rules

Touch any captive to receive 500 points immediately. The laboratory shows a one-second extraction, with no E press, wait or follower. Rescue 2, 2 and 3 units in order. Cells grant 25 power and 50 points. A repair grants one HP up to three and 25 points even when full. Each exit grants 1,000 once. No obstacle bonus. Restart discards that level’s statistics. Menu and replay reset the campaign.

Lab controls are Shift for a 9-tick dash at 450 px/s (20 power, 48-tick cooldown) and F for a 140 px pulse (25 power, 300-tick cooldown). Disabled hounds cannot damage for 180 ticks. Dash gives no immunity. Starting power is 50, capped at 100. The shuttle crosses above the motor. Only LIVE damages at the timed gate. See the D2 launch guide for the full controls.

## Phase 4.1E campaign update

The player recovers research units in the laboratory, restores access through the assembly line and shuts down central security to reach the last captive. All sectors retain touch rescue, 20-power dash and 25-power EMP. Neither ability is required. E operates a visible terminal within 74 px. The first link removes the electrical barrier. The last opens the door and in Control shuts the guardian down. Completion needs all links and captives. Score = 500 per rescue + 50 per cell + 25 per kit + 1000 per sector. Maximum 8675.

Map additions include V for a vertical lift, S for steam, D for drone, A for armored guard, U for scanner, T for terminal, | for a security door and G for the guardian. The [guide](PHASE4_1E_WINDOWS_LAUNCH.txt) describes safe crossings.

## Stacked decks and mission results

Two W lifts connect three overlapping decks at the end of each later sector. Wait against the right wall, jump aboard at the low stop and walk left at the top. Rescue the final unit. Take the left lift and travel right to the last cell and exit. Each new walkway adds one electrical strip. The score ceiling is unchanged.

## Interface and upper-floor revision

Each upper deck now requires two jumps over live strips and a timed crossing through a Z emitter. The Control roof has a second emitter. SAFE allows passage. WAIT warns for 60 ticks before 70 damaging ticks. The menu, briefing, pause and failure panels use the results layout.

## Phase 5 RC1

RC1 freezes all three layouts, 56 × 72 hitbox, 32 px grid and existing scores. No mandatory ability use. A new pursuit cue, electrical activation and guardian warning complement existing scanner cues. Brackets trim music, F8 shows frame diagnostics and F12 exports them. The [controls](RC1_CONTROLS.txt) cover all keys.

## RC2 course review

Motor height varies from 24 to 32 pixels. A clean sweep crossing counts once per sector without changing score. Practice.cmd selects an independent seven-board drill.
