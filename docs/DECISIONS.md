# Current decisions

## 2026-12-07 — Application cleanup

Keep the experimental branch at 291fe94 as the reference for historical probes and their tests. Isolate the installer, launcher, service, calculation and PS5 adapters. Keep the console workflow and wire format stable. Bundle web sources locally so the console serves one page. Build without deployment and verify the installer hash.

Keep stable location IDs and separate the large catalog from the transferred service. Preserve the browser overlay, bilingual Mihrab dashboard and immediate bell saves. Retain manual startup and native notification sounds. Distribution and optional autostart remain separate decisions.

See the [decision history](history/DECISIONS.md) for supporting evidence, rejected approaches and alternatives.

## 2026-12-19 — Use 0.9.0-beta for the first planned release

The core prayer reminders have passed [console checks](compatibility.md) on one setup. The beta label reflects the need for broader compatibility and long-running tests. Use VERSION for the project version and retain the separate PS5 title metadata. Keep earlier test records under their original identifiers.
