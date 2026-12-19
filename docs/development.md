# Development

Use Ubuntu 24.04 amd64, including Ubuntu under WSL. Run commands from the checkout root with Ubuntu Git. Host checks need Python 3.12, tzdata, Make, Git and a C compiler. Cross-building also uses apt-get, dpkg-deb, binutils and standard build tools. The first setup and package build need network access to fetch pinned dependencies.

| Command | Result |
| --- | --- |
| `make test` | Generate assets and run the Python and native host tests, using temporary storage and loopback. |
| `make browser-test` | Exercise the bundled UI against simulated responses using google-chrome in an isolated profile. |
| `make preview` | Run the local Python preview on port 8080. Stop with Ctrl+C. |
| `make setup` | Prepare the payload SDK, compiler, Ninja and native launcher template under .local. |
| `make build` | Build the service, title and installer. |
| `make package` | Copy the installer and checksum to dist and verify the checksum. |
| `make clean` | Remove generated application outputs. Preserve the SDK, cached downloads, private records and local preview state. |

Inspect build/service/build-manifest.json, build/title/sha256.json and build/installer/build-manifest.json for inputs and hashes. The time zone data comes from the build host. Builds on different hosts may differ.

## Editing

Change the files in web, then rebuild. The template lists the order in which JavaScript, CSS and locale data are inserted into the offline page. The embedded service and Python preview use the same generated HTML. The Python preview simulates delivery and has optional development-only pairing. Native behaviour must be checked separately.

Use the checked-in data for normal builds. For intentional regeneration, use the pinned inputs in [third-party notices](../THIRD_PARTY_NOTICES.md) and review IDs, coordinates and counts. Ship the resulting catalog and service together.

## Privacy and review

Use .local/private/console.json for console connection details. Never log the address or commit raw console responses, credentials, personal coordinates or generated installers. Check both the staged diff and the index before any authorised push. Keep hardware observations separate from host results. Record work in the [development log](DEVELOPMENT_LOG.md).
