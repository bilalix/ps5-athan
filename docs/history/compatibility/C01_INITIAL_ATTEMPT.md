# C01 — Initial hello-world connection attempt

Date/time: 2026-12-04 20:39:48 Europe/London (UTC+00:00).

Result: BLOCKED — TCP connection refused. No ELF bytes sent; target execution and clean exit remain NOT TESTED. This is a connectivity result, not a payload compatibility failure.

## Authorization and stack

The user explicitly confirmed the PS5 was ready and authorized the minimal hello-world test. One connection attempt was made to the privately configured console endpoint on TCP 9021; no network scan, automatic retry, loader replacement or console restart was performed. The destination is omitted from tracked records.

User-reported stack: firmware 13.60, kstuff-ng 1.03, WebKit autoloader 0.8.4, Shadow Mount Plus 1.7 beta 12. Installed elfldr.elf v0.28 is assumed at the user's request, not identified from the device. Console model, exact loader binary hash, game state and recovery behavior for this probe are unknown. Audio route preference is TV/HDMI; no audio test occurred.

Source inspection found upstream tag v0.28 resolves to our pinned loader-reference commit 569a642092ede64a5fc15f5f859d810bc20fe6e3. Its README documents raw ELF transfer to TCP 9021, and socksrv.c accepts ELF input and spawns a payload process. This does not prove the installed loader matches the tag.

## Artifact and sender

- Probe: unmodified SDK samples/hello_world/main.c and its Makefile, from SDK 6dfb63e80473652badecb1bbe56897a884fd0733.
- Compiler: Ubuntu Clang 18.1.3 (1ubuntu1); linker LLD 18.1.3.
- Artifact: build/probes/hello_world/hello_world.elf, 112608 bytes.
- SHA-256 immediately before send: c048b9aef37d0ed96e2b084eb754135c9f3e97113a390f9f0c33efd9d7f8b955.
- Project base commit: e0336c6ec52e93960d8bd1c44afd73c976ea8409, with local M0a/documentation changes; detailed build inputs are in the M0a build record.
- Sender: one-shot Python socket client, raw ELF sendall followed by write-side shutdown; 5-second connect/send bounds and 15-second bounded response receive. The SDK socat sender was inspected, but socat is absent. No package installation was needed.
- Sender refuses a changed ELF hash and creates an exclusive attempt marker before connecting to prevent accidental repeat execution.

## Observed result

ConnectionRefusedError (errno 111), after approximately 0.006 seconds. Connected: false. sendall completed: false. Response bytes: zero. No payload transfer or console-side execution evidence exists.

Possible causes include no listener on the assumed port, a different loader endpoint, or network rejection; the sender result cannot distinguish these. Do not claim the loader is absent or broken based on this alone.

Local settings, one-shot sender, attempt metadata and raw response file remain under ignored .local/private/ with restricted permissions. No address or raw device output is included here. Nothing was committed or pushed.

## Next action

Ask the user to confirm whether the autoloader reports elfldr loaded and which port it uses. Keep the current console state; do not advise a forced shutdown for a refused TCP connection. Resolve endpoint readiness before another deliberate attempt. C01 requires observable startup and independent clean-exit evidence after a successful transfer. C02–C12 remain NOT TESTED.
