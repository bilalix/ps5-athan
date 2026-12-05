# Adhan one-ELF installer

2026-12-05. Local build and host verification only. The user requested the ELF-first setup flow and explicitly deferred all console activity.

- Build with `bash tools/build-adhan-installer.sh`.
- Sendable artifact after approval is `build/adhan-installer/Adhan.elf`. SHA-256 `dbb9aee2e0c1f18145d723e65ab36c83f324029acbbb03669017b944ae718827`. The build manifest and checksum are in the same directory.
- The ELF contains all five files for a new Media title named **Adhan** with provisional ID PPSA97943. The unpacked files and their hashes are in `build/adhan-title/`. The launcher and service executables match the earlier tested [Media launcher revision](MEDIA_LAUNCHER_01.md#existing-service-discovery).
- The installer writes only the new title folder under the previously observed `/data/homebrew` scan root. It checks written bytes and publishes the title metadata last. A matching existing package is left in place. An occupied folder with a different or partial package is left alone. No title database is edited.

The host simulation verified all five files, installation into a fresh directory, a repeat run with matching files, refusal to replace foreign contents, and cleanup after a forced failure publishing metadata. All 53 existing host tests passed. The ELF contains no private console address. No console requests were made.

With the user back and authorizing a console test, first check that PPSA97943 does not collide with an installed title or source. Send the ELF once and observe the result. Then verify the five files and whether the scanner registers **Adhan** in Media. Finally, open the icon and confirm the bounded browser-notification service starts. The installed loader's transfer behavior for this larger ELF, direct filesystem writes and automatic registration remain hardware checks. The bundled service is the one-shot notification preview. Persistent prayer settings are future work.

## Console test

On 2026-12-05 at 18:38:26 Europe/London, sent the 1,562,048-byte installer once after the title and source collision checks passed. The ELF reported `ADHAN_INSTALL result=0`. Read back all five files and verified each SHA-256. ShadowMount reported **Adhan** (PPSA97943) installed and managed without a separate title upload or registration step. The user opened the Media icon and confirmed the service was ready.

After leaving and reentering, the user saw NO READY REPLY and the port refused a read-only connection. The exact cause is unknown. After fully closing and reopening, the user reported SERVICE READY and the browser displayed Sent. That message corresponds to notification API return code 0. The user saw no popup and heard no blip. The port refused connections after the one-shot attempt.

In a fresh trial, the user opened Adhan, returned to the home screen without closing the app, then used the browser test. They confirmed Sent, a popup and an audible blip. This verifies the one-ELF setup through audible home-screen delivery. The earlier silent attempt and startup error remain unexplained.

## Revised icon

2026-12-05. The local rebuild uses an original 512 × 512 mosque and minaret at dawn. Icon SHA-256 `eb786c9574e4a98fec8297d386bf05bb187d104199c1dc8c6d4ab4339fb37589`. Revised installer SHA-256 `f53822a090560eb26bf47877b592c7113087f00f1dc12ee53f459e65b65de113`. The four other title file hashes match the tested build. The revision has not been sent to the console. The installer leaves existing titles alone, so updating the installed icon requires a separate, authorized icon refresh.

Updated only the existing title's icon file and verified its SHA-256 by reading it back. The user still saw the waveform, and ShadowMount's icon endpoint returned the original image. With the user's approval, attempted a title-only registration refresh. ShadowMount returned HTTP 409 with `runtime_prepared` and deferred a normal scan for the same reason. The title remains installed and the new source icon is present. Next recheck after the runtime releases or after the next normal restart.

After the user restarted the PS5, ShadowMount accepted the title-only registration removal and a normal scan without resetting retry counters. The retained source re-registered as Adhan (PPSA97943). The icon endpoint returned the new file's hash, and the user confirmed the mosque and minaret appeared in Media.
