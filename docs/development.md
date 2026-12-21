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

## Private release build

Run `make release` in the prepared Ubuntu checkout. This builds locally and never deploys or publishes. Keep at least 2 GB free for the isolated build. The current target is specific to 0.9.0-beta. It requires the two SDK revisions in the local SDK Git repository, including the v0.42 commit, and the launcher template revision. Use a clean, reviewed set of source inputs. The archive reads working files at tracked paths, so review new untracked application files before packaging.

- `dist/Adhan-0.9.0-beta.zip` contains the ELF, instructions in English and Arabic, GPL, third-party notices, additional licences, the full source archive and internal SHA-256 checksums.
- `dist/Adhan-0.9.0-beta-source.tar.gz` is the same source archive, also available on its own. See [rebuild instructions](../tools/release/BUILD.md).
- `dist/Adhan-0.9.0-beta-SHA256SUMS` covers both archives. From dist run `sha256sum -c Adhan-0.9.0-beta-SHA256SUMS`. Check the command succeeded before using the outputs. A failed build can leave earlier artifacts in dist.

The [release script](../tools/release/prepare.sh) generates time-zone tables from the supplied IANA 2026f source and 497 named zones. It excludes the machine-specific localtime entry. Ordinary make package uses the host database and can differ. The script exports selected application files and the pinned dependency build sources, unpacks the source in a fresh directory, downloads pinned build tools, runs tests and checks that the rebuilt ELF matches byte for byte before assembling the ZIP. Release scripts and logs stay in the maintainer checkout. Never upload the entire dist or build directories.

Before sharing, review the [redistribution checklist](REDISTRIBUTION.md) and [title identity](TITLE_IDENTITY.md). Verify the archives again after any input change. Checksums alone do not authenticate the publisher.
