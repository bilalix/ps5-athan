# Open Adhan in the PS5 browser

2026-12-05. The browser launcher uses the pinned SDK's [browser sample API](https://github.com/ps5-payload-dev/sdk/blob/6dfb63e80473652badecb1bbe56897a884fd0733/samples/browser/main.c). After it starts or discovers Adhan, it requests the PS5 system browser at `http://127.0.0.1:18080/`. The launcher shows an error and keeps the settings address visible if the handoff reports a failure. The browser request runs once per launcher process.

Build with `bash tools/build-media-launcher.sh browser`. Launcher SHA-256 `6cca4795e5891ac7194a72451f38dc9ed3c19a8add325698da9630b993f4399c`. The packaged scheduler, runtime, icon and metadata match the previous installed build byte for byte. All 55 host tests passed. Console browser launch and controller input are pending.

The authorized launcher upload returned HTTP 409 while Prospero Manager had one running and four queued file jobs. A hash readback confirmed the original launcher was still installed. Its backup is stored locally. The user asked to pause until their transfers finish. No file jobs were interrupted. Retry the launcher-only update once the user returns, then test on-console opening, editing and saving.

After the user reported the manager was ready, verified the transfer queue and replaced only the launcher file. Its readback hash matched. The title remained installed and the existing scheduler served its settings page. The user confirmed the PS5 browser opened and that they could edit the inputs with the controller. They also observed the native Adhan screen appear before the browser and clarified that they want the Media tile to open only the browser window, like their other managers. A browser-only shortcut and its cold-start service handoff remain unverified.

## Quiet launcher

2026-12-06. Built a launcher that hides its splash screen, starts or finds the existing service and requests the browser without rendering an Adhan screen on success. It retains the error screen if the handoff fails. The long-running scheduler package is identical to the installed version. Build with `bash tools/build-media-launcher.sh quiet-browser`. Launcher SHA-256 `1224c9d0cf86ad42026cd05cdf09e3e687fb28f61ad8459e20a8d87917fab119`. The build and all 55 host tests passed. The PS5 shell transition remains to be observed.

After the user closed Adhan, backed up and replaced only the launcher and verified its hash by readback. The other installed package files matched the previous build. The user opened Adhan from Media and confirmed that the prayer settings page appeared directly. This verifies the visible handoff for one launch. The test did not establish whether the scheduler was already running before the tap.

## Menu overlay test

2026-12-06. The user confirmed the quiet launcher displayed the browser over black and requested the dimmed PS5 menu behind it. Built an optional `menu-overlay` variant using the pinned template's native exit call only after a successful browser request. The scheduler and other package files matched the installed hashes. All 55 host tests passed. The launcher SHA-256 is `0faa61061f00fde404738caaa8fef54fe957b2aaba54b674b6a8b08c0e1d0450`. The user approved the update. Backed up the quiet launcher and read back the verified overlay build. The user opened the tile and confirmed the prayer settings page appeared over the faded PS5 menu. This verifies one observed handoff. A launch with the service deliberately stopped remains untested.
