# First milestone: background delivery feasibility

Status: M0a completed. After an initial refusal, [one authorized C01 retry](compatibility/C01_RETRY_01.md) produced a user-observed Hello, world! notification with a responsive PS5. C01 is partial pending clean-exit evidence; a later [C02 run](compatibility/C02_HEARTBEAT_01.md) has user-observed game-survival and notification evidence, and [a follow-up snapshot](compatibility/C02_EXIT_RECOVERY.md) confirmed the heartbeat PID absent. The [first TV tone test](compatibility/C06_TV_AUDIO_01.md) completed native API calls and terminated but was inaudible; audio feasibility remains unresolved. See [toolchain evidence](deployment/toolchain.md). This milestone determines whether the proposed product is feasible before full application implementation. It does not claim rest-mode survival or autostart.

## Prerequisite: M0a toolchain bootstrap

Completed locally: Ubuntu/tool inventory, pinned SDK and LLVM setup, upstream sample/license inspection, SDK build, unmodified hello-world ELF build and ELF/import/hash inspection. Commands are `make toolchain` and `make sample`; recorded versions, results and limitations are in [the toolchain guide](deployment/toolchain.md). Console deployment requires authorization and a known recovery path.

## M0b: four experiments

| Experiment | Procedure | Pass evidence |
|---|---|---|
| 1. Load and exit (C01) | Load a minimal ELF through the actual loader, observe startup, then exit cleanly. | Application startup/build identity is visible; exit is observed. A completed TCP send alone is insufficient. |
| 2. Remain alive (C02) | Run a heartbeat, disconnect sender, enter a game, return home and exit the game. Stop the probe through a validated mechanism before reloading. | Heartbeats continue through recorded transitions; controlled stop succeeds. Record duration and repetitions. |
| 3. Background notification (C04) | Send one English notification while a game is running. | Notification is visible and the game and probe remain operational. Arabic rendering is a later independent probe. |
| 4. Play and stop audio (C06/C12) | Start at low app gain with a short tone, then a short licensed PCM sample during gameplay. Explicitly cancel playback. | Sample is audible, cancellation releases audio resources, and game-audio behavior and service stability are recorded for the tested route. |

## Evidence and exit decision

Use the evidence template in PROJECT_SPEC section 4. Store records under `docs/compatibility/` when actual experiments begin. Record console firmware/model, kstuff/loader/SDK versions, probe source/artifact identity, steps, game/output route, observed result, duration, repetitions and limitations. Missing facts remain unknown.

After these experiments, record one decision: proceed with the background audio design; investigate a concrete failed capability; or propose a reduced scope/alternative launch model for user review. Notification-only success does not complete the Athan audio objective.

Before full implementation, resolve remaining relevant C03–C12 probes, service shutdown, pairing bootstrap and configuration-change policies. Approve the concrete application design after reviewing evidence. Do not begin the web UI or complete prayer engine merely to bypass an unresolved process/audio gate.

Current audio gate: subsequent [gain/routing/focus diagnostics](compatibility/C06_ROUTING_DIAGNOSTICS.md) still found no usable plain-ELF route. [Launch-model options](decisions/AUDIO_LAUNCH_MODEL.md) are proposed for user review; M0b audio is incomplete and no notification-only scope has been approved.

Latest audio evidence: a separately registered [native app test](compatibility/NATIVE_AUDIO_APP_TEST_01.md) produced audible foreground sound and normal closure. The original bare-ELF tests remain inaudible; this does not satisfy C06's during-game/coexistence requirement. Next prepare a bounded delayed-audio task independent of video rendering for a separately authorized transition test.
