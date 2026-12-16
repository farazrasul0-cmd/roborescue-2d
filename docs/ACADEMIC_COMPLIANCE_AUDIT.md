# RoboRescue | RC2 classroom review

Baseline 92095344abe2838cb856b071e8fe4b129ed98a93. This is an implementation review, not an instructor decision. The ten original PowerPoint files were opened in presentation order (299 slides). Text was extracted from slide XML. Selected embedded code and diagrams were inspected, including the board initialization on 3:22, the block grid on 4A:10 and the SFML window and input examples. This does not cover every image, recording, animation, spoken instruction or speaker note. Numbers below are slide positions, including title pages.

## Evidence index

| Key | Original file | Selected image examined |
|---|---|---|
|1|Practices in Software Development-1.pptx|30 circle|
|2|Practices in Software Development-2.pptx|12 obstacle|
|3|Practices in Software Development-3.pptx|8 grid, 22 random boards|
|4A|Practices in Software Development-4 2026.pptx|10 blocks|
|4B|Practices in Software Development-4.pptx|15 enemy placement|
|5|Practices in Software Development-5.pptx|14 main loop|
|6|Practices in Software Development-6.pptx|23 layered scene|
|7|Practices in Software Development-7.pptx|19 jumping scene|
|8|Practices in Software Development-8.pptx|42 Python velocity|
|S|SFML basics.pptx|14 window, 17 circle, 18 keyboard and mouse|

## Source audit

T = explicitly demonstrated, A = direct application, E = equivalent method, X = extension, N = omitted exercise. Paths use src/core unless stated. A test of logic does not certify visual or audio quality.

| Deck and slides | Exercise and technique | Classification, source and RC2 action | Evidence and live demonstration |
|---|---|---|---|
|1 2–5, 8–13, 18–20, 30, 37–42|PC graphics, bitmaps, RGB, rules, logic and data, workload and reports|A. Game.cpp run separates events, steps and display. TileMap.cpp fromText supplies data. Preserve reports and asset credits.|p3_mission_start. Show map, HUD, rescue and exit rule.|
|2 6–10, 14–15|Accelerate in free fall, square approximation, jump a moving pillar|A. ../entities/Player.cpp step adds gravity before displacement. X and Y tile contacts are resolved independently. Preserve existing hitbox.|p2_gravity, p2_jump, p2_no_penetration. Show F8 velocity and land.|
|2 14–15 and 3 4|Random height and speed, seed then sample, count successes|E. Machinery.cpp constructor adds bounded height to seeded speed. World.cpp step records sweep entry, hit and opposite exit. MissionSession.cpp advance banks the result.|course_motor, clean, hit, duplicate, pause, restart and bank (each prefixed course_). Cross, pause and compare the counter after retry.|
|3 7–16|Breakout indexed array, loops, batch draw, keyboard|E. TileMap.cpp at and LaboratoryVisuals.cpp prepare cache terrain by row and column. SFML vertex arrays and display replace EasyX batching.|visual_asset_manifest checks files only. Show adjacent metal edges and hold a movement key.|
|3 19, 21–24 and 7 14–21|Generated boards, width, movement, reachable neighbors, gifts and enemies|A. Practice.cpp practiceMap and validBoards add an optional seven-board sequence. World.cpp step keeps pickups. Authored campaign provides three distinct environments and enemies.|course_boards, course_invalid, course_fallback, d2_repair. Run Practice.cmd twice, repeat one seed.|
|4A 7–15|Grid, enemy placement, gates, skills and clearance|A/X. TileMap.cpp fromText, World.cpp security and useAbilities use markers, terminals and power. Retain authored locations.|campaign_door, d2_cooldown. Try a locked door then press E at its console.|
|4A 16–22, 4B 4–8, 2 7–10|Circle contact, rebound and reflection|N. Flat platforms need rectangular overlap and stopping. No circle exchange or triangle reflection added.|p2_landing. Show a stable landing without bounce.|
|4B 9–15, 17–24, 31|Aircraft War enemy lists, timing, HP, boss|A/X. World.cpp restart builds a vector of patrols. coreState and security adapt a boss to a timed shutdown.|campaign_guardian, rc_restart_core. Show the two links and cooling interval.|
|5 9–14, 19, 25–33|Paste images, PNG alpha, health/time, picture sequences and music|E. LaboratoryVisuals.cpp anchored, actor, hud and screen use sprite rectangles and text. Audio.cpp music uses SFML buffers. Retain original assets.|visual_jump_poses, campaign_scanner_audio. Compare landing and extraction, listen during sector changes.|
|6 5–7, 8–15, 16–25 and 7 5–12|Snow, slices, layers at different speeds, alpha and finite scrolling|A/E. LaboratoryVisuals.cpp background and particles use finite plates plus atlas slices. Clamp later sector travel. N for seamless repeating scenery.|visual_camera_bounds checks camera only. Follow the roofs to the right edge and inspect all corners.|
|8 22–29, 33–36, 42, 50–51|Conditions, Pygame Zero primitives and random movement|T/A. scripts/course_gate_demo.py draw, signal, update and move add a separate signal exercise. Slide 42 varies Python velocity. The campaign clearance counter comes from 2:14.|python scripts/test_course_gate.py. Move through green, wait inside red and observe reset.|
|S 2–6, 11–18|SFML 2.6.0, events, drawing, keyboard, clear and display|T/E. Game.cpp handleEvents and run, SceneRenderer.cpp begin and finish use SFML directly. Course build omits custom shaders. Game.cpp smokeTest uses Texture update and copyToImage.|Windows checkout, asset probe and smoke captures. Toggle F1, F5/F6 and F7. Mouse control is unnecessary.|

## Algorithms and limits

- Player dimensions are 56 by 72. A tick is 1/60 s. Set vy to -390 for a grounded jump, add 980/60 per tick, then move by vy/60. After 23 rising steps the ascent is about 74.37 px. At 180 px/s a level landing after 47 ticks travels 141 px. Floor division by 32 gives covered tiles. A descending foot crossing catches a deck. A rider receives its displacement and lifts reverse before crushing. Test d2_carry and campaign_lift_ceiling.
- Practice uses 6–8 tile boards, 2–3 tile gaps and at most a one-tile rise or drop. There are no overhead tiles in a board's columns. Each candidate gets a 900-tick input replay, jumping with the leading edge within 10 px of each lip. Reject overlap, wrong landing, death or missed finish. Try at most eight candidates then validate a fixed layout. The middle cell follows a supported slot. Restart repeats the layout. The finite sample illustrates the exercise without an endless fourth campaign sector.
- Lecture 3 shows srand and rand. A local mt19937 similarly initializes and samples a sequence without sharing C global state. The same seed replays in this implementation. C rand sequences need not match across systems. Speed stays 36–48 px/s. Trim 0–8 px from the top of the validated 32 px motor using a second draw and its column. The motor occupies a subset of the original sweep. Keep mandatory gate timing fixed for route safety. Each sector supports one motor. Count a complete horizontal crossing within the motor's floor band once in either direction if that motor caused no damage during the attempt. Turning back cancels the attempt. Upper-floor paths outside the band earn nothing. The count adds no points.
- The lab uses camera x factors .24, .31 and .48 and y factors .03, .06 and .04. The opaque plate covers 1421 by 800 logical pixels before scrolling. The transparent frame is an overlay. Later scenes scale 1536 by 1024 art by 1.08 and clamp the .105 x and .30 y offsets. Repeated machinery uses .32 x and .15 y. Finite scrolling suits the authored endpoints better than wrapping an image with mismatched seams.
- Direct HIGH draws PNG layers, an ambient translucent rectangle and concentric alpha circles, then terrain, sprites, particles and HUD. LOW drops optional light work. F1 never enables GLSL in RC2. The source-only extension requires a separate configuration with -DROBORESCUE_CUSTOM_SHADER=ON. SFML itself uses OpenGL. No direct project GL calls are needed for captures.

## Inventory and independent extensions

| Component | Classification and purpose |
|---|---|
|Visual Studio 2022, SFML 2.6.0, Python, Pygame Zero|Course tools. SFML static graphics/window/system/audio in the EXE. Python builds audio and validates data. Pygame Zero only for the separate example.|
|C++17, vector, arrays, filesystem, mt19937|Standard language/library. Replaces global random state. No replacement physics engine or AI framework.|
|Windows system DLLs, UCRT, VC runtime, OpenGL driver and OpenAL Soft|Platform/compiler and transitive SFML dependencies. Check DEPENDENCIES.txt for imports. Bundled VC and OpenAL DLLs. SFML handles its font, image and audio codecs.|
|CMake, GitHub Actions, CTest, sanitizers, F8 and F12|Engineering extensions for reproducibility, measurement and regression. No gameplay requirement for development tools.|
|Fixed 60 Hz, camera easing and finite state machines|Extensions of timed movement and conditionals. Tile visibility checks block pursuit through walls. Dash and EMP extend special skills. Terminals and guardian extend barriers and boss states.|
|Custom GLSL, render textures|Optional extension and possible assessment concern. Excluded from course package. No Unity, Unreal, Godot, game template, Box2D or external AI runtime.|
|Artwork, Liberation Sans, synthesized audio|See ASSET_CREDITS.md and included licenses. Codex assisted programming, tests, documentation and audio synthesis. Artwork includes AI-generated assets. No claim of hand painting or independent student authorship.|

Lecture 1 slide 18 flags plagiarism and excludes Flappy Birds as an example. Lecture 8 slide 51 is a separate homework exercise. No general requirement for a particular random API, every exercise or a ban on extensions was found in the reviewed material. The instructor's AI policy remains unknown. Confirm allowed assistance and disclosure before submission. Neither this review nor a passing test suite establishes marks or approval.

## Explain in your own words

- [ ] Trace an input edge through a tick and derive the jump height.
- [ ] Show how an AABB maps to tiles and how a moving deck carries a rider.
- [ ] Change the practice seed, show a rejected gap and explain the fallback.
- [ ] Contrast a failed motor crossing with a clean crossing and explain score banking.
- [ ] Show the background offsets, alpha layers and sprite frames with no shader file.
- [ ] Explain a scanner transition, audio cue, terminal and guardian condition.
- [ ] Describe the Python gate and identify which contributions used assistance.

## Phase 6 recheck

The review reopened all ten original decks in the index above and rechecked slide text and relevant classroom exercises against the approved code. Counts in index order are 45, 25, 25, 22, 32, 35, 25, 21, 51 and 18 slides. No separate classroom source archive was identified. Embedded examples informed the review. OLE objects were not executed. No course slides are redistributed.

RC3.1 retains the RC2 direct SFML default, motor height and speed bounds, clean-crossing statistic, input-validated practice and optional Python gate. Display fitting and CI checks are independent extensions. See [technical reference](TECHNICAL_REFERENCE.md) and [operator evidence](ACCEPTANCE.md). The instructor's AI and disclosure policy remains unconfirmed.
