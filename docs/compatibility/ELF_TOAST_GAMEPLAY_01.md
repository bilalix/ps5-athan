# ELF toast gameplay attempt 01

2026-12-05, 12:12:31 Europe/London. User reported Lies of P on screen. Console baseline is documented in [Console setup](CONSOLE_SETUP.md). Sent one toast probe (SHA-256 201f0eb6ad3aaebe0f53d959d210fc6392f963331372ad07164829f0cf53873d). The response was ATHAN_TOAST rc=0. The user answered negatively when asked whether the right-side popup appeared and the blip was audible. The expected combined result was not observed. The API return alone does not verify presentation or sound. Next compare the same toast on the home screen before changing the payload.

Home-screen control at 12:13:51 Europe/London. The user confirmed the home screen. Sent the same ELF once. It returned ATHAN_TOAST rc=0. The user later confirmed a right-side popup and audible blip.

2026-12-05: User confirmed the home-screen toast appeared on the right and played a blip. The same probe did not produce the expected result during Lies of P. The cause remains unverified. No further console actions were taken.

2026-12-05, 12:17:13 London time. User checked notification settings and confirmed active gameplay. No specific settings change was reported. Sent the same one-shot ELF once (attempt toast-gameplay-02). API returned ATHAN_TOAST rc=0. The user reported no popup or blip. No code changes or push.

2026-12-05 notification history check. User saw one matching entry marked four minutes old and believed it was the home-screen test. The shared toast text and relative timestamp do not establish which send was retained. No separate gameplay entry was identified. The in-game blip remains unverified. If history attribution is needed, label each future probe distinctly. No code change, console send, or push.

## Labeled A/B batch

2026-12-05. One ELF sends Athan test A and Athan test B four seconds apart. Both use the same Downloads toast settings. B adds the pinned SDK sample’s preview-disabled fallback with a distinct body. SHA-256 5c862b6a3dca7e125a9b45b918b67f8adf161e00811c5562419e0e41af6fdc92.

Sent once at 12:21:52 Europe/London during user-confirmed active Lies of P gameplay. All 114448 bytes were sent and both API calls returned 0. The combined result arrived in 4.284 seconds. The user confirmed both toasts popped up and played a blip during gameplay. A used the baseline view. Any benefit from the extra fallback in B remains unverified. No commit or push.

## Single-toast repeatability

2026-12-05. Two separate builds use the baseline Downloads view and emit one toast each. Athan single 1 SHA-256 is 0d982019a8b9cf7b4de08aca1dc5fa10bd42a81ea6ea678dfa44678f1fdb7099. Athan single 2 SHA-256 is 2189141625cf7e3c52e15da367653c494d70c97379354f2f9bbf5e3881e8f618. Pending live tests in separate game sessions.

Trial 1 at 12:26:25 Europe/London. Sent Athan single 1 once during active Lies of P gameplay after relaunch. The 114080-byte ELF returned ATHAN_TOAST rc=0. The user confirmed a popup and audible blip. Trial 2 awaits another relaunch.

Loading-screen send at 12:27:09 Europe/London. Athan single 2 returned ATHAN_TOAST rc=0. The user clarified the game was still loading, so this send is excluded from the active gameplay comparison. No popup or sound observation was reported. Built Athan single 3 with SHA-256 d96f5b7d950d0f4ce0520c955058d1944a170e1ea8435b4693e116d6b2b71c3a for the second active trial.

Trial 2 at 12:28:45 Europe/London. Sent Athan single 3 once after the user confirmed character movement in the second Lies of P session. The 114080-byte ELF returned ATHAN_TOAST rc=0. The user confirmed a popup and audible blip. Two separate active gameplay trials passed on this setup. The earlier silent runs remain unexplained. Next prepare a scheduled-reminder design using the baseline toast for review. No commit or push.
