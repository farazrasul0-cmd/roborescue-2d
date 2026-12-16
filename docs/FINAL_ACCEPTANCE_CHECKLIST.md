# RoboRescue RC3.1 Windows review

This is the original manual test template. See [the acceptance record](ACCEPTANCE.md) for overall approval. NOT RUN below means no itemized outcome was recorded here.

Record BUILD-COMMIT.txt, Windows version and changed settings. Mark each PASS, FAIL or NOT RUN. All entries start unverified. A timing export is useful for lag. No development tools are required.

| ID | Action and expected result | Result |
| --- | --- | --- |
| P5-01 | Extract into a new folder containing spaces and launch. Menu opens without the gameplay HUD. | NOT RUN |
| P5-02 | I opens controls, Backspace returns, Enter starts. Compare CONTROLS.txt. | NOT RUN |
| P5-03 | Walk, stop, turn, jump ten times and land on a step. Note any hitch. | NOT RUN |
| P5-04 | F1 cycles HIGH and LOW. Check platforms, hazards, text, sprites and landing visibility. | NOT RUN |
| P5-05 | Rescue both laboratory units, ride the shuttle and exit. | NOT RUN |
| P5-06 | Factory has three lifts, one terminal and three rescues. Follow the roof route in LAUNCH.txt. | NOT RUN |
| P5-07 | Control has four lifts, two links and four rescues. Cross during guardian cooling and shut down the core. | NOT RUN |
| P5-08 | Tap and hold Shift and F. Verify energy costs, cooldowns and no auto-repeat. | NOT RUN |
| P5-09 | Keep moving during rescue. Check single awards, cell disappearance, repair and caps. | NOT RUN |
| P5-10 | Check approaching enemy, scanner sweep, lock, discharge, barrier, guardian and lift sounds. | NOT RUN |
| P5-11 | Use F9, F10/F11 and brackets. Check mute, mix and sector loop transitions. | NOT RUN |
| P5-12 | P freezes lifts and warnings. Retry after failure. Prior levels remain credited. | NOT RUN |
| P5-13 | Enter advances only after clearance. Check time, counters and cumulative score. | NOT RUN |
| P5-14 | Check Victory, 8675 with every item, Enter for fresh replay, M then Escape to close. | NOT RUN |
| P5-15 | F8 shows hitboxes, seed, coordinates and rolling metrics. Toggle off/on to reset. | NOT RUN |
| P5-16 | Hold movement, Alt-Tab, release, minimize and restore. No stale motion or long catch-up. | NOT RUN |
| P5-17 | If available, run the ZIP on a separate Windows x64 PC without developer tools. | NOT RUN |
| P5-18 | After warm-up, sample 10 seconds per mode on the same route. Record AVG, Peak, P95, P99 and any hitch. Press F12 promptly to save recent frames. | NOT RUN |
| RC2-A | Cross a motor cleanly and pause. Return without double credit. Retry and take a hit. Check the new counter and unchanged score. | NOT RUN |
| RC2-B | Run Practice.cmd and reach the last board. Repeat the seed and compare. | NOT RUN |
| RC2-C | Check the menu, all three backgrounds at both ends, F5/F6 tint and F7 light effects without a shader directory. | NOT RUN |
| RC3-A | V changes the menu display label. Alt+Enter toggles without deploying. Check centered 16:9 content and all HUD edges. | NOT RUN |
| RC3-B | Toggle while jumping and riding a lift. Compare health, score and location. Pause, switch and resume. No restart or automatic advance. | NOT RUN |
| RC3-C | Alt-Tab and return in both modes. Verify sound, F8/F12 and ten jumps per mode. Test Practice.cmd too. | NOT RUN |
| RC3-D | Click Maximize and Restore in the briefing. Repeat after Alt+Enter twice during play. Verify full HUD, centered view and retained progress. | NOT RUN |

Save distinct HIGH and LOW snapshot copies before overwriting. A 60 FPS average alone cannot establish smooth pacing. For failures include sector, nearby landmark, action and observed result.
