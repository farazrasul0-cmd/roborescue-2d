# Week 15 | RoboRescue release candidate

The objective was to investigate jump lag, preserve the accepted campaign and prepare a reproducible Windows review build. The operator authorized Phase 5 without supplying new detailed acceptance results.

I/O and rendering review identified repeated enemy snapshots, unnecessary LOW rendering passes and repeated loop polling. RC1 reuses buffers, bypasses unneeded composition and limits catch-up. The F8 overlay and optional F12 snapshot separate fixed updates, audio, drawing and presentation. The audio mix now has independent music trim and missing event cues. All level geometry and player physics are unchanged.

Local tests grew from 172 to 180, including 480 varied boarding schedules, 20 campaign replays and 500 stress restarts. All passed under GCC and ASan/UBSan with leak detection disabled due to tracing. The test driver now delays actual input edges. See the [report](../PHASE5_TECHNICAL_REPORT.md) for measurements, deployment and remaining uncertainty.

Next checkpoint is Windows operator review. Collect genuine screen and timing evidence, test sound and record the checklist before deciding on release. No final submission has been made.

## Limited graphics drivers

The initial Windows runner exposed a 1024 px texture limit. Larger uploads prevented startup even in fallback mode. RC1 now caps each uploaded dimension to the driver limit and remaps atlas coordinates and background scaling. Files, world dimensions and physics are unchanged. Very limited drivers can show reduced detail, direct rendering and no vertical sync. The hosted graphics check uses framebuffer readback and null audio.
