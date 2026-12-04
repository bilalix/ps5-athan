# First milestone: background delivery feasibility

Status: planned; no probes have been run. This milestone determines whether the proposed product is feasible before full application implementation. It does not claim rest-mode survival or autostart.

## Prerequisite: M0a toolchain bootstrap

Inspect the existing repository and environment, record Ubuntu/compiler versions, inspect upstream SDK samples and license requirements, and select an exact SDK revision. Build the smallest supported ELF and record its source revision, build command and SHA-256. Do not assume the toolchain is installed. Console deployment requires authorization and a known recovery path.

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
