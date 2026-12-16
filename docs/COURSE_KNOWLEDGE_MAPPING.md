# Course knowledge demonstrated by RoboRescue

For the frozen v1.0.0 baseline, see [current implementation](TECHNICAL_REFERENCE.md), [academic traceability](ACADEMIC_COMPLIANCE_AUDIT.md) and [acceptance history](ACCEPTANCE.md). Earlier milestone entries retain their original scope.

The teacher asked “Try using what we have learned throughout the semester to create the game.” See the [original slide index and corrective audit](ACADEMIC_COMPLIANCE_AUDIT.md) for exact slide positions, inspected diagrams and limitations. Lecture 1 discusses originality, implementation steps, rules and scene effects. The student should explain and demonstrate the work directly. Codex assisted with code, tests, documentation and audio synthesis. Generated artwork is identified in ASSET_CREDITS.md. No instructor approval of AI assistance is assumed.

Paths below are relative to src/core unless specified. Test references are CTest names. Simulation tests do not verify sound or pixel quality.

| Lecture and exercise | Taught concept | Feature | Source and function | Principle | Demonstration | Test | Status |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1, screen and RGB drawing | Drawing and game rules | Window and HUD | Game.cpp Game::run, LaboratoryVisuals.cpp hud | Fixed updates, render after catch-up | Start and show power | p3_mission_start | Implemented, display pending |
| 2, free fall | Gravity | Jump arc | ../entities/Player.cpp Player::step | Add 980/60 to vertical speed then divide speed by 60 for displacement | Jump a 64 px step | p4_multifloor_jump_budget | Tested |
| 2, jumping obstacles | Collision | Wall and hazard contact | TileMap.cpp intersects, Player::step | AABB needs overlap on both axes. Resolve X then Y | F8 at a wall | d2_dash_wall | Tested |
| 2, moving obstacle | Speed and reversal | Sliding motor | Machinery.cpp Rail::advance | Add speed times step, clamp and reverse at an endpoint | Watch the motor below the shuttle | d2_rail | Tested |
| 2 slides 14–15 and 3 slide 4, random speed | Random generation | Motor variation | Machinery.cpp Machinery constructor | mt19937 seeded with 4102, 36 plus remainder modulo 13 gives 36–48 px/s | F8 shows seed, restart reproduces motion | d2_seed, d2_invalid_path | Tested |
| 3, Breakout | Indexed arrays and batch drawing | Text tiles and cached geometry | TileMap.cpp fromText and at, LaboratoryVisuals.cpp prepare | Row y then column x, multiply by 32 for pixels | Compare map and F8 boxes | p4_multifloor_geometry | Implemented |
| 3, Going down 100 levels | Platforms, health and gifts | Repair and shuttle | World.cpp step, ../entities/Player.cpp step | Clamp HP at three. Add deck displacement while grounded and test descending foot crossing | Ride the deck, collect kit after damage | d2_repair, d2_carry | Horizontal and vertical tested |
| 4 (2026), Bomberman and Tank Battle | Maps, barriers, special abilities | Timed gate and power | Machinery.cpp phase, World.cpp useAbilities | Cycle modulo 240. Reject low power or cooldown, spend once on an edge | Wait at gate, Shift and F | d2_barrier, d2_insufficient, d2_cooldown | Tested, abilities are extensions |
| 4, Bubble Bump and Aircraft War | Autonomous entities and timing | Hounds | EnemyPerception.cpp houndCanSee, Interaction.cpp unobstructed, World.cpp advanceHound | Forward distance and vertical bounds, traverse crossed tiles, then patrol, suspicion, pursuit, search and return | Approach one hound, pulse it and watch recovery | d1_hound_fsm, d2_emp, d2_emp_wall | FSM and pulse are project extensions |
| 5, animation | Picture sequences | Captive extraction | Survivor.cpp step, LaboratoryVisuals.cpp objects | Select one of six rectangles by elapsed time. Remove after one second | Touch and keep walking | d1_keep_moving, d1_pause_timer | Timing tested, visual pending |
| 5 and 7, transparent pictures | Alpha blending | PNG sprites and beam | LaboratoryVisuals.cpp anchored and objects | Standard blend uses alpha times source plus one minus alpha times destination | Watch beam against machinery | visual_asset_manifest | Visual pending |
| 5 and SFML basics, music | Resource playback | Cues and loop | Audio.cpp Audio constructor, update and music | Load once, play on changes, sounds destroyed before buffers | F9 mute, F10/11 volume | rc_detection and campaign_scanner_audio check events | Listening pending |
| 6, moving layers and snow | Parallax and particles | Lab depth | LaboratoryVisuals.cpp background, VisualDynamics.cpp ParticleSystem::step | Camera x times 0.24 and 0.31, limited by texture extent. Expire particles by time | Walk and collect a cell | visual_particles_expire, visual_camera_bounds | Display pending |
| 7, Match Man slide 21 | Reachable landings, items, three levels | Sequential sectors | MissionSession.cpp step and advance, World.cpp step | Count each contact once, unlock when count equals map targets | Rescue 2, 3 and 4, then replay | p4_all_rescues, p4_victory_replay | Authored maps, differentiated enemies and input-only routes |
| 2 slide 14, avoidance counter and extended mission score | Scoring and counters | Mission results | include/roborescue/World.hpp Statistics::score, MissionSession.cpp advance | 500 per rescue, 50 per cell, 25 per kit, 1000 per exit. No repeated crossing points | Pause and restart | d2_no_farming, d2_statistics | Tested |
| 8, Python basics | Iteration and conditions | Structural checks | scripts/validate_maps.py validate | Scan rows, group symbols and test two-column clearance | Run python scripts/validate_maps.py | CI validation and d2_basic_route | Tested, routes checked separately |
| SFML basics, window and input | Events and rendering | Keyboard, lighting | Game.cpp Game::Game and handleEvents, InputState.cpp setJump, SceneRenderer.cpp finish, LaboratoryVisuals.cpp render | Shade scenery first then draw actors at original contrast | F1 HIGH and LOW | visual_shader_fallback | GLSL is a project extension, RC2 visual review pending |

The exercises motivate the design. Shader lighting, tile ray traversal, fixed-step scheduling, dash, EMP, state machines and automated route replay are independent adaptations. Practice.cpp implements a finite version of the examples on 3 slides 22–24 and 7 slide 21. Required geometry stays authored for reproducible accessibility.

## Phase 4.1E campaign update

The teacher’s instruction was “Try using what we have learned throughout the semester to create the game.”

- Lectures 1–4 and SFML basics. Toggle F8, jump against the Factory step and watch vertical speed, coordinate changes and rectangle contact. Restart to show repeatable motor speed from seed 4102. Explain the map as rows of characters and enemies as independently updated objects.
- Lectures 5–7. Show the three scrolling backgrounds, transparent robot animation, sector loops and separate foreground. Ride a Factory lift and cross a scanner in Control. Relate consecutive reachable landings, enemies, collectibles and three different scenes to Lecture 7’s Adventure of Match Man exercise.
- Lecture 8 slides 33–36. Demonstrate scripts/course_gate_demo.py and the green, amber and red cycle. Run python scripts/validate_maps.py and python scripts/test_validate_maps.py to demonstrate parsing, sets, iteration and invalid cases.
- Independent extensions include the shader passes, perception state machine, occlusion, dash, EMP, security sequence and automated input routes. The [algorithm index](PHASE4_1E_TECHNICAL_REPORT.md) connects these to source, demonstrations, tests and limits. No course credit or instructor approval is inferred.

## Phase 5 RC1

| Lecture and exercise | Implementation and principle | Show in class | Coverage |
| --- | --- | --- | --- |
| SFML basics, keyboard | src/core/Game.cpp handleEvents and InputState.cpp setJump/consumeJump latch only the rising edge | Hold Space, release and press again | p2_held_jump, focus_loss, rc_edges |
| 3, platform exercise | src/core/Machinery.cpp Lift::step clamps y to endpoints and reverses before crushing | Ride up and pause | campaign_lift_ceiling, campaign_lift_pause |
| 5, image sequences | src/core/VisualDynamics.cpp VisualAnimation::step and frame choose a rectangle by state and elapsed time | Watch takeoff, descent and landing | visual_jump_poses |
| 6, scrolling scenery | src/core/LaboratoryVisuals.cpp render and background subtract the camera from world coordinates. Offset distant layers by a fraction of travel | Walk past lab machinery with F8 | visual_vertical_camera, visual_jump_camera |
| 7, Adventure of Match Man | src/core/MissionSession.cpp advance, World.cpp ready and step combine rescue counts, links and exit overlap | Use E in Factory and reach Victory | p4_repeat_campaign, rc_boarding |
| 8, Python loops | scripts/validate_maps.py validate checks row strings, clearance, shaft endpoints and gate symbols | Run the invalid fixtures | scripts/test_validate_maps.py |

RC1 telemetry, shader fallback, EMP, timed security links, F8 sampling and CI are project extensions. RC2 references the original presentations. The [guide](TECHNICAL_DEMONSTRATION_GUIDE.md) gives the speaking examples.
