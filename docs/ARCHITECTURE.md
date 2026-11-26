# Architecture — planned, unimplemented

## Components

| Component | Responsibility | Depends on |
| --- | --- | --- |
| `Game` | Own window, active state, level manager and main loop. | SFML, input, world, renderer |
| `Input` | Map events/keyboard to player and menu commands. | SFML window events |
| `World` | Own entities, tile map, objective count and update order. | Physics, entities, level data |
| `Physics` | Integrate velocity, gravity and resolve tile collisions. | Map geometry |
| `Player` / `Enemy` | Entity state, health, movement and enemy finite-state behavior. | World queries |
| `LevelManager` | Parse map, validate spawn/exit/targets and create next world. | Text map data |
| `Renderer` / `HUD` | Draw world, camera and overlay without mutating simulation. | SFML graphics, read-only world state |
| `Audio` | Optional cues; failure to load must not block core game. | SFML audio |

## Main loop

Poll events, turn input into commands, then advance the simulation with a fixed 1/60 s timestep using an accumulator. Cap elapsed time after stalls to prevent unbounded catch-up. Each simulation step: apply commands; update enemies and moving platforms; integrate player motion; resolve collisions; apply damage/pickups/rescues; evaluate exit and state transitions. Render after updates. Freeze simulation in Pause. Keep render frame timing separate from simulation timing.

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
