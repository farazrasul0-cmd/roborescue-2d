# Release acceptance and evidence

**Operator decision on RC3.1** — “RC3.1 approved” at `c19b675e57a060bdbd59eea7419c7768742c2363`. This closes the game development review. The integration branch keeps the game, physics, assets, CMake configuration and C++ tests unchanged. Approval does not confer release, merge, instructor or submission authorization.

## Operator history

| Build | Git revision | Scope of report |
|---|---|---|
| Phase 1 | f4c343a1cbf61a1b44869f9aa17bb217e51e91a0 | Week 11 identifies the packaged build. P1-01–10 passed. The subsequent ASCII title change received CI verification only. |
| Phase 2 | 179db79dc2f8ea8e45471c6b1ba8169f64f7b1b7 | Windows 11. P2-01–04 and 06–20 passed, P2-05 not run. Reported inaccessible energy cells. |
| Phase 2.1 | 65633598cf0281f0fc87808acac9b5e445549eae | P2-05 and all five revised laboratory pickups passed. |
| Phase 3 | af1a27a80104e52c42b54f1d3b646301dc7727de | P3-01–18 passed. |
| Phase 4 | bc1cd5d0e15c2f4960c5feda27526730e57c9fb0 | P4-01–21 and 23–25 passed. P4-22 not run. |
| 4.1C | 8a76f9928101a8b2184341ab046827e87b759ff0 | HIGH and LOW visibility and all three laboratory floors approved. |
| 4.1D | 134cdc19540b766c6af20978429e54d19b4e033d | E released the restraints but the unit stayed standing. |
| 4.1D2 | 2c0df9d29ea1550a251470ad831f452609b8d9a7 | Operator reported all passed after contact rescue returned. No individual results. |
| Integrated campaign | fe8660b62b0bd7e47b6be3eecb7d7e95c60fc8c2 | All passed with intermittent jump or landing lag reported. |
| 4.1E | aa5e452461de2cd03d911d9ccff2b74a7054c0da | Permission to continue, no per-check manual record. |
| RC1 | 92095344abe2838cb856b071e8fe4b129ed98a93 | Automated evidence. No itemized manual results supplied. |
| RC2 | b300e0b78662dc6343bb080daa868ff0d5164773 | Academic corrections. No itemized manual results supplied. |
| RC3 | 92711124b8aefb3286ac113776c2f7b0dc4b067b | Alt+Enter and V worked. The native Maximize button was disabled. |
| RC3.1 | c19b675e57a060bdbd59eea7419c7768742c2363 | Overall approval. The individual [checklist](FINAL_ACCEPTANCE_CHECKLIST.md) remains an unfilled template. |

## Integration evidence

PRs 1–6 contribute 1, 5, 6, 2, 1 and 26 commits in order. Each comparison was ahead with zero commits behind. The 41 unique commits descend from main at a1cb756b6be5ca97c7735e1e6e70bb3fd10cd28e. An integration branch starting at PR 6 preserves the sequence. A future history-preserving merge can integrate the chain once. Avoid replaying the six PRs separately.

The [approved build run](https://github.com/farazrasul0-cmd/roborescue-2d/actions/runs/49821954685) passed 195 cases in each Windows configuration. The integration review repeated all 195 cases locally using GCC 14.2, C++17, warnings as errors and a temporary driver following CMake registrations. They passed again under AddressSanitizer plus UBSan with leak detection disabled. These runs exclude SFML. The release workflow writes the actual Windows case list to TEST-RESULTS.txt in the source ZIP. Use BUILD-COMMIT.txt to match evidence with the integration PR.

| Evidence | What it establishes |
|---|---|
| p4_repeat_campaign, p4_victory_replay and campaign route tests | 20 input-driven campaign cycles, 9 rescues, 21 cells, 5 kits, 3 exits, 8,675 points, Victory and reset |
| campaign_factory_walk/skills and campaign_control_walk/skills | Ordinary and ability routes, seven lifts, three floors per later sector and security shutdown |
| d2_carry, rc_boarding, rc_load_stress | Moving deck, 480 delayed boarding schedules, 500 sector restarts |
| course_boards, course_invalid, course_fallback and motor tests | 256 seeds, invalid layout rejection, bounded fallback and independent clearance credit |
| display tests, Windows native check and SFML probe | Aspect calculations, native window commands, scripted switches, landing, HIGH and LOW frames. No physical keyboard or mouse claim. |
| Map utilities and optional gate tests | Production structure, malformed-input rejection, Python gate timing and contact |

The workflow uses software graphics and null audio where hardware is unavailable. It cannot establish audible quality, an independent clean-machine launch, physical input latency or resolution of the earlier lag. See [limits](KNOWN_LIMITATIONS.md). No individual operator outcome is inferred from CI.
