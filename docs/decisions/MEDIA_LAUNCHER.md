# PS5 Athan Media tile

2026-12-05. The user wants a Media tile that opens PS5 Athan and gives access to its prayer settings. The older Athan Audio Probe was a standalone sound experiment. Use a new title ID for the launcher.

## Proposed flow

1. Open **PS5 Athan** in Media. The launcher shows whether the reminder service is running and displays the settings address. Verify direct browser launch separately. Showing the address is enough for the first version.
2. Open the settings page from a phone or computer on the same network. Use a short-lived TV code when pairing a new browser. A paired browser can save times and send a test notification without another code until its session expires or is revoked.
3. Leave Media or enter a game. The reminder service owns the schedule and continues independently of the launcher screen. Reopening the tile should find the existing service. Test this before committing to a particular launcher-to-service mechanism.

## First feasibility check

Build a small launcher with a new, collision-checked title ID. Use only a documented, locally owned launch path for a bounded service probe. Establish the service identity, a ready response and an owner-only stop before making it persistent. On the console, launch from Media, leave for active gameplay, verify the service is still reachable and can send one toast, then stop it and verify exit. Test reopening the tile without creating a second service instance. Deployment needs approval for the concrete artifact.

The [native sound experiment](../compatibility/NATIVE_AUDIO_APP_TEST_01.md) proved that a registered Media tile could launch. The [HTTP experiment](../compatibility/HTTP_TOAST_PREVIEW.md) proved that a separate ELF could serve a page and send a browser-triggered notification. Neither establishes the handoff between the tile and the service. Console configuration persistence and reusable browser pairing remain open.

## Local build

`bash tools/build-media-launcher.sh` builds **PS5 Athan Launch Probe**, provisional title ID PPSA97942. It packages exactly one project-owned service ELF at `/app0/athan-service.elf`. The launcher uses the pinned native template's self-update example as the reference for sending the bundled file to the existing ELF Loader on console loopback port 9021. It reads the service's READY reply and displays the PID and browser port. The service binds only port 18080 in this build, so a second instance cannot open a fallback listener. A successful code-protected test consumes the one-shot service. If unused, it expires after three minutes.

The native executable and bundled service passed package and hash checks. The [console trial](../compatibility/MEDIA_LAUNCHER_01.md) confirmed the Media tile could start the service and that a browser-triggered notification could appear with sound after switching to Demon's Souls. The revised launcher found the same service PID through its loopback endpoint after a full tile close and reopen. The original TV code still worked. The probe does not save prayer settings.

## ELF-first setup

The user clarified the setup order on 2026-12-05. Run one `Adhan.elf` to set up the Media tile. Use the tile for later launches. The [local installer build](../compatibility/ADHAN_INSTALLER_01.md) bundles the validated launcher and service with metadata for a new **Adhan** tile. It relies on the existing scanner to register the folder. This setup path remains to be tested on the console.
