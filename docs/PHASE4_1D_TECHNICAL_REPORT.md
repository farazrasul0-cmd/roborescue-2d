# Phase 4.1D — interactive rescue vertical slice

## Approval and scope

The operator reported **Phase 4.1C HIGH/LOW visibility and all three Level 1 floors PASS** on commit `8a76f9928101a8b2184341ab046827e87b759ff0`. No Windows version, genuine Phase 4.1C screenshot or FPS number accompanied that report. This satisfies the D0 approval gate as reported by the operator; it does not validate this D1 executable. D1 modifies only the Level 1 rescue interaction and hound behavior. Levels 2/3 retain their Phase 4 maps, art and contact-rescue contract until their own approval gate. The prior C artifact remains available.

## Rescue contract and state machine

`InputState` records a fresh E press and clears it on focus loss, pause or reset. The Level 1 `World` finds the nearest **Captive** survivor within 76 px between player and survivor centers, with deterministic index tie-breaking. An 8 px sampled tile ray blocks interaction through solid geometry. E outside range has no effect; player contact alone never increments rescue. `LevelDefinition::interactiveRescue` enables this policy only in the Laboratory production map. Factory, Control Center and older test maps retain legacy contact rescue to preserve their accepted behavior until campaign expansion.

The `Survivor` SFML-independent fixed-step controller has `Captive -> BeingRescued -> Recovering -> Rescued`. Release takes 1.0 s, then recovery takes 0.8 s. During release, moving beyond the range, losing line of sight or taking damage resets to Captive. Once the locks open, recovery completes even if the player walks away. Damage immunity is not granted. Only the transition to Rescued increments the objective and clears the active flag. Repeated E and later ticks cannot duplicate it. Pause does not call `World::step`; restart constructs the original captive condition. All timers use the fixed 1/60 s step.

The new AI-assisted six-cell sprite sheet shows captive/slumped, strained chains, tool unlocking, detached chains/visor waking, rising and standing states. Each 512 × 512 cell uses a center-bottom foot anchor at scale 0.125. The existing player's crouch pose communicates tool use; the tool/lock is drawn in the survivor sheet. The free unit remains on screen. The renderer selects frames from logical state and elapsed time, shows a contextual prompt and labels, and uses existing completion particles. Visual animation quality awaits actual Windows review.

## Security hound

The laboratory hound retains a supported upper-walkway patrol zone within five tiles of its spawn. `houndCanSee` checks a 185 px forward range, 78 px vertical tolerance and 8 px sampled solid-tile occlusion. The `World` controller cycles Patrol, Suspicious (0.3 s warning), Pursue (95 px/s), Search (0.8 s) and Return (70 px/s). It tracks a last known horizontal position, loses the target after 0.5 s without sight, stays within platform endpoints and resets on R. The existing collision damage and one-second protection remain. Sensor color plus ?/! indicators expose suspicion and pursuit. There is no pathfinding, EMP disablement or flight behavior in D1.

## Verification and limits

The 118 existing CTest cases remain registered; Phase 4 route tests were deliberately updated to press E, wait for confirmation and continue via legitimate movement. Thirteen additional D1 tests cover interaction range/occlusion, no contact rescue, state timing, interruption, pause, restart, duplicate prevention, perception, warning/pursuit/return and hound bounds. Local GCC 14.2 C++17 with `-Wall -Wextra -Wpedantic -Werror`: **131/131 passed**. Windows Debug/Release results, package inspection, genuine visual screenshots and operator acceptance must be recorded against the final D1 head separately.

The full story, dash/EMP, six unique rescue scenarios, different enemy types, elevators, moving platforms, terminals, guardian and audio remain future gated work. D1 is a deliberately focused first rescue interaction; no Phase 5 work is included.
