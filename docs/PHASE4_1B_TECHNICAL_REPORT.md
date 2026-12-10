# Phase 4.1B technical report — laboratory visual revision

## Evidence and scope

The operator launched the previous Level 1 candidate at commit `d58cea5c97e971443998060c10e9a5b6b4a79f80`, supplied a genuine screenshot (`docs/evidence/phase4_1_before.webp`) and said it was improved but insufficiently advanced. The image shows transparent outline machinery over the photographic plate, tiny front-facing similar robots, bordered 32-pixel blocks, excessive empty upper space and plain health/energy blocks. The earlier Phase 4 acceptance (24 PASS, 0 FAIL, P4-22 NOT RUN) applies to commit `bc1cd5d0e15c2f4960c5feda27526730e57c9fb0`. It cannot be transferred to this revision.

This revision updates **Level 1 presentation only**. Factory and Control Center gameplay and visuals remain unchanged pending the operator's visual approval. The 56 × 72 player collision AABB, 32-pixel map, 180 px/s movement, -390 px/s jump, 980 px/s² gravity and fixed 1/60-second simulation step remain unchanged.

## Before and after artwork

| Aspect | Previous screenshot | Revised candidate |
| --- | --- | --- |
| Characters | Three similar front-facing small figures | Six distinct side-facing player poses; dark quadruped sentry; smaller wheeled survivor |
| Terrain | Every square had its own border/stripe | Neighbor-aware batched terrain UVs with continuous top caps and structural interiors |
| Background | Repeated outlined ellipses and console outlines | Physical specimen tank, consoles, reactor, duct and support art in coherent parallax planes |
| HUD | Wide header, square health blocks and plain bar | Three compact panels with sector/objective, hull segments, segmented battery and rescue status |
| Effects | Static glow and nine decorative sparks | Bounded event bursts, ambient point lights and scene vignette when shaders work |

All new art is AI-assisted project artwork, accurately listed with sizes and anchors in `docs/ASSET_CREDITS.md`. The white/silver rescuer and black quadruped deliberately differ in shape, not merely color. The older generated backdrop is retained as a far plate. No concept image is presented as an after screenshot: graphical execution of this revision remains unverified.

## Components and ownership

- `TerrainTopology` is SFML-independent. It reads a six-bit mask of up/right/down/left and upper diagonal neighbors, then classifies top ends, isolated caps, walls, interior, bottoms and inner corners. It never edits the map.
- `LaboratoryVisuals` owns all Level 1 textures and font, caches one `sf::VertexArray` of quads for terrain, reads the world only for drawing, and maintains event-driven visual state. Textures and font load once from the executable-relative `assets` tree. A missing texture/font raises an explicit path error.
- `SceneRenderer` owns two `sf::RenderTexture` targets and one GLSL shader, compiled once. If shader support or render-target creation fails, it draws an unlit but readable scene. Low mode also uses this unlit path; Medium uses lighting, High adds a restrained vignette. F1 cycles modes. The HUD is drawn after scene compositing and never darkened.
- `VisualAnimation`, `CameraController` and `ParticleSystem` are small SFML-independent display components, updated at the fixed step. They do not change `World` or player position. F2 suppresses animated particle drawing.

## Rendering pipeline and algorithms

The scene target receives the far plate, midground physical equipment, prebatched terrain, mission props, actor sprites, particle effects and near duct. A second target is cleared black and receives colored radial vertex fans around player visor, energy cells and the exit. The GLSL 1.20 fragment shader samples both targets:

`color = albedo × clamp(ambient + lightRGB, 0, 1.35) × vignette`.

The light fans have a bright center and transparent rim. With blend-add accumulation, more than one nearby source contributes without loading textures per frame. High uses ambient 0.68 and subtle vignette; Medium uses ambient 0.81 and no vignette. The fallback draws the cached scene texture without the shader. There is no normal mapping: a coherent diffuse/normal pair was not available for this checkpoint, so no normal-map claim is made.

For a solid tile, the classifier tests `N,E,S,W,NW,NE` and chooses a top cap or middle lip when the upper neighbor is empty, a wall/interior when surrounded, and a bottom/end state where support ends. Each selected atlas rectangle is mapped to one 32 × 32 world quad. The full map's UV quads are built once, then drawn in one textured batch. The visual asset seams and the 32-pixel physics collision grid are independent.

Each player pose uses an alpha-bounded source rectangle. The draw origin is `(width/2, height)` and its world anchor is `(player.x+28, player.y+72)`. Horizontal scale sign flips left/right while leaving the foot anchor fixed. Animation priority is Failure > Damage > Rescue > airborne phase > Landing > Run > Idle. The run clip alternates two distinct images every 0.11 seconds. Takeoff, rise, fall and land use the four distinct available poses; the metadata explicitly records pose reuse for landing and damage. This does not pretend the requested 6–12 frames per clip exist.

The display camera approaches a bounded target using `position += (target-position) × (1-exp(-8dt))`, with an 85-pixel facing look-ahead. It is clamped to `[0, worldWidth-viewportWidth]` and never alters simulation coordinates. Screen-space background offsets use 0.24, 0.31 and 0.48 times camera movement; image widths cover the maximum Level 1 travel without tiling seams. The existing world view remains 1280 × 720; visual approval is needed to judge composition and character scale.

The particle pool holds at most 96 particles. Deterministic seeds yield burst velocities when pickups, rescues, damage and landings are observed. Each fixed step integrates `x += vx dt`, `y += vy dt`, `vy += 120dt` and decrements lifetime. Expired particles are removed by swapping with the last active slot. Alpha fades as `remainingLife/initialLife`. Pausing stops update; restarting clears the pool. SFML alpha blending composites textured sprites over the background. Neither particles nor lights participate in collision.

## Verification and limits

Local GCC 14.2 C++17 tests compiled with `-Wall -Wextra -Wpedantic -Werror` and passed 112/112 cases. [Windows CI](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/48622226645) on implementation commit `2e211ff2f3b5f07e2a1af0f481dc8d1c662645a3` configured pinned SFML 2.6.0, compiled Debug and Release with MSVC 19.44.35230, and passed 112/112 CTest cases in each. Its package contained the compiled MZ executable, all required asset paths, ten app-local VC runtime DLLs, source-commit marker and 32 verified SHA-256 entries. The final PR head should be checked separately if documentation changes follow. No local graphical SFML runtime, actual Phase 4.1B screenshot or FPS measurement is available here. The supplied previous-candidate screenshot is genuine but cannot serve as the after image. Shader execution and visual quality require the operator's Windows test.

The first revision still does not implement normal maps, true multi-frame damage/rescue/failure clips, new gameplay AI, dash, moving platforms, puzzles, guardian, or audio. These were not added to avoid crossing the Level 1 approval gate. High-quality art direction and 60 FPS are targets until the operator measures and approves them. The final report and submission have not begun.
