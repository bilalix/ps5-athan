# Changelog

## 0.9.1 — 2026-12-22

- Start reminders when Adhan.elf installs or verifies a matching title. Repeat runs leave a running service alone.
- Suppress Adhan startup confirmations. Keep errors, test notifications and scheduled reminders. ShadowMount controls its own messages.
- Existing beta installations remain protected from overwrite.

## 0.9.0-beta — 2026-12-21

- Show About & Licences in Arabic and English. Include the dated template change notice and SDK header acknowledgements in the downloads.
- Keep password-free access from phones and computers on a trusted local network. Anyone who can reach the dashboard can view the saved location, change settings or stop reminders.
- Use IV9999 for the private release candidate. The installer still refuses to overwrite a different build.
- License Adhan’s original software under [GPL-3.0-or-later](LICENSE).
- Install Adhan as a PS5 Media tile and run reminders during gameplay.
- Choose a location from 50,000 offline presets, enter coordinates or set five times manually.
- Use verified GeoNames data for the seven original presets and remove duplicate Cairo and Dubai results. Existing schedules keep their saved coordinates.
- Show a location pin with the Mihrab star beside the dashboard city.
- Preview reminders, save schedules and toggle individual prayer bells.
- Use the Arabic or English dashboard in light or dark Mihrab colours.
- Build one installer with a matching checksum. An [isolated fresh installation](docs/compatibility/fresh-install.md) passed setup and gameplay checks on PS5.
