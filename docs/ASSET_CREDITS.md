# Asset credits and provenance

| Path | Creator / origin | License / rights | Use |
| --- | --- | --- | --- |
| `assets/backgrounds/laboratory_plate.png` | Generated for this project from an original RoboRescue prompt using OpenAI image generation, 2026-12-04. No third-party source image was supplied. | Project-generated image; use under applicable OpenAI output terms. No stock-art license is asserted. | Level 1 far environmental plate, 1672 × 941. |
| `assets/backgrounds/laboratory_far.png`, `laboratory_middle.png`, `laboratory_near.png` | Original geometric compositions authored by this project in `scripts/generate_level1_art.py` | Original project artwork | Three transparent 1600 × 720 parallax layers. |
| `assets/sprites/player/rescue_unit.png` | Original polygon artwork authored by this project in `scripts/generate_level1_art.py` | Original project artwork | Ten frames, each 96 × 128. |
| `assets/sprites/rescue/survivor.png`, `assets/sprites/enemies/sentry.png` | Original polygon artwork authored by this project in the same script | Original project artwork | Two frames per 96 × 128 sheet. |
| `assets/sprites/objects/mission_objects.png`, `assets/tilesets/laboratory_steel.png`, `assets/effects/emergency_glow.png` | Original project artwork in the same script | Original project artwork | Four 80 × 128 prop frames, eight 32 × 32 tiles, 128 × 128 light falloff. |
| `assets/fonts/LiberationSans-Regular.ttf` and `assets/fonts/OFL-Liberation.txt` | Liberation Fonts, Red Hat/Google, https://github.com/liberationfonts | SIL Open Font License 1.1, full notice bundled | Level 1 UI font. |

The original runtime-generated atlas in `src/core/Art.cpp` remains a fallback for Levels 2 and 3 until the visual slice is approved. The original text maps were authored for RoboRescue. SFML 2.6.0 is pinned and statically linked. No external sound asset is bundled in this slice.
