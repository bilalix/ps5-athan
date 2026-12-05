# PS5 Athan

A planned native PS5 service for offline prayer times, Athan delivery and local web configuration. Future scope includes adhkar reminders.

Current phase: feasibility testing. Notifications and a short payload-lifetime test worked across Lies of P launch/play/exit. Bare-ELF audio stayed inaudible, but a separately registered native sound-test app now produced an audible tone and closed normally. The baseline ELF notification produced an audible system blip in two separate Lies of P gameplay sessions. Custom audio during gameplay remains unverified. No full Athan service is implemented.

## Start here

- [Current status](docs/STATUS.md): established results, open gates and exact next action.
- [Native app test result](docs/compatibility/NATIVE_AUDIO_APP_TEST_01.md): successful foreground sound and normal closure.
- [Console baseline](docs/compatibility/CONSOLE_SETUP.md): reported/observed versions and evidence limits.
- [First milestone](docs/FIRST_MILESTONE.md): minimal feasibility gate.
- [Project specification](PROJECT_SPEC.md): proposed behavior, architecture and acceptance criteria.
- [Agent instructions](AGENTS.md): context recovery, scope and documentation rules.
- [Development log](docs/DEVELOPMENT_LOG.md): dated changes, actual checks and next steps.
- [Decision log](docs/DECISIONS.md): selected decisions and provisional designs.
- [GitHub and WSL workflow](docs/DEVELOPMENT_WORKFLOW.md): authentication, execution boundary and commit/push checks.

## Local build commands

`make toolchain` assembles the pinned local payload SDK; `make sample`, `make heartbeat`, `make observer PID=<pid>`, `make audio-tone` and `make audio-diagnostic` build feasibility payloads. `make native-audio` builds the separate media-app probe and deterministic ZIP. Build targets do not deploy. See [toolchain evidence](docs/deployment/toolchain.md) and [native app build/launch record](docs/compatibility/NATIVE_AUDIO_APP.md).

The project lives at `~/git/ps5-athan` in Ubuntu on WSL. Console addresses, credentials, full library/configuration responses and raw logs remain only in ignored local files. Generated tools/artifacts are ignored. Feasibility probes and their evidence are maintained on the experimental branch.
