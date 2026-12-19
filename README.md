# PS5 Adhan

Adhan is an experimental offline prayer reminder app for homebrew-enabled PS5 consoles. Open Adhan from Media, choose your city and check the five prayer times. While you play, a PS5 notification and a short sound announce each enabled prayer.

![Arabic dashboard with sample times](docs/design/dashboard.png)

*Local preview with sample times. The dashboard supports Arabic, English and both Mihrab themes.*

## Try it

- [Installation and first use](docs/installation.md) covers prerequisites, settings and stopping Adhan.
- [Compatibility](docs/compatibility.md) lists what has been tested and what remains open.
- [Development](docs/development.md) explains how to build the installer or try the dashboard without a console.

On Ubuntu 24.04 amd64 with Python 3, Git, Make, a C compiler and time zone data, run:

~~~sh
make test
make preview
~~~

Open http://127.0.0.1:8080/ for a local preview. Notifications are simulated. For a PS5 build, run `make setup` once, then `make package`. The output is `dist/Adhan.elf`. No build target contacts the console.

**Use the PS5 service only on a trusted local network.** Anyone who can reach its settings page can read and change settings. Start it manually after homebrew setup. Full Adhan audio and automatic startup remain future work.

## Project reference

[Requirements](PROJECT_SPEC.md) · [Architecture](docs/architecture.md) · [Colour palette](docs/design/MIHRAB_PALETTE.md) · [Changes](CHANGELOG.md) · [Status](docs/STATUS.md) · [Decisions](docs/DECISIONS.md) · [Development log](docs/DEVELOPMENT_LOG.md) · [Third-party notices](THIRD_PARTY_NOTICES.md)
