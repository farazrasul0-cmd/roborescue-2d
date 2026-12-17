# Explaining RoboRescue to Dr. Zhang

Start with the goal. A service robot must recover nine stranded units across three sectors and reach evacuation. Show the menu and press Enter. Use F8 to connect the screen to the implementation. Paths starting with a class file below refer to src/core unless otherwise indicated.

## 1. Motion and gravity

Show a standing jump, hold Space through landing, then jump onto a step. In Game.cpp, Game::handleEvents maps presses to InputState.cpp. setJump stores one rising edge. consumeJump removes it once. Player::step in src/entities/Player.cpp requires ground contact. Game::run accumulates real time and uses dt = 1/60 s for repeatable updates. The frames displayed by the monitor can differ from the number of updates.

The default SFML screen origin is at the upper left. Rows increase down the image, so upward velocity is negative. Without gravity the initial upward motion would continue. Each step adds 980 dt to vertical velocity, then adds velocity times dt to y. Walking is 180 dt = 3 px per tick. F8 shows negative VY on ascent, positive on descent and zero on landing.

The continuous ideal reaches its apex when v = 0. From v² = v₀² + 2g Δy the rise is 390²/(2×980) ≈ 77.60 px. In this simulation the velocity changes before position. Only 23 steps have negative velocity. Summing them gives 390×23/60 − 980×23×24/(2×60²) ≈ 74.37 px. Two 32 px tiles fit. Three do not. See p4_multifloor_jump_budget.

## 2. Collision and moving floors

Show a wall and ride a Factory lift. TileMap.cpp intersects requires overlap in both X and Y. Touching edges alone do not overlap. Player::step moves horizontally, checks tile indices obtained by flooring coordinates divided by 32 and clamps to solid faces. Then it moves vertically and resolves ceilings or floors, clearing vertical speed. A small edge tolerance avoids counting the next tile on exact contact. The 56 by 72 rectangle is independent of image size.

In Machinery.cpp, Rail::advance and Lift::step clamp to endpoints and reverse. World::step passes deck displacement into Player::step. A grounded rider moves with the deck. Descending feet can land on its top. The lift checks the proposed rider box before carrying into a ceiling. Watch the F8 boundaries during a ride. Machinery::dangerous and arcPhase check the same rectangle and phase that LaboratoryVisuals::devices draws. An electrical warning is safe until activation. Damage starts one second of protection.

## 3. Rendering

Walk past the laboratory equipment and switch F1 between HIGH and LOW. LaboratoryVisuals.cpp loads raster images into reusable textures. anchored selects a sprite rectangle from an atlas, scales it and aligns its bottom center. Ordinary alpha blending approximates output = alpha × sprite + (1 − alpha) × background. VisualDynamics.cpp VisualAnimation::step selects states and frame selects atlas indices. Run poses alternate with elapsed time. Rising, falling and landing use different poses.

LaboratoryVisuals::prepare builds terrain vertices from neighboring tile types. CameraController::step moves a fraction 1 − exp(−8 dt) toward a clamped target. followHeight holds the previous floor through a normal jump. LaboratoryVisuals::render uses a world view, effectively subtracting the camera and multiplying by zoom. The HUD uses a centered 1280 × 720 logical view with the same fitted viewport as the world. LaboratoryVisuals::background multiplies horizontal camera travel by different fractions so distant artwork moves more slowly.

SceneRenderer.cpp begin and finish clear the window and draw an alpha tint plus soft circle layers behind the foreground. F5/F6 vary the background and F7 changes glow. Shader code is excluded by default.

## 4. Decisions, objectives and scoring

Approach a hound. World::advanceHound moves among patrol, suspicion, pursuit, search and return. EnemyPerception.cpp houndCanSee filters direction and distance. Interaction.cpp unobstructed visits successive grid crossings until a solid tile or the target. The drone also changes altitude. A scanner uses warning, discharge and cooldown. Show the state with F8. Audio.cpp Audio::update reacts once to a new state. F disables visible nearby enemies temporarily.

Machinery::Machinery uses a seeded mt19937 generator. The remainder modulo 13 plus 36 sets motor speed in the range 36–48 px/s. Restart to show seed 4102. Required geometry and rescues stay fixed. Machinery::advance wraps a counter every 240 ticks. arcPhase offsets it by column. Prediction comes from deterministic phases.

Touch a captive and keep walking. Survivor::step advances the animation while World::step credits the rescue once. World::nearbyTerminal checks center distance at most 74 px and visibility. World::security consumes E once, changes links and unlocks the door when all links are active. World::ready also requires every rescue. MissionSession::advance banks completed totals. Statistics::score in include/roborescue/World.hpp yields 9×500 + 21×50 + 5×25 + 3×1000 = 8675. Retry replaces the current attempt. Replay clears the campaign.

## 5. Engineering and verification

src/main.cpp loads maps beside the executable. Game owns the session, renderer and audio by value. Textures outlive drawing calls, and buffers are declared before their sound channels so channels are destroyed first. Simulation accepts InputState without SFML. tests/CampaignRoute.hpp drives real actions from spawn, and tests/ReleaseTests.cpp checks timing and repeated delays. scripts/validate_maps.py validate scans rows and clearance. Syntax checks cannot prove reachability.

Open the GitHub PR history and show a focused commit, then the Windows release verification workflow in .github/workflows/windows.yml. CMake pins SFML. CTest runs Debug and Release. scripts/Package-Windows.ps1 checks DLL imports and hashes files. Show BUILD-COMMIT.txt alongside the PR head. F8 and F12 demonstrate how to investigate a hitch. Compare the exported simulation, audio, submission and presentation intervals. Never equate CPU submission with GPU execution or a simulation tick with a measured frame.

Course references are in COURSE_KNOWLEDGE_MAPPING.md. Disclose Codex assistance with implementation, tests, explanations and sound synthesis, and OpenAI image generation for the artwork. See ASSET_CREDITS.md.

## Short viva rehearsal

1. **Why does the game use a fixed tick?** Demonstrate the 3 px movement step. Explain why a slow render frame may trigger several updates and why stalls are capped.
2. **Why does the robot miss a three-tile rise?** Derive the 74.37 px ascent and compare it with 96 px. Show the camera holding its anchor through a jump.
3. **How can a random layout be safe?** Open Practice.cmd. Repeat its seed, explain the bounded generator and show the input-driven validation and fallback.
4. **What survives a restart?** Compare the banked sector score with the current attempt. Cross a motor twice and explain why only one clearance is credited.
5. **What was learned in class and what was added?** Contrast lecture examples of moving objects and conditional logic with the project's visibility checks and state transitions. Identify AI-assisted assets, programs and limitations using the audit.
6. **How does resizing affect collisions?** Maximize, restore and toggle Alt+Enter. The display changes the viewport. Player and tile coordinates stay in world pixels.
