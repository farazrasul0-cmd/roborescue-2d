# RoboRescue v1.0.0 review limits

- Windowed startup and borderless fullscreen use the primary desktop. The setting lasts until exit. After changing desktop resolution, toggle again. Re-press held controls after switching. Software-driver screenshots and scripted single-tick timing cannot establish real-device smoothness.

- Earlier intermittent jump or landing lag remains unresolved pending measurements. The 60 FPS and 16.67 ms targets depend on the PC, refresh rate, scene and drivers. Simulation runs at 60 Hz with no interpolated poses. Higher refresh rates may repeat a pose. Severe stalls discard excess simulation time.
- F8 reports wall time on the application thread. Submission can include driver stalls. Present can include waiting for vertical sync. No GPU timer, total draw-call counter or physical keyboard latency measurement is available. Diagnostics add some work. CSV export is manual, requires a writable folder and replaces the previous snapshot.
- All modes use direct SFML drawing. LOW skips optional effects. Brightness still works. Test visibility and sound on the target machine.
- Settings and scores last for the session. No saved game or persistent leaderboard. Missed objectives require backtracking or restarting the current sector. Automated routes cannot exhaust all player inputs.
- Use Windows 10/11 x64 with working graphics drivers and audio output. Keep the full extracted folder together. If narrow-path asset loading fails, retry in a short ASCII path. CI uses a developer image. Independent clean-machine launch, sound quality and operator performance remain pending.
- The operator approved RC3.1. The packaging revision awaits release authorization. No final academic submission or publication is implied.

## Limited graphics drivers

The initial Windows runner exposed a 1024 px texture limit. Larger uploads prevented startup even in fallback mode. RC2 now caps each uploaded dimension to the driver limit and remaps atlas coordinates and background scaling. Files, world dimensions and physics are unchanged. Very limited drivers can show reduced detail, direct rendering and no vertical sync. The hosted graphics check uses SFML texture capture and null audio. A 1024-wide desktop clipped the edges of the 1280-wide window. Smaller desktops now fit a 16:9 client area inside the display while retaining the original logical view. Text may appear smaller.
