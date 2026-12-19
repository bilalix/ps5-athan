# Long-running Adhan service

2026-12-05. Build with `bash tools/build-media-launcher.sh service`. Scheduler ELF SHA-256 `7030dcfa836429ca42895560e51a04780375789ade07651c5dbaf7fcb5fe61b2`. Launcher SHA-256 `bcd7e9dd1c81baf8739fd9c80b7a5538e2cf71ef23e23972c319c4c4944c800c`.

The launcher uses a separate service identity for this build. The native service reports no preset time limit and uses the existing fixed port, saved settings and durable reminder claims. The browser page has a **Stop Adhan** button. An explicit same-origin stop closes the listener and settings directory.

All 55 host tests passed. A focused host test checked the long-running handshake, repeated discovery of the same PID, second bind refusal and same-origin stop. With user authorization, replaced only the two executable files in the closed, unmounted Adhan title and verified both hashes.

The user launched Adhan from Media and switched into active Demon's Souls gameplay. The service stayed reachable for at least 251 seconds after the first page check and recorded one scheduled notification accepted with a durable claim. The user confirmed the popup and audible blip during gameplay. Restored the original prayer settings and verified them through the API. The service acknowledged Stop Adhan, and a follow-up connection was refused on its port. Exact process exit status, extended runtime and rest-mode recovery were outside this check.
