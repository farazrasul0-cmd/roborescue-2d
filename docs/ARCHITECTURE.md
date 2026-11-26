# Architecture — Phase 1 foundation and future design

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
