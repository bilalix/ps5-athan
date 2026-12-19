# PS5 HTTP notification preview

2026-12-05. Local ELF build for a bounded console test. It serves a single test page on TCP port 8080. It uses the earlier [baseline toast](ELF_TOAST_GAMEPLAY_01.md) for both the TV code and the test notification. The five-prayer editor and storage remain in the development preview.

The listener starts only if it can bind the port. It displays a random eight-character code on the TV. The browser submits that code directly to the console using the Test notification button. The code is never included in the page, startup transcript or repository. The listener exits after the first accepted request, five incorrect codes, or three minutes. Use a trusted LAN for this HTTP test. A persistent service needs separate pairing and storage validation.

Build with `bash tools/build-toast.sh http-preview`. ELF SHA-256 `792cc2b35c2108917f55ab48bb013e8173e57bff984eae3a67baf6b91e162bbc`. The pinned SDK compiled and linked the listener, monotonic timeout, toast and random-source calls. A host run with a simulated toast backend served the page, rejected requests lacking the correct origin or code, accepted a correct request and exited. All 53 host tests passed. Console bind, TV code visibility and real toast remain to be verified.

## Console attempts

- 13:09:39 Europe/London. The first ELF transferred without a startup response. The user saw no code and confirmed the console remained responsive. A single GET to the expected port timed out.
- 13:11:02. The second ELF, SHA-256 `ed1a37c1e1aae2a6a8404195bb36ceb6166a6680787794385c3d52e62bcd0552`, removed the extra runtime dependency by using the SDK's kernel random query. It returned `ATHAN_HTTP ERROR listen`. This proves it reached startup, but that revision grouped socket, bind and listen errors.
- The diagnostic revision, SHA-256 `79ae5e5a7a02fff8a9f43f9dfd0770797909a35950b6cd9bde2f164641ee0f14`, sets the SDK IPv4 address length, reports the precise failing step and errno, and tries port 18080 only if port 8080 is in use.
- 13:11:49. The diagnostic revision reported READY on port 18080 as PID 369. Its fallback is only used if binding port 8080 returns address in use. A read-only GET returned 200 with the expected page. The user confirmed the browser displayed Sent after entering the code and clicking Test notification, and the PS5 showed the test popup with an audible blip. Early process observations found the listener still present while the test was being confirmed. After the user confirmed the Sent message, a read-only observer found PID 369 absent at 13:13:26, before the three-minute deadline. No code was recorded. The trial verifies browser-to-console notification delivery on this stack.
