# Project proposal — RoboRescue

**Working title:** RoboRescue: An Intelligent 2D Robotic Rescue Adventure  
**Course:** Practices in Software Development  
**Student / ID:** To be supplied  
**Instructor:** To be confirmed from official course instructions  
**Submission deadline / channel:** To be confirmed

## Problem and objective

Build an original, explainable platform adventure in which a rescue robot traverses hazardous facilities, rescues stranded robots and exits each level. The project demonstrates input and rendering, a game loop, gravity and collisions, tile-based maps, camera movement, animation, enemy behavior and documented verification. The outcome should be a stable playable game and a credible engineering record, rather than an isolated graphics demo.

## Scope

The planned minimum game has a menu and instructions, left/right movement and jump, gravity and solid collisions, health and energy, collectibles and rescue targets, enemy patrol, three differentiated levels, transitions, win/lose/restart and a visible HUD. Enemy chase, sprite animation, parallax and audio are next priorities after the minimum is stable. A* navigation, a map editor and leaderboard are stretch ideas with no completion commitment. Detailed player rules and quantities are in `GAME_DESIGN.md`; testable requirements are in `REQUIREMENTS.md`.

## Method and technology

Use C++17, SFML 2.6.x and CMake. Develop in small milestones, commit traceable changes, run repeatable build checks, then play and record each acceptance scenario. Create level geometry as text data, and record asset licenses. Windows / Visual Studio 2022 is the intended demonstration target; Phase 1 must verify actual setup and packaging approach.

## Success criteria

1. A clean Windows build launches with all required assets and presents controls.
2. The player can complete the three missions in order, with understandable objectives and difficulty progression.
3. Movement, collisions, damage, objectives, enemy behavior, transitions and restart pass the tests in `REQUIREMENTS.md`.
4. The final report explains original design, architecture, algorithms, measured testing and limitations; weekly reports describe actual progress.

## Course alignment and evidence

The supplied roadmap maps lectures to window/rendering, movement and collisions, arrays/maps, entity management, media, scrolling and adventure mechanics, with supplementary SFML material. Keep a feature-to-lecture table in the final report backed by code and screenshots. The roadmap describes five weekly reports and a Week 16 final report; exact dates and official format require confirmation. Three levels and extra submission items are proposed project choices, not verified official requirements.

## Risks and mitigations

| Risk | Response |
| --- | --- |
| Feature scope exceeds available weeks | Deliver a complete single-level loop first; freeze extras before final testing. |
| Collision defects | Fixed-step simulation, explicit collision cases and regression tests. |
| Missing dependencies or assets on another PC | Pin versions and verify a clean Windows package. |
| Asset licensing and originality | Maintain source/license ledger and create original level layouts. |
| Unknown instructor requirements | Confirm deadline, report format and submission channel before finalizing deliverables. |
