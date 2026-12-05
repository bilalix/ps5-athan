# C01 — Authorized retry and notification smoke test

Date/time: 2026-12-04 20:41:33 Europe/London (UTC+00:00).

Result: notification smoke test PASS (user-observed on console). C01 remains PARTIAL: clean process exit has not been independently verified. This does not establish gameplay survival, background notification behavior during a game, audio, rest-mode survival or general firmware compatibility.

## Setup and authorization

Following the [initial connection refusal](C01_INITIAL_ATTEMPT.md), the user reported forgetting to enable elfldr, enabled it and explicitly requested another attempt. One deliberate retry was made; no automatic resend occurred.

Stack remains user-reported firmware 13.60, kstuff-ng 1.03, WebKit autoloader 0.8.4 and Shadow Mount Plus 1.7 beta 12. elfldr.elf v0.28 remains assumed rather than verified from the installed binary. Model, active game/home-screen context, exact loader hash and run-to-run repeatability are unknown. See [console setup](CONSOLE_SETUP.md).

## Artifact and method

The same unmodified SDK hello_world sample was used without rebuilding or changing it:

- SDK: 6dfb63e80473652badecb1bbe56897a884fd0733; Clang/LLD 18.1.3.
- ELF size: 112608 bytes.
- SHA-256 rechecked before retry: c048b9aef37d0ed96e2b084eb754135c9f3e97113a390f9f0c33efd9d7f8b955.
- Build provenance: [M0a manifest](../deployment/m0a-build.json); project base commit e0336c6ec52e93960d8bd1c44afd73c976ea8409 with local changes.
- Sender: same bounded raw-TCP/sendall/write-half-close approach as the initial attempt, using a separate exclusive retry marker to preserve the first record and prevent duplicate invocation.
- Endpoint: privately configured console on TCP 9021. Address intentionally omitted.

## Evidence and outcome

Sender connected and sendall completed. No response bytes or peer EOF were observed before the 15-second receive wait timed out. Total measured sender duration was approximately 18.935 seconds. Closing the sender after this timeout is not proof of payload completion or failure. No remote error text was received, but the absence of a response is not an exit-status acknowledgement.

The user then selected: "Notification appeared; PS5 responsive" when asked whether Hello, world! appeared on the TV and the console still responded normally. This is user-observed physical-console evidence that the loaded sample reached its notification call on the current setup. No screenshot, device log, process listing or exit code was collected.

The sample source returns after its notification API call, but source intent alone does not independently establish runtime cleanup. C01 clean-exit evidence is outstanding. C04's background/gameplay-specific acceptance criterion remains NOT TESTED because game state was not recorded. C02 and C03/C05–C12 remain NOT TESTED.

Local sender/response/metadata files remain under ignored .local/private/ with restricted permissions. No address or raw device log was committed or pushed.

## Next action

Prepare the separate finite-duration heartbeat/lifecycle probe described in [the toolchain guide](../deployment/toolchain.md#next-probe-design), with observable start, heartbeats and completion plus a way to establish process exit. Review its exact behavior before the next console send. Do not resend the hello-world sample to infer lifetime. During a subsequent authorized test, record game/home transitions, elapsed duration, output and console responsiveness. No broader application implementation or further payload send is authorized by this single retry.
