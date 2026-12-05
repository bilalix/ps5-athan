# C06 — First TV/HDMI audio test: no audible tone

Date: 2026-12-04 (Europe/London). Result: audibility FAIL on this single test; native API/control-flow and owned-handle closure PASS; process later independently ABSENT. Do not claim background audio feasibility or successful playback merely from nonnegative API results.

## Authorization and environment

The user explicitly confirmed elfldr enabled, home-menu context, TV volume on and readiness for the prepared one-second tone. After the test, the user confirmed normal PS5 audio is audible at the same TV volume and HDMI/TV is selected. These are user observations, not device-setting queries.

Stack: reported firmware 13.60, kstuff-ng 1.03, WebKit autoloader 0.8.4 and Shadow Mount Plus 1.7 beta 12. elfldr v0.28 remains assumed. Model, connected TV details and exact component hashes are unknown. Console address remains omitted from tracked records.

## Artifact and observed results

Audio ELF: 115024 bytes, SHA-256 dd9c36be69172a1f63a21e0268abe9788e5918bf25fbecb7234c70fe182bb658, verified immediately before one deliberate send. SDK 6dfb63e80473652badecb1bbe56897a884fd0733; Clang/LLD 18.1.3. See [build manifest](c06-audio-build.json) and [probe design](C06_AUDIO_PLAN.md).

| Time | Evidence | Result |
|---|---|---|
| 21:16:42 | One audio transfer | All 115024 bytes queued; allowlisted final report received in 1.366 seconds total |
| After transfer | User observation | No tone; COMPLETE appeared; PS5 responsive |
| Follow-up | User observation | Normal audio audible at same TV volume; HDMI/TV selected |
| 21:17:18 | Read-only observer of PID 146 | ABSENT, including successful bounded process-snapshot fallback |

Actual audio diagnostics:

```text
ATHAN_AUDIO pid=146 init=0 handle=536870912 output=256 close=0 frames=48128
```

Init and close returned zero; open returned a positive handle; last output returned 256 (nonnegative). The source reached the successful-completion branch and reported 48128 tone/padded frames, plus its extra 256-frame silent drain block. These values describe API acceptance/control flow, not the physical route or audible sample level. No audio recording was captured.

Observer ELF: 137040 bytes, SHA-256 afde85cc8f0a3b1afd28e59739ff6b82318f44610b4bb607234766064ae74062. It returned:

```text
ATHAN_C02_OBSERVER pid=146 state=ABSENT
```

See [observer build identity](c06-audio-exit-build.json). This supports process termination, not an exit code or full leak measurement.

## Interpretation and next investigation

This is not a successful audible-tone test. The user-reported normal TV audio makes global mute/wrong selected device an unsupported explanation for this observation, but does not establish where this particular process's MAIN stream was routed or mixed. The low sample amplitude (512/32767, about -36 dBFS), port-level state/gain, process/context eligibility and API/sample assumptions remain possible factors. No one of these is proven responsible. Do not mark the full Athan audio objective infeasible from one quiet-tone attempt.

Next inspect source-backed audio port/state/gain and process-context behavior, and prepare a diagnostic comparison that distinguishes sample-level inaudibility from routing/arbitration. Only use verified ABI declarations. Retain the already host-checked sample generation and API results as evidence. Any louder/repeated console playback requires applicable user authorization; do not silently raise amplitude or global volume. No further audio playback was attempted.

During-game mixing, headset/mute routes, long licensed PCM, stop control and reliability remain untested. C06 tone audibility remains open after this failed attempt; C07 is limited to the user's HDMI selection report; C12 explicit cancellation is not tested by naturally ending the stream.

## Privacy and documentation

Connection settings, attempt records and raw response remain only in ignored .local/private/. Printed/candidate documentation contains no console address. Working tree was inspected and existing work preserved. No commit, GitHub push, system-volume change, route-control call or automatic resend occurred. Documentation/privacy/whitespace checks complete before handoff.

Follow-up: [gain/routing diagnostics](C06_ROUTING_DIAGNOSTICS.md) found no usable MAIN/BGM route after explicit gain, rejected active-user open and rejected focus association. These tests did not play samples; the original inaudible-tone observation remains unchanged.

Two later user-requested repeats of this same artifact were also inaudible, with responsive PS5 and successful output/close diagnostics; see [repeat record](C06_LISTEN_REPEATS.md). No amplitude change or additional playback followed.
