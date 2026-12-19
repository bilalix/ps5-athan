# PS5 settings page test

2026-12-05. Build with `bash tools/build-toast.sh settings-preview`. ELF SHA-256 `682705d1972d191f6258ce97adc371eca413bbc769fc1abadd798b8a13e37194`.

The bounded ELF serves the five-prayer page on port 18080 for three minutes or until the operator stops it. It stores manual times, enable flags and a timezone under `/data/adhan-settings`. It accepts one complete settings revision per save, writes a temporary file, flushes and replaces the previous settings, and rejects stale edits. Same-origin checks and the toast rate limit apply. There is no browser pairing in this trusted-LAN test. This build does not replace the Media tile or run scheduled reminders.

The cross-build and 55 host tests passed. A separate host run with the native C source and simulated notification backend verified the page, settings save and reload after a fresh process, validation, stale edits, origin checks, notification rate limit and service stop. Hardware test pending.

## Console result

2026-12-05, Europe/London. The first four attempts stopped at storage startup. The first created the owner-only settings directory but did not create a file. Diagnostic revisions reported `storage_load errno=1` while the directory was empty. Opening the fixed settings file by its absolute path worked. The settings save still uses a directory-relative temporary file and rename.

The working ELF SHA-256 was `4937fe69ce68f2540635ccf543b12ffba27169b6fbfff4c4f55f77d5e3e6d953`. At 19:18:21 it armed on port 18080 as PID 105. The user confirmed Save, a real PS5 popup and blip, and stopping the test. At 19:20:06, the same ELF started as PID 106. The read-only API confirmed a saved revision and one configured row without collecting its values. The user confirmed their settings were still there and stopped the second run.

The console-hosted page, scoped storage and manual notification passed. Daily reminders, Media tile integration and reboot recovery remain untested for this build.
