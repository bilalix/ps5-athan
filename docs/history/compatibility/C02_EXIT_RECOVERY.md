# C02 — Transfer diagnosis and independent termination evidence

Date: 2026-12-04 (Europe/London). Result: loader responsive, transfer stall not reproduced, heartbeat PID 106 absent in a successful bounded process snapshot. This establishes termination evidence for the one heartbeat run; not its exit code or complete resource accounting.

## Investigation

Read the exact upstream elfldr v0.28 receive loop and verified that the observer ELF's section/header layout satisfies its framing. No sender/ELF mismatch was established. The failed transfer used a 5-second sendall timeout, which could not report how many bytes had been accepted before failure.

At 21:04:47, one empty connection to the known port, followed by write-side shutdown, returned the expected 38-byte unknown-payload response in 0.035 seconds. No ELF, command or URI was sent. This showed the loader request loop was responsive then. It does not identify the installed binary or explain the earlier failure.

Updated tools/send-probe.py to use a counted 16 KiB send loop with a 15-second total send deadline, retain 5-second connect/12-second response limits, and record phase, queued-byte count and monotonic durations. There is no automatic retry. An accepted local socket write is not a remote execution acknowledgement. Sensitive endpoints/exception text/raw responses remain excluded from printed results and tracked records.

## Independent observations

| Time | Attempt | Observed result |
|---|---|---|
| 21:06:16 | Same corrected observer as earlier, 136536-byte ELF | Entire payload queued in 0.017 seconds; protocol reply ERROR errno=3; total sender duration 0.403 seconds |
| 21:07:38 | Observer corrected for missing-PID handling and bounded process-snapshot fallback | Entire 137040-byte payload queued in 0.078 seconds; protocol reply ATHAN_C02_OBSERVER pid=106 state=ABSENT; total 1.487 seconds |

The pinned SDK sys/errno.h defines errno 3 as ESRCH, no such process. [FreeBSD's process-query implementation](https://cgit.freebsd.org/src/tree/sys/kern/kern_proc.c?id=ed062c8d66c2b1c20522ff55798e6a07d95b017e) and [regression tests](https://cgit.freebsd.org/src/tree/tests/sys/kern/sysctl_kern_proc.c) support interpreting ESRCH from KERN_PROC_PID as a missing PID. This upstream behavior informs interpretation; actual console evidence is the returned error and the subsequent successful snapshot query, not an assertion that PS5 runs this exact FreeBSD source.

The observer initially treated every syscall error as generic failure. Corrected it so ESRCH/empty targeted results trigger a separate KERN_PROC_PROC snapshot, capped at 1 MiB, with bounds-checked record iteration. Only PID 106 is reported; other process details are neither logged nor persisted. The snapshot found no PID 106, including no matching visible zombie record. Other errors remain errors rather than false absence.

Confirmed observer SHA-256: c06710a2a6376422351fb15cb8310b4c27c935d6d0744ee7fcdc6ff432ab0f38. Source/tool identity is in [c02-observer-exit-build.json](c02-observer-exit-build.json). Earlier observer manifests are historical snapshots of earlier source versions, not hashes of the current source.

## Conclusion and limits

The heartbeat was observed PRESENT twice after sender disconnect, produced user-observed notifications before/during/after Lies of P, reached COMPLETE, stopped notifications with a responsive console, and was independently found absent later. Mark the short-run C02 survival/termination experiment PASS for this single reported stack/game sequence. C04 English notification delivery during that game is also a limited single-run PASS.

No exit code, exact termination timestamp, process-reaping history, leak measurement, long soak, controlled cancellation, other-game compatibility, rest-mode behavior or audio mixing is established. The original hello-world specimen's exit was not independently observed; do not retroactively assign it the heartbeat's termination evidence.

The original transfer timeout did not recur on these deliberate sends, but its root cause remains unknown. The longer timeout/byte counters improve diagnosis; they are not proof that a loader or network defect was fixed. No loader replacement, restart, global security change or repeated automatic retry was needed.

Some sender wall-clock timestamps were non-monotonic within a call. Operation order and durations above use saved attempt order and monotonic timers; do not infer console clock health from host timestamps. C10 remains open.

## Local verification

Thirteen host regressions pass: eight sender tests (including short writes, partial timeout accounting, duplicate refusal, artifact/source integrity, safe diagnostics and path restrictions) plus five native audio-probe tests under address/undefined-behavior sanitizers. Tests use fake sockets/backends and do not contact a console. The observer compiled with -Wall -Wextra -Werror and returned the recorded result on the console. Raw endpoint data remains only in ignored .local/private/. No commit or push performed.
