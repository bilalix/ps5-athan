# C02 — Finite heartbeat and process lifecycle probe

Date: 2026-12-04 (Europe/London). Status: short-run survival/termination PASS for this single run after [independent exit follow-up](C02_EXIT_RECOVERY.md). The original transfer timeout and intermediate failures below remain part of the evidence.

## Authorization and setup

The user approved proceeding with the bounded heartbeat/gameplay test after the notification smoke test. The intended game is Lies of P (user-selected). Stack is the user-reported baseline in [CONSOLE_SETUP.md](CONSOLE_SETUP.md), with installed elfldr v0.28 still assumed. Console model and component hashes are unverified. Console address is read only from ignored local settings.

## Probe behavior

`make heartbeat` builds probes/heartbeat/main.c against the pinned SDK. It uses CLOCK_MONOTONIC and nanosleep, writes one startup line containing its PID, closes stdin/stdout/stderr, and requests native notifications at startup, every 30 seconds, and completion at approximately 180 seconds. It then returns from main. Sub-second deadline truncation permits completion just under 180 elapsed seconds. Seven notifications maximum; no audio, storage writes, listening server, game modification or console-wide process control. The SDK's own startup/runtime still has the platform behavior described in the toolchain guide.

The timer bounds intended execution while SDK/kernel calls make progress; it is not a watchdog against a stalled platform API. Completion notification means main reached its return path, not independently proven cleanup. The observer checks the target PID separately before/after the run. Returning to home and actual gameplay must be reported by the user.

`make observer PID=<pid>` builds a separate short-lived read-only targeted KERN_PROC_PID query. It uses a size query followed by a capped allocation (256 KiB), validates the returned record and distinguishes PRESENT, ZOMBIE, ABSENT and errors. It never signals or terminates a process and never dumps other process details. An ABSENT result after earlier PRESENT establishes that the recorded PID no longer exists at query time, not an application exit status or universal no-leak guarantee. PID reuse and ABI limitations must remain visible.

## Build and sender

- SDK: 6dfb63e80473652badecb1bbe56897a884fd0733; Clang/LLD 18.1.3.
- Heartbeat ELF: 114712 bytes, SHA-256 03e2bd961425fd777b67669c7d54b2a182020a09f36b767d1c6c6fa17ebeca4e.
- Two clean heartbeat builds matched; compile flags include -std=c11 -Wall -Wextra -Werror -O1 -g.
- Build manifests under build/probes/ record source/tool hashes, base commit and local dirty state. Snapshot manifests accompany this record.
- tools/send-probe.py reads only ignored connection settings, verifies artifact and source-input hashes, uses an exclusive per-attempt record and bounded socket operations, and prints only allowlisted probe protocol lines. Raw output stays in ignored .local/private/. It disconnects once a startup/observer line arrives; no automatic resends.
- Explicit send tool exists separately from Makefile build targets. Do not send probes without applicable user authorization. Never publish ignored connection settings or raw responses.

## Observations so far

| Europe/London time | Action | Result |
|---|---|---|
| 20:47:52 | One heartbeat transfer, sender then disconnected | ATHAN_C02 START pid=106 duration=180 received; sender closed at 20:47:52.951 |
| 20:48:01 | First observer for PID 106 | ERROR errno=12 (ENOMEM); initial fixed-size query did not accommodate kernel response size; no process-state conclusion |
| 20:48:41 | Corrected two-step observer for PID 106 | PRESENT, received by 20:48:44; process existed about 51 seconds after heartbeat sender disconnect |
| 20:49:54 | Same corrected observer, mid-run | PRESENT; process existed roughly two minutes into run |
| 20:51:20 | Planned observer after expected completion | TCP connected, but sendall timed out before completion; no observer output; no termination conclusion |

The first observer ELF was 136184 bytes, hash a91fd91fd21b0d02e2196f2527634790d9677b114e4be7e687618901ec07cdbe. Its build manifest is retained locally. Corrected observer ELF: 136536 bytes, hash 0cef1223be8a3affc1ac2c3c80abddb1374dfc47c44a14200b6ac45ec413e8b0. The corrected query follows the pinned SDK process sample's two-step sizing pattern. A successful compile did not validate the initial fixed-buffer assumption; the hardware error and correction are deliberately retained in this record.

## Outcome and remaining evidence

Observed: startup, two independent PRESENT queries after sender disconnect, user-reported notifications before/during/after Lies of P, and user confirmation that COMPLETE appeared, heartbeats stopped and the PS5 remained responsive. Notification/gameplay-delivery subtest C04 passes for this single reported run. C02 remains PARTIAL because independent termination was not established and controlled cancellation/long-duration reliability were not tested. Exact transition times and repeatability remain unrecorded. Do not infer clean exit from TCP EOF or the completion toast alone.

User gameplay evidence: the user reported seeing the notification before starting Lies of P, while playing, and after closing the game. This supports notification delivery and process survival across that single reported launch/play/exit sequence. Exact transition timestamps, game version and repetition count beyond this single run are not established. The user subsequently answered yes to all three follow-up questions: COMPLETE appeared, heartbeats stopped and PS5 responsiveness continued. That establishes the observed completion behavior, while process absence/exit status remain unverified.

Final observer limitation: the post-deadline sender connected but did not finish sendall within the 5-second send timeout; measured total duration about 8.13 seconds, zero response bytes, no protocol marker. Some ELF bytes may have reached the remote socket; the transferred amount is unknown because sendall failed. The observer may not have executed. No resend was attempted. A possible loader/network problem must be distinguished from heartbeat termination; neither a hung console nor a clean exit is established by this transport result.

User follow-up resolved: yes to COMPLETE, stopped heartbeats and responsiveness. The application reached its completion notification path, but independent process termination is still unknown. Next investigate the observer/loader transfer timeout before additional payload tests; do not resend automatically or advise an unnecessary forced shutdown solely from that timeout. No further console interaction was performed for this confirmation.

## Final follow-up

The user authorized diagnosis, the loader responded to an empty request, and a later read-only process snapshot reported PID 106 ABSENT. Independent termination evidence is now obtained; see [C02_EXIT_RECOVERY.md](C02_EXIT_RECOVERY.md). The earlier PARTIAL conclusions above describe the evidence available then and are superseded only for the missing process-presence check. Exit status, exact exit timestamp, longer soak and full resource accounting are still unknown.
