# PS5 manual prayer scheduler test

2026-12-05. Local builds for a three-minute trial. Build the standalone ELF with `bash tools/build-toast.sh schedule-preview` or the matching Media package with `bash tools/build-media-launcher.sh scheduler`. Service SHA-256 `3ead4e46d5af97b7a6bfcac73f100bdcbaac5ea2620edff772b0018783696063`. Scheduled launcher SHA-256 `f036b0aa7f51352befc61c93f959596a4861d8286c74203b6f56c472abcdbb92`.

The service uses saved manual times and bundled IANA offsets for 2025 through 2040. It skips nonexistent local times at a clock change and uses the first occurrence of a repeated time. It writes a prayer claim before calling the notification API and allows an unclaimed reminder up to two minutes late. An initial schedule or settings edit starts a new cutoff so earlier times do not immediately fire. The web page displays the next reminder and retains its manual test button.

The cross-build, package size check and 55 host tests passed. Native-source focused checks covered due selection, late delivery, expiry, first setup, backward clock movement and both daylight-saving cases. The console trial will use one near-future time, confirm one automatic popup and blip, then restart inside the late window and check for a repeat. The packaged Media upgrade remains local until authorized.

## Console trial

2026-12-05, Europe/London. The 257872-byte service armed on port 18080 as PID 107 at 19:28:47. The user saved a near-future time and confirmed an automatic popup and audible blip before stopping the service. A fresh run armed as PID 108 at 19:31:15. Read-only checks confirmed a saved reminder claim for the current settings revision. The restart fell outside the two-minute late window, so the hardware duplicate-prevention test is still open. No actual prayer times were recorded. The updated Media package has not been installed.

## Controlled restart check

The first controlled run calculated the test time from the development computer and missed the console's save cutoff because the clocks differed. No send was reported. The original settings were restored and verified, and the test service was stopped. The follow-up uses the console's saved scheduler timestamp to choose the temporary due time.

The calibrated run sent one automatic notification and saved its claim under PID 110. PID 111 started in the same second as the due time at the resolution of the clock estimate, inside the two-minute late window. For 20 seconds the new process reported no delivery, and the saved claim was unchanged. The user confirmed one prayer reminder in total. Restored and verified the original settings, then stopped the test service.

## Media tile update

2026-12-05. The user authorized installing the scheduler in the existing Adhan title. Checked PPSA97943 and confirmed it was installed and unmounted. Backed up the exact prior launcher and service, uploaded only those two replacement files and verified both hashes by readback. The package uses the service SHA-256 listed above. The source icon and settings were not modified by the update.

The user opened Adhan in Media and confirmed the page showed the saved settings and next reminder without a TV code. A read-only check confirmed scheduling enabled, pairing disabled, a saved revision loaded and an upcoming reminder present. The Media-launched service still has the test's three-minute time limit. A long-running service and lifecycle checks remain open.
