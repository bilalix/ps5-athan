# 2026-12-19 — Adhan 0.1.0-alpha upgrade

Used the existing PPSA97943 installation on the [previously documented console](../history/compatibility/CONSOLE_SETUP.md). Stack versions were not rechecked. Verified the local installer checksum, then backed up the two executables, catalog and saved records privately. Stopped the service and replaced only the service and launcher through Prospero Manager. Both passed readback. The other four files already matched the package. Settings and reminder history were byte-identical before and after the update.

| Artifact | SHA-256 |
| --- | --- |
| Local Adhan.elf, not executed on PS5 | 6731c5e6bfbee209ff71501b43d8b1850907a1fb0ff19ce31ed5f1e13658a8d0 |
| Installed eboot.bin | b522d6902e0b87c2941c120df04dcfe5a6cad330d452a335d4a5ff131d503d9d |
| Installed athan-service.elf | 6d3347066246fc350dbcec0f20e6552494976da4038f7bd4d38c0c942e833614 |

Opened Adhan from Media. The user confirmed saved settings, next reminder and a popup with sound from Test notification. The running service returned the exact packaged page, configuration and valid status JSON. A raw mixed-case Cambridge query returned zero results. Repeating with lowercase as sent by the dashboard returned nine rows. Fresh installation remains untested on this build.

During active gameplay, the console clock measured 163 seconds ahead of the host. A synthetic location produced one automatic Dhuhr reminder due 70 seconds after saving. The service reported delivery and recorded the claim. The player confirmed one popup and one blip. Stopped Adhan and verified both restored records against the private snapshot. Reopen from Media to resume reminders.

## 2026-12-19 — Theme button update

On the same installation, verified the previous six files and backed up the service and records privately. Stopped the running service and replaced only athan-service.elf. Readback matched SHA-256 5e0b5547f127140e227ce213c45b5ca2ccc83cf99f6c93c4b26334f61e46747d. Settings and reminder history were unchanged. The icon checks ran in host Chrome. Reopen the tile to resume reminders and verify both themes on the TV.

## 2026-12-22 — Before manual Autoload testing

On the [reported setup](../compatibility.md), Prospero Manager and ShadowMount Plus identified unmounted Adhan PPSA97943. All six files matched the v0.9.0-beta release rebuild. Backed up the app and both data files privately, stopped the service and removed only that title and registration. One title and six files were removed. A second check confirmed no source folder, registration or running service. Settings and reminder history matched the backup byte for byte. No reboot or v0.9.1 startup was tested.
