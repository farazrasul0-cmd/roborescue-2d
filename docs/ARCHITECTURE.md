# Architecture — Phase 2 mechanics and future design

For the frozen v1.0.0 baseline, see [current implementation](TECHNICAL_REFERENCE.md), [academic traceability](ACADEMIC_COMPLIANCE_AUDIT.md) and [acceptance history](ACCEPTANCE.md). Earlier milestone entries retain their original scope.

## Phase 2 implementation

`TileMap` parses and validates rectangular 32 px text maps (`.`, `#`, `P`, `!`, `E`; `X`/`R` reserved). `Player` stores world x/y and vertical velocity, applies gravity and resolves horizontal and vertical AABB overlaps against solid tiles separately. `World` owns the map/player plus health, invulnerability, energy and pickup state. It resets these values together. `Game` handles SFML events, fixed-step updates and geometric rendering. `cameraX` computes a clamped view offset from player center; simulation coordinates never change with the camera. The HUD uses original bitmap lettering and rectangles in the default screen view. The executable resolves `assets/maps/laboratory.txt` relative to its own directory. The build copies that map to Debug and Release output directories; CI includes it in the ZIP.

Collision checks the tile rectangle intersected after each axis move, resolves the player's edge against the relevant tile boundary, and zeros vertical velocity after ceiling/landing contact. Downward contact alone sets grounded. At fixed 1/60-second steps and capped 900 px/s fall speed, vertical motion is at most 15 px per update, less than one 32 px tile; this simple discrete method does not handle arbitrary large time steps or moving platforms. Gravity applies every step so stepping off a ledge clears grounded state. Falling below the map triggers failure. Reserved `X`/`R` map markers have no Phase 2 gameplay behavior.

### Phase 2.1 laboratory geometry

The 72 px player cannot enter a corridor only one 32 px tile tall. BUG-002 came from map geometry: two of five pickups were placed in such pockets, while the collision resolver correctly prevented entry. The revised map places both pickups on raised surfaces, fills inaccessible under-platform pockets, raises the ceiling over the second platform to give 96 px clearance, and inserts a 32 px introductory step near spawn. The dedicated later 96 px-clearance ceiling and vertical wall remain for collision checks. Fixed-step simulation with legitimate input confirms all five pickups and the complete route; no collision rules or physics constants were changed. Unobstructed jump telemetry at 1/60 s shows 74.37 px rise and 141 px horizontal distance over 47 steps at the same height.

## Implemented in Phase 1

`Game` owns the SFML window, `InputState` and `Player`. It polls window events before each update, maps key press/release to `InputState`, clears input on focus loss, advances `Player` in 1/60 s steps and renders a geometric robot/floor. The elapsed frame time is capped at 0.25 s and unfocused time is discarded. `Player` and `InputState` depend only on the C++ standard library, so their movement rules can be tested without SFML. The game has no level manager, map, physics engine or menu yet. The remainder of this document describes future components and behavior.

## Components

| Component | Responsibility | Depends on |
| --- | --- | --- |
| `Game` | Phase 1: own window, input, player and main loop; future: states/levels. | SFML, input, player |
| `Input` | Map events/keyboard to player and menu commands. | SFML window events |
| `World` | Own entities, tile map, objective count and update order. | Physics, entities, level data |
| `Physics` | Integrate velocity, gravity and resolve tile collisions. | Map geometry |
| `Player` / `Enemy` | Entity state, health, movement and enemy finite-state behavior. | World queries |
| `LevelManager` | Parse map, validate spawn/exit/targets and create next world. | Text map data |
| `Renderer` / `HUD` | Draw world, camera and overlay without mutating simulation. | SFML graphics, read-only world state |
| `Audio` | Optional cues; failure to load must not block core game. | SFML audio |

## Main loop

Phase 1 polls events, accumulates elapsed time capped at 0.25 seconds and updates horizontal position in fixed 1/60 s steps; it renders afterward. Focus loss clears input and accumulator. Later phases will update enemies and moving platforms; integrate player motion; resolve collisions; apply damage/pickups/rescues; evaluate exit and state transitions. Pause is future behavior. Keep render frame timing separate from simulation timing.

## Collision and enemy logic

Treat map walls and floors as axis-aligned rectangles. Move and resolve horizontal and vertical axes separately; record grounded state only from downward contact. Define one-way or moving-platform behavior separately rather than mixing it into solid-tile collision. Clamp positions at world bounds. Enemy state is `Patrol`, optionally `Chase`, and `Return`: patrol reverses at configured limits; chase requires detection plus reachable movement rules; return to safe patrol if target leaves range. A simple bounded pursuit is acceptable; A* is deferred.

## Data and ownership

Store levels as human-readable tile maps with a legend for solid, hazard, spawn, rescue, energy, enemy and exit. Reject missing/duplicate spawn and missing exit with explicit errors. `Game` owns the active `World`; `World` owns entities using value types or `std::unique_ptr` where polymorphism is justified. Do not expose mutable entity ownership to renderer. Centralize configuration defaults and map paths. Resolve assets through a documented resource root; avoid machine-specific absolute paths.

## Suggested implementation sequence

1. Create CMake project and SFML window with event polling.
2. Introduce state handling and a player with fixed-step motion.
3. Add collision and one short map; validate jumping and resets.
4. Add rescue and exit logic to complete a single mission.
5. Add enemies, HUD and then more levels.
6. Add optional polish once acceptance tests for the minimum pass.

Directory names from the initial roadmap are illustrative. Start with a small `src/`, `include/`, `assets/maps/`, `tests/`, `docs/` structure and create components only when needed; avoid empty placeholder modules.

## Phase 3 prerequisite implementation

`MissionSession` owns a `World` and a small state machine (Menu, Instructions, Playing, Paused, Failed, Complete), independent of SFML. It steps the world only while Playing. `TileMap` parses one optional `X` exit, `R` rescue targets and `M` patrol markers in addition to Phase 2 symbols. The mission constructor requires an exit, rescue and patrol; the original mechanics map remains valid without them. `World` owns rescue flags and patrol positions. Patrol endpoints derive from the contiguous solid support row under each marker and reverse at the ends; damage uses the existing invulnerability timer. An exit completes the mission only after every rescue flag clears. Restart rebuilds patrols and resets objectives and pickups. `Game` maps keys to session transitions and renders text states, entities and the fixed HUD. The graphical layer does not decide mission completion. There is no level manager yet; Phase 4 requires an accepted single mission first.

## Phase 4 implementation

`MissionSession` owns ordered `LevelDefinition` values and one current `World`. Each definition has a name, map and expected rescue count. Construction validates exits, rescues, patrol support and counts. A completed Level 1/2 can advance once to a new World; completion on the final level enters Victory. Restart resets only the current World; return-to-menu restores the first level. New levels begin at HP 3 and energy 50, preserving the Phase 3 restart policy. `Game` resolves all three map paths relative to the executable via `main.cpp` and draws the active world without mutating simulation state.

`Animation` is a display-only fixed-step state machine for idle, two running frames, jump, fall and damage. `Art` creates one original SFML texture atlas at startup from pixel shapes; temporary sprites borrow its texture while `Game` owns it, so texture lifetime exceeds each draw. No texture is loaded per frame and no external art file can silently go missing. The 56 × 72 px collision AABB remains independent of the 48 × 72 px player sprite. The background renderer repeats distant and middle silhouettes across the viewport with offsets `fmod(cameraX × 0.2, spacing)` and `fmod(cameraX × 0.5, spacing)`. Foreground tiles use world view and 1.0× camera; HUD uses default screen view. Static platforms remain; carrying physics for moving platforms is deferred.

## Phase 4.1 visual slice boundary

`LaboratoryVisuals` owns Level 1 textures and the UI font loaded once from the executable-relative `assets` directory. `Game` selects the visual presentation by level and supplies read-only `World` state; it remains responsible for event handling and the fixed simulation loop. Draw calls use a smoothed display camera and temporary SFML sprites, never alter player or map coordinates. The existing `Art` and geometry renderer remain for Levels 2/3 until operator approval. Phase 4.1B replaces the earlier authoring recipe with packaged AI-assisted PNG art credited in `docs/ASSET_CREDITS.md`. `TerrainTopology` classifies neighbor masks once when Level 1 map geometry is prepared and builds a cached textured quad batch. `VisualAnimation`, `CameraController`, and `ParticleSystem` are SFML-independent display state updated by fixed simulation ticks. `SceneRenderer` composes the scene and a radial light map with a GLSL 1.20 shader, falling back to unlit readable drawing when unavailable. F1 selects quality; F2 suppresses particle drawing. Missing packaged textures/font yield an explicit startup error.

## Phase 4.1C scenery and gameplay compositing

The Level 1 scene target contains the three background planes. `SceneRenderer` composites this target using the light map and shader; Low or shader failure draws it unlit. `LaboratoryVisuals` then renders cached noncolliding support quads, textured terrain, surface highlights, sprites and particles directly into the zoomed world view, followed by a neutral-default optional brightness adjustment and screen-space HUD. This separation prevents the background ambient multiplier from dimming gameplay. Horizontal and vertical `CameraController` state is display-only; it never changes the World. The Level 1 map is 80 × 32 with accessible ground, middle and upper routes; Levels 2/3 remain on their Phase 4 path. See `docs/PHASE4_1C_TECHNICAL_REPORT.md`.

## D1 historical interaction boundary (superseded)

`InputState` owns a fresh E press and clears it on focus loss, pause and restart. `LevelDefinition::interactiveRescue` selects the laboratory-specific contract. `Interaction` calculates nearest eligible survivor and sampled tile line-of-sight without SFML. `Survivor` owns fixed-step release/recovery state. `World` applies interaction after movement and damage, increments the objective only on completion, and keeps the free survivor visible to the Level 1 renderer. `EnemyPerception` performs direction/range/occlusion tests; the laboratory patrol in `World` has warning, chase, search and return states bounded by supporting tiles. `Game` only maps E events; `LaboratoryVisuals` reads logical state for frame/prompt selection. Levels 2/3 retain their Phase 4 contact contract. See `docs/PHASE4_1D_TECHNICAL_REPORT.md`.

## D2 architecture

InputState consumes fresh dash and pulse presses. World advances abilities, rails, player, damage and pickups at 60 Hz. Survivor::begin commits contact once and step advances only the visual timeline. MissionSession banks completed statistics on advance. World restart discards that attempt. Game compares statistics across ticks for cached Audio playback. LaboratoryVisuals reads mechanics and draws foreground after SceneRenderer finishes lighting the background. F8 never changes simulation. TileMap adds H repair, B timed gate, O motor and L shuttle. Machinery validates full swept paths against tiles and spawn before play. See COURSE_KNOWLEDGE_MAPPING.md for algorithms.

## Phase 4.1E campaign update

LevelDefinition carries sector identity. A zero rescue override selects the map count. MissionSession owns progression and banks completed results. World owns live terminal flags, guardian, patrols and Machinery. TileMap resolves security door solidity from the unlock flag. Restart reconstructs sector state from the original definition. InputState records terminal presses separately from contact rescue.

Game selects the sector on transitions. LaboratoryVisuals now serves every sector using shared cached art and a sector-specific background and props. SceneRenderer shades the backdrop before foreground composition. Audio selects a synthesized loop and reacts to state changes. The C++ simulation has no graphics dependency. See the [algorithm index](PHASE4_1E_TECHNICAL_REPORT.md).

## Stacked decks and mission results

TileMap reads W for longer lifts. Machinery validates a 96 px wide sweep and moves the deck 160 px from its low stop, one tile above the lower floor. V retains 128 px of travel. LaboratoryVisuals draws a separate summary over the background without in-world labels or HUD. Audio handles arrival on the first dwell tick within earshot.

## Interface and upper-floor revision

World emits ScanEvent for one tick on a nearby scanner direction change, detection or discharge. Audio maps these to preloaded buffers. Machinery computes a staggered 240-tick phase for each Z field. Drawing and collision use the same 32 by 96 rectangle and phase. LaboratoryVisuals::screen shares one frame across nonplaying states.

## Phase 5 RC1

Game::run processes input before a capped 60 Hz accumulator. Scene changes, pause and focus boundaries discard elapsed debt. LaboratoryVisuals builds one enemy snapshot into reusable storage, culls distant effects and draws the HUD only during play. SceneRenderer bypasses off-screen composition on LOW or unsupported hardware. FrameStats holds 240 rows. F12 explicitly writes a snapshot. Audio switches loops on state changes and keeps one preloaded channel per cue. The renderer and audio never determine simulation state.

## RC2 course review

SceneRenderer uses the direct SFML path by default. Practice.cpp builds a separate input-verified session via --practice. The motor counter lives in World and banks through Statistics.

## Phase 5.2 display review

Game::openDisplay recreates only the SFML window. Display.hpp fits a centered logical canvas and DisplayView.hpp applies its viewport to scenery, camera and interface. Reset input edges and time debt on changes. Smoke mode uses SFML captures and one update per displayed jump sample with null audio on CI.
