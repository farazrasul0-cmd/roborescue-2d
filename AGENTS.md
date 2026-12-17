# Contributor instructions

Read `README.md`, `docs/REQUIREMENTS.md`, `docs/GAME_DESIGN.md`, `docs/ARCHITECTURE.md` and `docs/ROADMAP.md` before changing code. Phase 2 implements a mechanics test map, not the completed rescue game; do not label unimplemented features complete.

## Scope and priorities

Build from the Phase 2 mechanics prototype toward the smallest complete rescue mission. Extend to three production levels only after the core loop works. Essential requirements are tagged `MUST` in `docs/REQUIREMENTS.md`; optional ideas are explicitly deferred. Preserve original work, explain the algorithms and keep licensed asset credits.

## Engineering rules

- Target C++17 and an explicitly pinned SFML 2.6.x release. Do not silently switch to SFML 3 or introduce a dependency without updating build documentation.
- Separate game state, input, simulation, level data and rendering. Use a fixed simulation step; ensure collision behavior is independent of frame rate. Avoid raw owning pointers.
- Keep assets relative to the executable or resolved resource root; document Windows packaging and verify missing asset errors clearly.
- Record controls and acceptance criteria alongside every feature. Update requirements, design and weekly progress only to reflect actual behavior.
- Verify each change with a build and relevant tests when the environment supports it; describe manual play checks distinctly from automated checks. Never invent screenshots, test results or performance numbers.
- Use focused commits and a PR for review. Do not merge, publish a release or present a final submission without a verified package and user direction.

## Definition of done for a feature

Requirement linked; implementation builds; edge cases and restart behavior checked; user instructions updated; evidence recorded. If a test cannot run, state why and leave the requirement pending.
