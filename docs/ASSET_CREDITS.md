# Asset credits and production manifest

The Phase 4.1B artwork was generated for this project using OpenAI image generation from project-specific prompts on 2026-12-11 (Asia/Shanghai). No source photograph, commercial character or stock sprite was supplied. These are AI-assisted outputs, not hand-painted student illustrations. The PNG files are copied as generated; the game selects source rectangles and scales/tints them at draw time. Applicable rights are governed by the OpenAI output terms; no third-party stock license is asserted.

| File beneath `assets/` | Source size | Use, layout and anchor | Modifications in app |
| --- | --- | --- | --- |
| `backgrounds/laboratory_plate.png` | 1672 × 941 RGB | Far cinematic lab plate from Phase 4.1 | Scaled 0.85, parallax 0.24× |
| `backgrounds/laboratory_machinery_v2.png` | 1672 × 941 RGBA | Midground specimen tank, consoles and reactor | Scaled 0.86, parallax 0.31×, alpha tinted |
| `backgrounds/laboratory_foreground_v2.png` | 2172 × 724 RGBA | Foreground overhead duct and side supports | Scaled 0.85, parallax 0.48×, alpha tinted |
| `sprites/player/rescue_unit_v2.png` | 1536 × 1024 RGBA | Six unique poses in 3×2 512-pixel cells: idle, two run strides, takeoff, rise, fall. Alpha-bounded rects in `FRAMES.txt`/`VisualDynamics.hpp`; draw origin at rect center-bottom, anchor at player center-bottom | Left/right flip, 0.157 scale; damage tint. Landing reuses crouch pose; no fabricated extra frames |
| `sprites/enemies/sentry_v2.png` | 1774 × 887 RGBA | Distinct dark quadruped sentry, frame bounds (40,37,1695,830), center-bottom at patrol point | 0.039 scale |
| `sprites/rescue/survivor_v2.png` | 1337 × 1176 RGBA | Damaged wheeled service unit, frame bounds (186,38,1059,1120), center-bottom at rescue point | 0.044 scale |
| `sprites/objects/mission_objects_v2.png` | 2172 × 724 RGBA | Three 724-pixel columns: amber energy capsule, electrical hazard, closed airlock. Bounds in `LaboratoryVisuals.cpp` | Drawn at source-aware scale with separate locked/unlocked label/tint |
| `tilesets/laboratory_terrain_v2.png` | 1536 × 1024 RGB | Six 512-pixel modules in 3×2 cells: left/top/right caps, structural side, interior and isolated panel | Cropped at draw time to align visible top lip, UV batched into 32-pixel collision grid |

The midground, foreground, player, sentry, survivor, props and terrain were newly generated for the Phase 4.1B iteration. Earlier small vector PNGs and diagrammatic parallax layers were removed from the package. `docs/evidence/phase4_1_before.webp` is a genuine gameplay screenshot supplied by the operator of the previous candidate; no Phase 4.1B gameplay screenshot has been provided.

`fonts/LiberationSans-Regular.ttf` is the unmodified **Liberation Sans** font from Red Hat/Google, https://github.com/liberationfonts, under SIL Open Font License 1.1. Its full copyright/license notice is bundled as `fonts/OFL-Liberation.txt`. The C++ code and original text maps are project work. SFML 2.6.0 is pinned to source commit `11b73743c42cf7ecd7c596ba83fdbf1150ffa96c` and statically linked. RC1 includes three authored production maps and synthesized audio.

## Phase 4.1D captive survivor

`assets/sprites/rescue/restrained_survivor.png` is a new AI-assisted original RGBA output made for this project using OpenAI image generation from a project-specific prompt on 2026-12-11 (Asia/Shanghai). It is 1536 × 1024 with six 512 × 512 cells in 3 × 2 order: captive slumped, chained/straining, tool unlocking, visor waking with chains detached, rising and free standing. `assets/sprites/rescue/RESTRAINT_FRAMES.txt` records cell rectangles, scale 0.125 and the center-bottom foot anchor. The output is copied as generated; the SFML renderer selects source rectangles without image modification. Applicable rights follow the OpenAI output terms. This is AI-assisted artwork, not a hand-painted student illustration. The earlier survivor_v2.png is kept in source only. All sectors use the restrained sheet. No external audio was added.

## D2 sound and runtime

RoboRescue project, AI-assisted code and sound design. scripts/synthesize.py creates all ten original cues and the eight-second laboratory loop using sine waves, envelopes and harmonics. No samples or third-party recordings. These files may be used and redistributed with the project. D2 reuses the credited D1 sheet. The Windows package includes SFML-LICENSE.md and the unmodified replaceable OpenAL Soft DLL from SFML 2.6.0 extlibs/bin/x64 (LGPL 2.1, see OpenAL-LGPL-2.1.txt and https://github.com/kcat/openal-soft). Keep notices with the package.

## Phase 4.1E campaign update

The project used OpenAI image generation with Codex assistance for original factory.png and control.png in assets/backgrounds and assets/sprites/enemies/security.png. These are project-generated outputs under applicable OpenAI terms, with no separate third-party stock license claimed. No external game sprites were sourced. The large plates are scaled and scrolled at runtime. SECURITY.txt gives the transparent atlas regions. Runtime processing removes faint alpha, mirrors facing and animates motion and warning lights. Shared laboratory art and font retain their existing credits.

scripts/synthesize.py generates project-original PCM sector loops and effects, including terminal and shutdown cues, without external samples. No separate music license is required. Codex assisted with programming, tests, documentation, audio synthesis and art direction. Generated art is illustrative game content, never acceptance evidence.

The results portrait reuses the player atlas. Updated effects, lift dock chime and victory phrase are original AI-assisted synthesis using deterministic noise, pitched oscillators and amplitude envelopes. No recorded samples were imported.

## Interface and upper-floor revision

The sweep, lock and discharge PCM cues are original AI-assisted synthesis in scripts/synthesize.py. They use pitched sweeps, three ascending notes and deterministic filtered noise. The interface reuses the existing robot portrait and bundled font.

## Phase 5 RC1

The runtime package uses five background PNGs, one metallic tileset, the player, two enemy sheets, the restrained unit and the object sheet. The earlier survivor and two historical test maps stay in source. UI panels and lights are drawn by project C++ code. laboratory_composite.frag is project GLSL for background light and vignette. The three loop tracks and 20 cues include new pursuit, barrier and guardian events. All 23 WAV files come from AI-assisted scripts/synthesize.py. No external samples. Preserve the SFML and OpenAL notices and Liberation font license. VC runtime libraries come from the Visual Studio redistributable directory. Distribution beyond course review requires the operator to confirm applicable redistribution terms.

## Limited graphics drivers

The initial Windows runner exposed a 1024 px texture limit. Larger uploads prevented startup even in fallback mode. RC1 now caps each uploaded dimension to the driver limit and remaps atlas coordinates and background scaling. Files, world dimensions and physics are unchanged. Very limited drivers can show reduced detail, direct rendering and no vertical sync. The hosted graphics check uses framebuffer readback and null audio.

## v1.0.0 review

The standard build excludes custom GLSL. The two README images are genuine SFML captures from RC3.1 Windows run 49821954685, artifact 17012711097. The campaign image is window-jump.png and the drill is drill-window.png. These capture the game with AI-assisted assets. No additional illustration was generated for this release.

Retain SFML-LICENSE.md, OpenAL-LGPL-2.1.txt and the font notice with the Windows build. Confirm third-party redistribution terms, including the replaceable OpenAL binary and applicable corresponding-source obligations, before public release.
