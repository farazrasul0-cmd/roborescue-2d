# Phase 4.1 technical report — Level 1 visual checkpoint

## Scope and evidence

The operator reported P4-01–P4-21 and P4-23–P4-25 PASS, P4-22 NOT RUN for the accepted Phase 4 commit `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`: 24 PASS, 0 FAIL, 1 NOT RUN. No screenshot, Windows version or performance measurement was supplied. The operator requested a substantially more mature presentation. This branch changes **only the Level 1 visual slice** and packaging. The older results do not prove the revised visuals.

## Before and after

| Area | Accepted Phase 4 | Phase 4.1 slice |
| --- | --- | --- |
| Player / objects | 16 × 24 runtime pixel shapes | Original 96 × 128 multi-frame PNG sheets, transparent visual bounds; original 56 × 72 physics AABB retained |
| Environment | Flat tiles, repeated rectangles | Authored 32 × 32 metallic tile variants, cinematic 1672 × 941 lab plate and three 1600 × 720 machinery layers |
| HUD / menus | Five-column bitmap letters | Cached Liberation Sans font, segmented health, energy meter, rescue/objective and composed panels |
| Effects | Static scene | Cached emergency glow and bounded deterministic decorative energy sparks |
| Other levels | Phase 4 factory/control visuals | Unchanged pending visual approval |

The cinematic background plate was generated for this project with OpenAI image generation from an original prompt. All foreground character, tile, prop and layer PNGs come from `scripts/generate_level1_art.py` using Pillow as an **authoring-only** tool. Liberation Sans is bundled under SIL OFL 1.1 with its notice. All loaded resources resolve from the executable's `assets` directory and are initialized once. `LaboratoryVisuals` owns their SFML textures/font and draws them; `Game` remains responsible for choosing the active level and world view. There is no per-frame file I/O.

## Rendering and collision

The far plate and transparent lab layers use camera factors 0.24, 0.13, 0.31 and 0.62. Their authored widths provide slack across the Level 1 camera range, avoiding repeated-image seams. Camera smoothing uses `camera += 0.13 × (target - camera)` on each fixed step. The tile foreground uses world coordinates and the UI uses the default screen view. Effects use at most three spark circles per active energy cell and one preloaded light sprite at the exit; they do not modify `World`, collision rectangles or rescue state.

## Future systems, explicitly unimplemented at this gate

The requested Patrol → Investigate → Pursue → Search → Return finite-state AI, line of sight, dash equations/cooldown, moving-platform carrying/collision, E interactions, guardian, audio cues, results rank and extended animation transitions are **design requirements for later approval stages**, not present in this slice. No algorithm, test or performance result is claimed for them. Their design must remain deterministic and separately tested after the operator approves the visual direction. Existing movement-input routes and three-level progression are retained.

## Build, tests, screenshots and limits

The Phase 4 baseline passed 99/99 CTest cases in both Windows Debug and Release. The Phase 4.1 visual candidate compiled on Windows 2022 with MSVC 19.44.35230 and pinned SFML 2.6.0; CTest passed 99/99 in Debug and Release on commit `be9a5366458d0b10cebf199f3954b338d6fbc3b2`, [run 47354479424](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/47354479424). The artifact was downloaded and audited: 33 entries including the MZ executable, all maps/PNG/font/license files, ten VC runtime DLLs and 32 matching SHA-256 entries. The final package must be checked against the last documentation commit’s own CI run. This environment has no graphical SFML display. No genuine Phase 4.1 gameplay screenshot or measured FPS exists. A real screenshot and qualitative visual approval require operator launch of the Windows package. This is an approval gate, not final visual acceptance of all three levels.
