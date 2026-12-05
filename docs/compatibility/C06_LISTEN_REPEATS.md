# C06 — Two user-requested listening repeats

Date: 2026-12-04 (Europe/London). Result: neither tone audible; user confirmed PS5 responsive. Audible playback remains NOT FIXED.

## Authorization and artifact

The user explicitly requested sending the payload twice to listen again. Sent the original one-second tone ELF, not the later route-gated diagnostic, because the latter had skipped all samples. The assistant stated this distinction before sending. These were two deliberate authorized sends with separate exclusive attempt records, not automatic retries.

Original artifact: 115024 bytes, SHA-256 dd9c36be69172a1f63a21e0268abe9788e5918bf25fbecb7234c70fe182bb658, checked before sending. No source, waveform, amplitude, per-handle gain policy or system-volume change. Sample peak stays 512/32767 (about -36 dBFS); 48000 tone frames plus padding/silent drain as in the [original plan](C06_AUDIO_PLAN.md). This baseline does not add the later gain/state diagnostics.

## Actual observations

| Attempt | Send start | Duration | Final diagnostics |
|---|---|---|---|
| First repeat | 21:36:57 | 1.365 s | PID 152, init=0, handle=536870912, output=256, close=0, tone/padded frames=48128 |
| Second repeat | 21:37:17 | 1.482 s | PID 153, init=0, handle=536870912, output=256, close=0, tone/padded frames=48128 |

Both transfers queued all 115024 bytes and received the final allowlisted report. The second began after the first completed, with a listening gap. No overlap was deliberately introduced. These API reports do not prove sound reached the speakers or independently establish either process's exit. No additional observer payloads were sent during this two-send request.

When asked whether first/second/both/neither was heard and whether the console remained responsive, the user selected: Neither heard; PS5 responsive. No new audio setting change was reported. This repeats the original inaudibility result; it does not measure a new port-state value or prove every launch context is incapable of sound. See the separate [routing evidence](C06_ROUTING_DIAGNOSTICS.md).

## Next action and privacy

Stop unchanged audio replays. Continue the requested audio-fix investigation with a source-backed launch/context hypothesis and the [helper proposal](../decisions/AUDIO_LAUNCH_MODEL.md), retaining the full audio objective. No additional playback, amplitude escalation or scope reduction follows automatically from these listening checks.

Console address, connection settings, sender records and raw response stay ignored and local. No actual account ID or focus PID is exposed. No commit or GitHub push occurred. Current scope remains feasibility, not full application implementation.
