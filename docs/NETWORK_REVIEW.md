# Network access review — 2026-12-20

Private 0.9.0-beta working tree. Source review and existing local tests only. No live network testing or PS5 changes. The beta decision is recorded below.

## Release findings

- **High — settings and controls are open to reachable devices.** In [main.c](../src/service/main.c) the PS5 build leaves the IPv4 address at zero, listening on all IPv4 interfaces on port 18080. Network routing and filtering determine reachability. This alone does not establish internet exposure. Closing the dashboard can leave the listener running with the scheduler.
- **Privacy.** The [HTTP service](../src/service/http.c) returns the schedule, timezone and, in automatic mode, saved coordinates and city key. Its browser response always reports authenticated and disables pairing. The [UI](../web/js/app.js) uses that flag to show settings. It provides no identity check.
- **Control.** Reachable clients can use the dashboard to edit or reset settings, send test alerts or stop reminders. Revision checks prevent stale edits. Matching Host and Origin checks help with unwanted browser requests, but do not identify a trusted user. See [OWASP on request origin checks](https://cheatsheetseries.owasp.org/cheatsheets/Cross-Site_Request_Forgery_Prevention_Cheat_Sheet.html).
- **Transport.** LAN HTTP provides no encryption. A code alone would leave location and settings traffic unprotected. See [OWASP REST security guidance](https://cheatsheetseries.owasp.org/cheatsheets/REST_Security_Cheat_Sheet.html).
- **Timing.** The service handles one client at a time alongside the scheduler. Header reads and response writes each have a two-second budget. A slow connection can delay the next tick. No missed reminder was demonstrated.

Existing safeguards include a loopback-only launcher status check, bounded headers, no-store responses, frame restrictions and a three-second test alert cooldown. Keep these. The native host build and [development preview](../tools/development/server.py) use loopback. Passing host tests cannot prove the PS5 listener is restricted.

## Decision for 0.9.0-beta — 2026-12-21

Keep the dashboard available on the PS5 and other devices on a trusted local network. The owner chose to retain simple access without pairing or passwords and accepted the risks above. Console-only access was considered and declined. Warn users in both languages and keep the service off the public internet.
