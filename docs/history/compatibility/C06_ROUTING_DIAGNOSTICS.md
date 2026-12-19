# C06 — Owned-stream gain/routing investigation

Date: 2026-12-04 (Europe/London). Outcome: audible playback NOT FIXED. System-user MAIN/BGM ports still report output=0 after explicit per-handle gain; active-user open and focus association fail. No samples were submitted by these diagnostics. Both diagnostic PIDs were later independently ABSENT.

## Scope and authorization

The user requested fixing the silent audio after the first inaudible TV tone. This authorized source inspection, a controlled owned-stream gain/routing comparison and read-only termination checks. Existing home-menu/HDMI-TV and normal-audio reports were retained; the sample level stayed at peak 512/32767. No global-volume/route-control call, game memory modification, credential borrowing, shell injection, loader replacement, reboot or GitHub push occurred.

## Sources inspected and limits

- [OpenOrbis AudioOut.h](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/0a1aaf9dd4a92695538bdeb09fb056d06dd11725/include/orbis/AudioOut.h), [_types/audio_out.h](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/0a1aaf9dd4a92695538bdeb09fb056d06dd11725/include/orbis/_types/audio_out.h), UserService.h and errors.h: typed gain/state/user APIs, 32-byte state layout, and 0x80260011 named SYSTEM_RESOURCE in this PS4 SDK. That name is reference context, not proof of identical PS5 error semantics.
- [PS5_DevTools audio2.c](https://github.com/griches/PS5_DevTools/blob/e225e022565ae43afacfecdd272037f1752d2803/probes/audio2.c): same state layout and owned-port gain/focus association signatures. Its probes/README.md separately reports unrouted system-user ports and user-open failure on 13.60. That is another project's report, not a test of this console.
- [prospero-win native audio backend](https://github.com/mpereiraesaa/prospero-win/blob/18115ce13e07cc3d70ca1a8a5a10ea6c8ef63dbe/native/pw_audio_ps5.c): explicit stereo per-handle unity gain after open. This informed the controlled setup; it is not independent proof of hardware audibility.
- [BrowserPS5 tone helper](https://github.com/ramalhoboss/BrowserPS5/blob/67e3ff598b33f209710d6d673d30cef806a9d39e/poc/common/tone.h): source-level MAIN/BGM/system-user comparison and gain mask/value usage.
- [GTA6-FM radio service](https://github.com/mastersword64/GTA6-FM/blob/8b7358166f7903ea065cbb50835f404aa495ebd6/src/svc/radio_svc.c): inspected source uses shell-process injection for a routed audio context and describes local fallback as potentially unrouted. Its invasive path was not adopted or executed.

Pins are recorded in tools/audio-diagnostic-reference.lock. Types/symbol presence were cross-checked before compiling. State layout has compile-time size/alignment assertions. Interpretation of output=0 as an unusable route follows these sources and the observed symptom; this does not prove every audio API or launch context on firmware 13.60 is unsupported.

## 1. Explicit gain and ownership/category comparison

At 21:26:01, one diagnostic ELF was sent: 117288 bytes, SHA-256 d08ec22b1ee309affb5d8156e989a9bcbd6092977d16b5a4e667015071c21192, PID 148. Source/tool identity: [routing manifest](c06-routing-build.json). It tested three independently opened ports, closed each before the next, and only plays a quiet one-second tone if a successful state query reports a nonzero output after successful gain setup.

| Case | Open | State before/after gain | Gain result | Output/closure |
|---|---|---|---|---|
| System-user MAIN | handle 536870912 | state rc=0 both; output 0 -> 0; raw volume -1 -> -1; 2 channels | 0 | Playback skipped, zero frames; close=0 |
| System-user BGM | handle 536936456 | state rc=0 both; output 0 -> 0; raw volume -1 -> -1; 2 channels | 0 | Playback skipped, zero frames; close=0 |
| Foreground-user MAIN | error -2144993263 / 0x80260011 | Not queried; no valid handle | Not called | No output and no close on invalid handle |

Audio init, user-service init and foreground-user lookup all returned 0. Actual foreground user ID is not printed or stored in tracked records. Gain is 32768 (unity) for the probe-owned handle with stereo mask 3; it is not TV/system volume. Raw state.volume=-1 is retained as data, not assumed to mean a particular gain/mute mode.

Transfer completed in 0.342 seconds, all bytes queued, final protocol received. No tones were attempted because neither successfully opened stream acquired an output route. Raising sample amplitude was not tested or used as a workaround.

## 2. Owned-handle association with current audio-focus application

At 21:29:25, one routing-only ELF was sent: 115336 bytes, SHA-256 0cb0057dd094547f634b49d55c107e7a7217569facff1dd7e1a3368f4055dc2e, PID 149. Manifest: [focus diagnostic](c06-focus-build.json).

This probe never calls sceAudioOutOutput. It queries the current audio-focus PID, opens its own MAIN port, sets own-handle gain, reads state, attempts association of that handle with the focus application and reads state again before closing.

```text
ATHAN_AUDIO_FOCUS pid=149 init=0 focusrc=0 available=1 handle=536870912 gain=0 s0=0 r0=0 attach=-2137325313 s1=0 r1=0 close=0
```

Focus lookup succeeded, but association returned 0x809b00ff and output remained 0. The error meaning is not established; do not invent an explanation. Handle closure succeeded. No focus PID, account ID, process name or private endpoint is exposed. No target-process memory, identity or credentials were changed.

## 3. Termination and user observation

At 21:29:49, separate read-only observers reported PID 148 ABSENT and PID 149 ABSENT. Artifacts: [routing exit observer](c06-routing-exit-build.json), [focus exit observer](c06-focus-exit-build.json). All sends completed; no auto retries. The user has been asked whether COMPLETE appeared, the console remained responsive and normal TV audio remained unchanged; response is pending when this record was written.

## Local code and tests

Added probes/audio-diagnostic/ and probes/audio-focus/, their build scripts and reference lock, diagnostic allowlists and fake-backend tests. The original tone source/artifact remains unchanged as the baseline. Updated Makefile with make audio-diagnostic; focus builds through bash tools/build-audio-focus.sh. Build targets do not deploy.

All 34 host tests pass: 10 sender tests, 5 baseline tone tests, 11 gain/routing tests and 8 focus-only tests. C harnesses run with address/undefined-behavior sanitizers. Tests verify bounded sample levels, gating on gain/state/route, closing handles after failures, no next port after close failure, no playback from the routing-only probe, and not exposing account/focus identifiers. These tests do not prove audio audibility. The routing ELF has two matching clean builds; all probes cross-compile with -Wall -Wextra -Werror.

## Conclusion and next decision

The first probe's successful output calls did not establish a usable audible path. Explicit gain, MAIN/BGM category and normal active-user open did not produce a route on this console; owned-port focus association was rejected. There is no validated small gain/routing fix for the current plain-ELF process model yet. This is narrower than proving background audio impossible.

The full Athan audio objective remains open. The next investigation should evaluate an app-owned/registered homebrew audio context or other documented helper model, with its own gameplay lifetime tests, instead of pretending notifications alone complete the product. See [launch-model proposal](../decisions/AUDIO_LAUNCH_MODEL.md). No application redesign, foreground helper deployment or shell injection is approved merely by this diagnosis.

Later user follow-up: after two specifically requested unchanged tone repeats, the user confirmed neither tone was heard and PS5 remained responsive. This resolves current responsiveness, but does not independently re-check each earlier diagnostic toast or normal-audio state. See [listening repeats](C06_LISTEN_REPEATS.md). No new routing value was measured by those baseline repeats.
