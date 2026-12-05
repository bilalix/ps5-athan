# Media launcher handoff test

2026-12-05, Europe/London. See [console setup](CONSOLE_SETUP.md) for stack and version limits. The user authorized installation and testing of PS5 Athan Launch Probe, PPSA97942. Collision checks passed. Staged five files through Prospero Manager, publishing metadata last and verifying each file by hash after upload. No other title was changed.

- Native launcher SHA-256 `8204ede19a9d4f60db4f07c33bc048fea32c72d7f90afece47b642fab070a4c7`.
- Bundled service SHA-256 `a909b9ad2ef0553d4121991dec15e62d062c51dac5ab1eca466e0b1c39a4eb30`.
- The first registration query returned 404 during discovery. The user then launched the Media tile and confirmed SERVICE READY and a TV code. A subsequent query confirmed PPSA97942 installed, managed and mounted. A separate read-only GET returned HTTP 200 with the expected test page on port 18080.

The user switched from the Media tile into active **Demon's Souls** gameplay and confirmed the notification popped up with sound. A follow-up GET received connection refused on port 18080, confirming the test listener was no longer accepting connections. Exact service PID, exit status and whether reopening the tile finds an existing service remain unverified. No TV code or console address was recorded.

## Existing service discovery

2026-12-05. Built a revised launcher that queries the service over loopback before contacting the loader. The local check verified the same PID across repeated status requests and confirmed that a second process could not bind the fixed port. All 53 host tests passed.

After the user authorized updating the closed test tile, confirmed the installed files matched the previous build and kept local backups. Replaced and read back only the two executable files. New launcher SHA-256 `555f423642d7ed1d92f38da1fac4d44ecddb7871db4fa6e61460c0742be11b20`. New service SHA-256 `a463dcde1d7a03ccdb41abbb3e64422c008ccd5d0e1d10d9752e69a4541758de`.

The user fully closed and reopened the tile within the test window and confirmed SERVICE ALREADY RUNNING with the same PID. The original TV code still worked and the browser-triggered test produced a popup and blip. A follow-up GET received connection refused, confirming the one-shot listener was no longer accepting connections. The title remains installed. Exact process exit status was not observed.

## Removal

2026-12-05. The user requested removal before leaving. Matched the exact PPSA97942 Media title and its five-file source. The first unmount returned HTTP 409. After the user closed the app, its uninstall was accepted but the retained source was rediscovered. A source-path delete returned HTTP 403. Prospero Manager queued a deletion while large file transfers were underway. Cancelled only that queued probe deletion, then used ShadowMount's title-specific delete after verifying the title was unmounted. Job 2 completed with five of five files processed. Uninstalled the remaining registration and verified both the source folder and installed title were absent. The new Adhan ELF was not sent.
