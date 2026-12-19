# Adhan application requirements

## Current milestone — 0.9.0-beta

Deliver one offline installer for a PS5 Media launcher and a background prayer reminder service. The launcher opens the browser on the console. The same page is available on the trusted local network. A game can run after the launcher exits.

## Expected behaviour

- Offer city-first setup in Arabic by default, with English and mirrored layouts. Search 50,000 offline locations by city or country. Use available aliases, regional labels and conservative spelling tolerance. Retain custom coordinates and manual prayer times.
- Preview changes before saving. Use the selected city's time zone and coordinates. Support Muslim World League, ISNA and Karachi calculation profiles, standard or Hanafi Asr and optional angle-based high-latitude adjustment. Report unavailable times.
- Show five prayer cards, the next enabled reminder and a countdown based on the service clock. Use the [Mihrab palette](docs/design/MIHRAB_PALETTE.md). Show a sun to switch to light mode and a crescent to switch to dark mode. Remember language and theme per browser.
- Save dashboard bell toggles immediately without navigating. Save edits explicitly in settings. Back or Cancel discards unsaved settings. Test notifications use the interface language.
- Persist settings and reminder claims across restarts. Avoid repeating a prayer on the same local day. Deliver at most the latest eligible reminder within a two-minute late window. Ignore stale reminders. Reset clears settings and retains claims.
- Use system notifications with the console sound. No online prayer API, microphone, personal account or location upload is required.
- Refuse conflicting installations and preserve user records. Keep console details and raw logs outside version control.

## Boundaries

The current service assumes a trusted LAN and does not authenticate settings clients. Network hardening and distribution licensing need review before a public release. The [roadmap](docs/ROADMAP.md) records proposals for themes, sidebar settings, Dhikr reminders, homebrew startup, audio, notification preferences and calculation methods. These proposals fall outside the current milestone.

See [architecture](docs/architecture.md), [evidence](docs/compatibility.md), [decisions](docs/DECISIONS.md) and the [original feasibility proposal](docs/history/ORIGINAL_SPEC.md). Earlier plans are historical.
