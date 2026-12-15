# Phase 5 | Release candidate 1

## Evidence and scope

The integrated campaign passed operator review at fe8660b62b0bd7e47b6be3eecb7d7e95c60fc8c2 with intermittent jumping and landing lag. Later builds adjusted pose timing, camera anchoring and particle batching. The operator's “done. next?” authorized Phase 5 from [aa5e452](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49512245489/artifacts/16865066647). No per-check approval or confirmed lag resolution follows. The 107 source files matched the PR head before work. All 172 baseline cases passed under GCC.

## Investigation

| Area | Evidence and action | Remaining question |
| --- | --- | --- |
| Events and pacing | Poll before simulation. Vsync only. Previous cap allowed roughly 15 ticks. Limit admitted wall time to five ticks, discard suspended time on focus, reset, export and pause transitions. | A fixed step can defer handling until the next tick. Physical input latency is unknown. |
| Jump and camera | Preserve the 74.37 px discrete rise, two-tick takeoff and landing poses and 80 px airborne camera margin. Floor changes use exponential following. | Visual hesitation and actual long frames need separate observations. |
| Rendering | Previously created enemy lists twice during play and once more in debug. Reuse one snapshot and light vector. Skip distant machinery, collectibles, actors and lights. Use stack fans. Terrain and particles were already batched. LOW skips off-screen passes and samples alternate particles. | Driver, texture changes, text construction and draw commands still cost time. No direct GPU timings. |
| Resources | Textures, shader, font and sound buffers are created outside steady gameplay. SFML may lazily rasterize glyphs. Removed unused survivor texture load and legacy Art.cpp from game build. | First-use stalls remain possible. No streaming or repeated file reads during a jump. |
| Audio | Three music channel status checks ran on every frame. Switch on state changes, trim effects and music, suppress muted starts and add distinct detection, electrical and guardian sounds. | F9 comparison and per-frame audio timing can narrow a hitch. No listening claim. |
| Physics and AI | Axis resolution visits the covered tile range. Enemy checks use range limits before tile visibility. Lifts and timed hazards advance each fixed tick. Preserve layouts and behavior. | Small lists still use linear scans. No evidence requiring new spatial indexing. |

## Measurements

Debian 13 GCC 14.2, C++17, -O1. A temporary headless microbenchmark used the five-enemy Control spawn, 100000 iterations and seven runs. Median total CPU-side elapsed time was 6.86 ms for two by-value enemy snapshots per iteration and 2.53 ms for one reused snapshot read twice. Only snapshot construction and size reads were measured. The difference is small and cannot explain intermittent lag by itself.

F8 maintains the last 240 play frames and session peak since reset. FPS = 1000/frame_ms. Average FPS = 1000 times sample count divided by their total milliseconds. P95 and P99 use sorted nearest ranks. Summary values display on the next draw. Sim includes fixed updates and visual stepping, excluding timed sound dispatch. Submit precedes display. Present measures display on the calling thread. Events and other work also contribute to the whole interval. F12 exports chronological samples and motion data. Compare outliers to vy, grounded transitions, updates and the timing columns. Repeat the same input with HIGH, LOW and muted effects. No continuous logging.

## Regression evidence

GCC passed 180 distinct cases with warnings treated as errors and again with AddressSanitizer and UBSan. LeakSanitizer could not inspect threads under the sandbox tracer, so the successful sanitized run used ASAN_OPTIONS=detect_leaks=0. No leak-free claim. The scanner test compares event counts to explicit integer conversions to address MSVC C4805.

- Twenty full campaign cycles through Victory and replay. Production objectives remain 9 rescues, 21 energy cells, 5 repair pickups, 3 exits and 8675 points. Ordinary and tactical routes retain all rewards. No abilities are required.
- rc_boarding exercised waits from 0 through 239 ticks at both return lifts on each later map. The old probe sometimes released an already queued jump. The new driver delays the press itself and asserts both waits expire. All 480 runs completed with no damage.
- rc_load_stress ran 500 restarts of 300 ticks each with repeated abilities, five enemies and particle bursts bounded at 96. Additional tests cover event latching, pause on scanner lock, active guardian reset, pursuit audio and rolling statistics.
- A short local /proc sample of release-test processes showed peak resident sizes of 1876 KiB for load stress, 1872 KiB for boarding and 1880 KiB for repeated campaigns. These observations exclude SFML and do not establish long-term memory stability.
- Python accepted all three production maps and rejected 17 malformed fixtures. Each sector starts with 3 HP and 50 power. Floor and timed-hazard placement stayed unchanged. Jumping costs no energy. The upper electrical gate warning lasts 60 ticks. Traversing 32+56 px at 180 px/s takes about 30 ticks. A missed long lift returns on a 440-tick cycle. Human timing remains under review.

## Deployment

Windows RC1 builds the feature head with pinned SFML 2.6.0 on VS 2022 and runs CTest twice. The workflow checks imports, executable-relative PNG and map loading from a path with spaces, and failure on a missing map. A separate hosted graphics probe attempts menu and two gameplay frames using null audio. Inspect the actual workflow log for outcomes. This runner has development tools. Use FINAL_ACCEPTANCE_CHECKLIST.md for real-device verification. Optional persistent scores and settings remain deferred.

## Limited graphics drivers

The initial Windows runner exposed a 1024 px texture limit. Larger uploads prevented startup even in fallback mode. RC1 now caps each uploaded dimension to the driver limit and remaps atlas coordinates and background scaling. Files, world dimensions and physics are unchanged. Very limited drivers can show reduced detail, direct rendering and no vertical sync. The hosted graphics check uses framebuffer readback and null audio. A 1024-wide desktop clipped the edges of the 1280-wide window. Smaller desktops now fit a 16:9 client area inside the display while retaining the original logical view. Text may appear smaller.
