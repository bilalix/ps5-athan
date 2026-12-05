# One-shot scheduled toast probe

Proposed on 2026-12-05 for review. The baseline ELF toast produced a popup and audible blip in two separate Lies of P sessions. The heartbeat probe showed that one ELF could survive game transitions after sender disconnect. This experiment combines those capabilities and measures whether a toast still works after a timed background wait. [Toast evidence](../compatibility/ELF_TOAST_GAMEPLAY_01.md#single-toast-repeatability) · [Heartbeat evidence](../compatibility/C02_HEARTBEAT_01.md)

## Probe behavior

- Build a separate ELF with a 60-second delay and a distinct test label. Reuse the baseline Downloads notification request. Start the countdown when the ELF arms, immediately before reporting its PID and delay. The transfer connection can close after that report.
- Use an absolute deadline calculated from the console's monotonic clock and recheck the clock after waking. Use wall time only for the toast metadata. Allow one send from the deadline through five seconds afterward. A wake beyond that window records a missed reminder and exits without sending. A clock or wait failure exits with an error.
- Cancel through a marker file named from the PID and run identifier in the ARMED reply. The probe checks for its own marker at each wake, at most one second apart while waiting. A regular marker visible before the probe claims delivery cancels the reminder. Once delivery is claimed, the notification call finishes. This supersedes the proposed signal mechanism and avoids the risk of signaling a reused PID.
- Make at most one notification API call per run. Record the wake offset, outcome and API return code when available. The startup line arrives over the loader connection. Terminal diagnostics need a bounded, probe-owned sink that can be read after disconnect. Verify the writable location and readback on this stack before depending on them. Use the existing read-only observer separately to check that the probe process exited.

The controlled test runs one instance at a time. Duplicate launches, persistent scheduling, rest-mode behavior, prayer-time calculation and web configuration belong to later work. The 60-second delay and five-second window are test parameters.

## Verification

| Check | Pass condition |
|---|---|
| Host timing | Fake-clock tests cover early wake, delivery at the deadline and grace boundary, expiry just beyond the boundary, cancellation before the claim, and clock or notification failure. No retry or second send follows a terminal outcome. |
| Home control | Arm once at the home screen, disconnect the sender and wait. The user sees the labeled toast and hears the blip. The recorded call falls inside the window and the process exits. |
| Gameplay | Arm once at home and enter active gameplay before the deadline. The user sees the same kind of popup and hears the blip during play. If either is missing, check the unique label in notification history and record the evidence separately from the API result. |
| Cancellation | In a separate run, cancel the identified probe before the deadline. Confirm the process exits, no notification call was made and the labeled toast does not appear during the test window. |

The local ELF builds with `bash tools/build-toast.sh scheduled`. The probe creates `/data/athan-scheduled-<pid>-<run>.txt` exclusively with owner-only permissions. The operator can use the existing manager to submit `/data/athan-scheduled-<pid>-<run>.cancel` for the active run. The ARMED report gives the two numbers used in both filenames and the toast label. The tested cancellation marker and diagnostic log remain as evidence. See the [console results](../compatibility/SCHEDULED_TOAST_HOME_01.md).
