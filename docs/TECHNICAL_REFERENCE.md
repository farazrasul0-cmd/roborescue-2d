# Technical reference for demonstration and review

Start with the [build procedure](BUILD.md), [verification record](ACCEPTANCE.md) and [viva guide](TECHNICAL_DEMONSTRATION_GUIDE.md). This reference applies to the frozen RC3.1 implementation in the v1.0.0 review packages.

## System architecture

```mermaid
flowchart LR
    A[Maps and generated boards] --> B[TileMap]
    B --> C[World]
    D[SFML events] --> E[InputState]
    E --> F[MissionSession]
    F -->|fixed updates| C
    C --> G[Player and machinery]
    C --> H[Detection and objectives]
    C -->|state| I[LaboratoryVisuals]
    C -->|changes| J[Audio]
    I --> K[SFML window]
    J --> L[OpenAL output]
```

The CMake simulation library runs independently of the SFML frontend. The executable loads resources relative to its path. The default renderer uses a common 16:9 viewport for backgrounds, the scrolling world and the HUD. The optional shader path is excluded from the Windows release build.

## Ownership and class relationships

```mermaid
classDiagram
    Game *-- InputState
    Game *-- MissionSession
    Game *-- LaboratoryVisuals
    Game *-- Audio
    MissionSession *-- World
    MissionSession *-- "1..*" LevelDefinition
    World *-- TileMap
    World *-- Machinery
    World *-- Player
    World *-- Statistics
    World *-- "0..*" Survivor
    Machinery *-- "0..*" Lift
    LaboratoryVisuals *-- SceneRenderer
    LaboratoryVisuals ..> World : reads
    Audio ..> World : observes
    Player ..> TileMap : queries
```

[Game](../include/roborescue/Game.hpp) owns the window, simulation and presentation objects. [MissionSession](../src/core/MissionSession.cpp) banks a sector's statistics only when advancing. [World](../src/core/World.cpp) owns the current attempt. Restart recreates its mutable state without losing earlier sectors. Display changes recreate only the window. Audio buffers outlive the channels that use them.

## One frame

1. [Game::handleEvents and run](../src/core/Game.cpp) process input first. [InputState](../src/core/InputState.cpp) separates held directions from single-press jump and ability events.
2. Suspend updates on focus loss. Drop accumulated time on transitions and resize. Otherwise admit at most five ticks of elapsed time to avoid prolonged catch-up.
3. While at least 1/60 second remains, step the session, dispatch audio from state changes and advance visual animation. A rendered frame can have zero or multiple physics updates.
4. [LaboratoryVisuals::render](../src/core/LaboratoryVisuals.cpp) draws the background, foreground geometry, character frames, effects and interface. The window displays once. F8 records a bounded timing sample. F12 exports it on demand.

## Gravity, movement and collision

Use [Config.hpp](../include/roborescue/Config.hpp) and [Player::step](../src/entities/Player.cpp). Distances are pixels, time is seconds and positive y points down. For an ordinary unobstructed tick with input axis a in {-1, 0, 1} and dt = 1/60,

- x' = x + 180 a dt + horizontal carry. A level walk advances 3 px each tick.
- On a grounded jump, set vertical speed to −390 px/s. Then v' = min(v + 980 dt, 900) and y' = y + v' dt.
- Summing the first 23 rising steps gives 390 × 23 / 60 − 980 × 23 × 24 / (2 × 60²) = 74.37 px of ascent. The continuous estimate 390² / (2 × 980) = 77.60 px differs because the discrete update applies gravity first. A two-tile rise is 64 px. A three-tile rise is 96 px and needs an intermediate step or lift.

For axis-aligned boxes A and B, overlap requires A.left < B.right, A.right > B.left, A.top < B.bottom and A.bottom > B.top. Edge contact alone causes no damage. [TileMap](../src/core/TileMap.cpp) uses 32 px cells. For width 56 and height 72, the horizontal range is floor(x/32) through floor((x+56−0.001)/32). Apply the same rule to y and height. Resolve x first by clamping to a tile face. Resolve y next, clearing vertical speed on contact and grounding on a floor.

A one-way deck catches downward foot crossings. An existing rider receives the deck displacement. [Lift::step](../src/core/Machinery.cpp) reverses when the proposed rider box would enter solid geometry. [Practice](../src/core/Practice.cpp) validates seven-board layouts by feeding movement and jump inputs to these same components.

## Review notes

- The accepted design uses value ownership and standard containers. Test helpers stay outside the game target. Art.cpp and old test maps remain in source for historical review. The active runtime excludes the unused survivor artwork, legacy maps and custom GLSL.
- LaboratoryVisuals also serves Factory and Control Center. Its name reflects its origin. Splitting that large class is future maintenance work outside the freeze.
- The display and audio paths are independent of collision and scoring. The score formula is 500 × units + 50 × cells + 25 × kits + 1,000 × exits. Motor clearance is tracked separately.
- The [slide matrix](ACADEMIC_COMPLIANCE_AUDIT.md) ties each example to source, a demonstration and tests. The [algorithm guide](TECHNICAL_DEMONSTRATION_GUIDE.md) covers enemy perception, parallax, animation and scoring.
