# Third-party inventory

Current use is local toolchain preparation and an unmodified upstream sample. Downloaded toolchain sources and generated artifacts are ignored. The application embeds Arabic timezone city names as described below.

| Component | Pinned identity | Upstream license information | Current use |
|---|---|---|---|
| ps5-payload-dev/sdk | 6dfb63e80473652badecb1bbe56897a884fd0733 | [LICENSE](https://github.com/ps5-payload-dev/sdk/blob/6dfb63e80473652badecb1bbe56897a884fd0733/LICENSE), GPLv3-or-later by README default; per-file exceptions including BSD headers | SDK and GPLv3-or-later hello_world sample |
| ps5-payload-dev/elfldr | 569a642092ede64a5fc15f5f859d810bc20fe6e3 | [LICENSE](https://github.com/ps5-payload-dev/elfldr/blob/569a642092ede64a5fc15f5f859d810bc20fe6e3/LICENSE), GPLv3-or-later by README | Source inspection only; not built or deployed |
| Ubuntu LLVM 18 packages | 1:18.1.3-1ubuntu1, eleven package hashes in tools/llvm-packages.sha256 | Per-package copyright files in .local/llvm/usr/share/doc; LLVM and bundled components have their own terms | Local cross-compiler, linker and associated tools |

This inventory is not a license grant for third-party code or a final application license decision. Before distributing an ELF, audit all linked runtime/sample components and their individual notices, choose a compatible project license and include required license texts, notices and corresponding source as applicable. No audio asset is included.

The probe sources under probes/ are marked GPL-3.0-or-later. probes/common/notify.h retains attribution for the notification ABI from John Tornblom's pinned SDK hello-world sample. The process observer follows the pinned SDK's sysctl usage pattern. Distribution obligations still apply before sharing binaries.

Audio API reference: [ps5-payload-dev/SDL ee4c47dc0d617b3bc8f35108f9956baf228a1322](https://github.com/ps5-payload-dev/SDL/tree/ee4c47dc0d617b3bc8f35108f9956baf228a1322/src/audio/ps5), zlib license. probes/audio-tone/audio_api.h is explicitly marked as an altered minimal adapter and preserves the upstream notice. The SDL library itself is not built or linked. See tools/audio-reference.lock for the source-inspection pin.

Audio diagnostic interface references: OpenOrbis/OpenOrbis-PS4-Toolchain 0a1aaf9dd4a92695538bdeb09fb056d06dd11725; griches/PS5_DevTools e225e022565ae43afacfecdd272037f1752d2803; mpereiraesaa/prospero-win 18115ce13e07cc3d70ca1a8a5a10ea6c8ef63dbe; ramalhoboss/BrowserPS5 67e3ff598b33f209710d6d673d30cef806a9d39e. Only declaration/layout/usage facts informed the new GPL probe implementation; their application implementations are not vendored or linked. Pins and source links are in tools/audio-diagnostic-reference.lock and docs/compatibility/C06_ROUTING_DIAGNOSTICS.md. Existing SDL-derived adapter retains its complete notice.

Native-title feasibility build: BlackBearRevived/ps5-native-app-boilerplate at 00fa9f1688a7b331a8d8244ef423f4484370391a, GPL-3.0-or-later, is cloned only into ignored local tools. Its attributed renderer/startup/build converter and independently generated GPL runtime are used in the local title. Source files retain upstream notices in staging; the project's new native probe is GPL-3.0-or-later. The template's separate SDK v0.42 archive and zlib 1.3.2 source are checksum-pinned; zlib is linked only into host tools. Ninja 1.11.1-2 is locally extracted, not shipped in the PS5 title. The original procedural waveform icon is project-generated. No upstream selection audio or background graphics are packaged. See tools/native-app.lock and docs/compatibility/NATIVE_AUDIO_APP.md for hashes and provenance. Public distribution still requires the full corresponding-source/license audit; nothing was published.

## Arabic timezone names

The settings page embeds exemplar city names extracted from [Unicode CLDR JSON 48.0.0](https://github.com/unicode-org/cldr-json/blob/48.0.0/cldr-json/cldr-dates-full/main/ar/timeZoneNames.json).

```text
UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright © 2015-2024 Unicode, Inc.

NOTICE TO USER: Carefully read the following legal agreement. BY
DOWNLOADING, INSTALLING, COPYING OR OTHERWISE USING DATA FILES, AND/OR
SOFTWARE, YOU UNEQUIVOCALLY ACCEPT, AND AGREE TO BE BOUND BY, ALL OF THE
TERMS AND CONDITIONS OF THIS AGREEMENT. IF YOU DO NOT AGREE, DO NOT
DOWNLOAD, INSTALL, COPY, DISTRIBUTE OR USE THE DATA FILES OR SOFTWARE.

Permission is hereby granted, free of charge, to any person obtaining a
copy of data files and any associated documentation (the "Data Files") or
software and any associated documentation (the "Software") to deal in the
Data Files or Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, and/or sell
copies of the Data Files or Software, and to permit persons to whom the
Data Files or Software are furnished to do so, provided that either (a)
this copyright and permission notice appear with all copies of the Data
Files or Software, or (b) this copyright and permission notice appear in
associated Documentation.

THE DATA FILES AND SOFTWARE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF
THIRD PARTY RIGHTS.

IN NO EVENT SHALL THE COPYRIGHT HOLDER OR HOLDERS INCLUDED IN THIS NOTICE
BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES,
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THE DATA
FILES OR SOFTWARE.

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder.

SPDX-License-Identifier: Unicode-3.0
```

## Offline city catalog

The catalog in tools/adhan-cities.json contains selected places, adjusted formatting, and retained legacy presets. The new rows derive from [GeoNames cities15000 and countryInfo](https://download.geonames.org/export/dump/readme.txt) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Dates and coordinates are supplied without warranty. The Arabic territory names use [Unicode CLDR JSON 48.0.0 territories](https://github.com/unicode-org/cldr-json/blob/48.0.0/cldr-json/cldr-localenames-full/main/ar/territories.json) under the Unicode License V3 above.

Input files fetched on 2026-12-07 with SHA-256 hashes:

- GeoNames cities15000.zip — a5ba722403370455529583fb7c92444cb53a033a2355cb43c491731b2bcb3cea
- GeoNames countryInfo.txt — 79f8f59ea01cbb40438bf1856dd6c2ff201f03f8fc72d0530b2646aaf603ef04
- CLDR Arabic territories.json — b78c4a11a9ad8358048998bcda2eb49e205d5ab281f85991ed097af7b972c3d7

### Extended offline catalog
tools/cities.tsv is a filtered and reformatted selection from [GeoNames cities1000](https://download.geonames.org/export/dump/cities1000.zip) and countryInfo under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Includes alternate names, added Cambridge aliases and the existing CLDR Arabic territory labels. Archive SHA-256 9f8bfd70589983cd888d93e52d2847afed40d2e7a8e711b7958368df7a3b73cc. The countryInfo hash matches the snapshot above. Regenerate with python3 tools/expand-cities.py build/cities1000.zip build/countryInfo.txt build/admin1.txt build/admin2.txt using those snapshots.

Regional labels derive from [GeoNames administrative divisions](https://download.geonames.org/export/dump/) under CC BY 4.0. Save admin1CodesASCII.txt as admin1.txt (SHA-256 f8f097f17c62ce2d751a235be3cae5ca5d099c5794d8eab3afb0385f08f05813) and admin2Codes.txt as admin2.txt (2750f2aa9a76d7200d9c0462f9141342743d8e91b362f42e7bcc0835359bf092).
