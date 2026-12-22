# Adhan application requirements

## Current milestone — 0.9.1

Deliver one offline installer for a PS5 Media launcher and a background prayer reminder service. The launcher opens the browser on the console. The same page is available on the trusted local network. A game can run after the launcher exits.

## Expected behaviour
- Running Adhan.elf installs or verifies the title, then starts reminders without opening the browser. Reuse an existing service. Report errors only during startup. Do not edit Payload Manager settings. Keep manual launch and normal prayer and test alerts.

- Offer city-first setup in Arabic by default, with English and mirrored layouts. Search 50,000 offline locations by city or country. Use available aliases, regional labels and conservative spelling tolerance. Retain custom coordinates and manual prayer times.
- Preview changes before saving. Use the selected city's time zone and coordinates. Preserve [legacy city schedules](docs/ASSET_PROVENANCE.md) across upgrades and unrelated edits. Adopt current coordinates only when a new selection is saved. Support Muslim World League, ISNA and Karachi calculation profiles, standard or Hanafi Asr and optional angle-based high-latitude adjustment. Report unavailable times.
- Show five prayer cards, the next enabled reminder and a countdown based on the service clock. Use the [Mihrab palette](docs/design/MIHRAB_PALETTE.md). Show a sun to switch to light mode and a crescent to switch to dark mode. Remember language and theme per browser.
- Offer an offline About & Licences page in Arabic and English with the version, contributor credit, licence rights, warranty disclaimer, data sources and instructions for locating full terms. Back returns to the previous screen without discarding edits.
- Save dashboard bell toggles immediately without navigating. Save edits explicitly in settings. Back or Cancel discards unsaved settings. Test notifications use the interface language.
- Persist settings and reminder claims across restarts. Avoid repeating a prayer on the same local day. Deliver at most the latest eligible reminder within a two-minute late window. Ignore stale reminders. Reset clears settings and retains claims.
- Use system notifications with the console sound. No online prayer API, microphone, personal account or location upload is required.
- Refuse conflicting installations and preserve user records. Keep console details and raw logs outside version control.

## Boundaries

The current service assumes a trusted LAN and does not authenticate settings clients. Adhan’s original software uses [GPL-3.0-or-later](LICENSE). Complete the [redistribution review](docs/REDISTRIBUTION.md) before public release. For 0.9.1, keep [trusted local network access](docs/NETWORK_REVIEW.md) without pairing or passwords. The [roadmap](docs/ROADMAP.md) records proposals for themes, sidebar settings, Dhikr reminders, an in-app Autoload checkbox, audio, notification preferences and calculation methods. These proposals fall outside the current milestone.

See [architecture](docs/architecture.md), [evidence](docs/compatibility.md), [decisions](docs/DECISIONS.md) and the [original feasibility proposal](docs/history/ORIGINAL_SPEC.md). Earlier plans are historical.
