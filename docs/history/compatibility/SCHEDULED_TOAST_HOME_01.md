# Scheduled toast home-screen control

2026-12-05, Europe/London. See [console setup](CONSOLE_SETUP.md) for the reported stack and version limits.

- At 12:40:08, sent the 119080-byte scheduled ELF once with SHA-256 `25c2e234d320f6c51e5dc80b07cb844fd5848d381784d155005f3612a3b4a583`. It reported PID 286 and a 60-second delay. The sender disconnected at 12:40:09.
- The user stayed on the home screen and confirmed one popup and one audible blip.
- Read the exact probe-owned file through Prospero Manager. It reported one attempted send at 60.000112099 seconds after arming and notification API return code 0.
- At 12:41:29, the existing read-only observer returned PID 286 ABSENT. This confirms process absence by that snapshot. Exact exit time and exit status remain unknown.

Home-screen control passed.

## Active gameplay

2026-12-05, Europe/London. At 12:43:13, sent the same ELF once after the user confirmed they could move their character in Lies of P. The probe armed as PID 312 and the sender disconnected. The user confirmed one popup and one audible blip during play. The probe-owned log reported an attempted send at 60.000077379 seconds with API return code 0. At 12:44:41, the observer reported PID 312 ABSENT.

This run validates arming and delivery during active gameplay. The separate home-to-game trial below covers entering gameplay during the countdown.

## Cancellation

2026-12-05, Europe/London. Sent the cancellation build once at 12:47:07 on the home screen. ELF SHA-256 `58a8a004bf8d2196b93503dbc39a651e6d2c8e0848fda3f72414d9aafba9124f`. It armed as PID 314 with a 60-second delay. Prospero Manager accepted the run-specific marker approximately five seconds after arming. Readback reported `outcome=cancelled elapsed_ns=6000683260`. The observer found PID 314 absent at 12:47:26. The user confirmed no popup or blip through the deadline and grace window. Cancellation passed for this run.

## Home-to-game transition

2026-12-05, Europe/London. Sent the same cancellation-capable ELF once from the home screen at 12:49:35. It armed as PID 316, and the sender disconnected at 12:49:36. The user launched Lies of P and confirmed they could move their character when one popup and blip arrived. The diagnostic log reported `outcome=attempted elapsed_ns=60000154678 rc=0`. At 12:50:55, the observer found PID 316 absent. This confirms normal delivery with the revised build after the transition.
