# Adhan 0.9.0-beta redistribution review

**2026-12-20 · Hold external distribution.** This is an engineering review of private build dc5284f. It does not grant a licence or provide legal clearance. The project owner has adopted [GPL-3.0-or-later](../LICENSE) for Adhan’s original software. See the [licensing decision](DECISIONS.md). Do not send the ELF or ZIP to testers until the source and notice requirements are covered.

## Original build inventory

The [installer assembly script](../tools/build/embed.py) embeds six files inside Adhan.elf. The current package target produces only the installer and its checksum. Rebuilt SHA-256 for Adhan.elf is `1124a62b5b5525885754ffd99c44524d68b6826fd89d8796dc853ddea61cac0d`.

| Component | Evidence and release action |
| --- | --- |
| Installer and athan-service.elf | Rebuilt both with linker maps. Each matched its normal output byte for byte. Both use crt1.o and libc.a members syscalls.o and gmtime.o from [SDK 6dfb63e](https://github.com/ps5-payload-dev/sdk/tree/6dfb63e80473652badecb1bbe56897a884fd0733). Include matching GPL startup and system call sources. The MIT notice for gmtime is now in the [inventory](../THIRD_PARTY_NOTICES.md). Check individual BSD header notices before shipping source. |
| eboot.bin | The launcher build graph compiles Adhan main.cpp alongside demo_renderer.cpp, app_crt.cpp and app_cpp_runtime.cpp from [template 00fa9f1](https://github.com/BlackBearRevived/ps5-native-app-boilerplate/tree/00fa9f1688a7b331a8d8244ef423f4484370391a). Those template files carry GPL-3.0-or-later. Include their headers, sources and build controls. The launcher uses a separate SDK archive v0.42, whose local Git tag resolves to 4eb7012. The archive SHA-256 matches the [upstream release asset](https://github.com/ps5-payload-dev/sdk/releases/tag/v0.42). The SDK build script pins LLVM 18.1.8. The installed array header confirms Apache-2.0 WITH LLVM-exception. Preserve [applicable LLVM terms](https://github.com/llvm/llvm-project/blob/llvmorg-18.1.8/libcxx/LICENSE.TXT) when supplying headers. |
| sce_module/libc.prx | Its digest matches the [template checksum](https://github.com/BlackBearRevived/ps5-native-app-boilerplate/blob/00fa9f1688a7b331a8d8244ef423f4484370391a/runtime/libc.prx.sha256). Upstream describes a generated GPL shim. Supply libc_builder.cpp, its tooling/native/runtime manifests and build rules. This match alone does not independently establish provenance. |
| cities.tsv and embedded location data | [GeoNames](https://download.geonames.org/export/dump/readme.txt) uses [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Keep attribution, source and licence links and describe filtering, formatting and aliases. The [asset review](ASSET_PROVENANCE.md) records replacement of seven unsourced presets with GeoNames data. The installer hash above describes the earlier build. Arabic territory and time zone labels use [CLDR 48](https://raw.githubusercontent.com/unicode-org/cldr-json/48.0.0/LICENSE). The inventory contains the matching Unicode licence. Preserve it in downloads. Record the time zone database version for each build. |
| sce_sys/icon0.png and sce_sys/param.json | Include the [icon generator](../tools/build/draw-icon.py) and metadata. Resolve the [publisher prefix and title identity](TITLE_IDENTITY.md) before wider use. No recording is in the six-file payload. |

The PS5 loader and managers are external prerequisites. No copies belong in the download. Compiler, Ninja, zlib and the host converter are build tools. Review the converter's separate GPL terms if supplying its source. Preserve all relevant build scripts. Keep the two [SDK](../tools/toolchain.lock) and [launcher](../tools/native-app.lock) pins distinct.

## Distribution checklist

1. **Verify rights and notices.** All 16 tracked files under src carry GPL-3.0-or-later identifiers. Include the repository’s LICENSE and the [licence grant](../README.md#licence) with the release. Resolve the [remaining asset questions](ASSET_PROVENANCE.md), preserve applicable copyright and modification notices, and keep third-party terms distinct.
2. **Prepare matching source.** Follow [GPLv3 sections 1, 4–6](https://spdx.org/licenses/GPL-3.0-or-later.html). Include preferred editable sources, interface files, configuration, scripts and the exact covered dependency sources needed to build, install and modify this version. Review applicable system-library exclusions and whether installation information is required for the distribution method. Keep the project history, private settings and logs out of the bundle.
3. **Test delivery without repository access.** Provide a versioned source archive beside the binary at no additional charge, with clear links and a complete notice bundle. A private Git URL alone is inaccessible to outside recipients. Prefer one ZIP containing the ELF, instructions, checksums and notices. Defer a bare ELF download until notices and corresponding source are available to those recipients too. Test rebuilding from the proposed source archive without the developer checkout or cached dependencies.
4. **Review before sharing.** Verify every notice and source hash, check the package for private data, and resolve outstanding rights questions with qualified advice where needed. Include the [trusted network warning](NETWORK_REVIEW.md) in release instructions.

The repository remains private. The licence decision does not authorise publication.

## Private package update — 2026-12-21

The [release build](development.md#private-release-build) includes the complete source archive inside the installer ZIP and also supplies it separately. The source ships both SDK source subsets, the template build and runtime generation inputs, the icon generator, editable city tables, time-zone data, application sources, tests and build instructions. Individual upstream notices remain in the source files. The source build downloads public, checksum-pinned host tools, launcher SDK and zlib. It does not depend on access to this repository.

The ZIP includes [user instructions](../tools/release/README.md) and the project licence. Recipient notices are generated from the inventory without archived experiment notes or internal review links. Additional texts cover [LLVM](../tools/release/licenses/LLVM.txt), [Unicode](../tools/release/licenses/Unicode.txt), [CC BY 4.0](../tools/release/licenses/CC-BY-4.0.txt), [tzdata](../tools/release/licenses/tzdata.txt), [miniz](../tools/release/licenses/miniz.txt) and [zlib](../tools/release/licenses/zlib.txt). The MIT notice for gmtime is in the inventory.

Keep external distribution on hold pending final review of individual third-party terms, publisher identity and the intended distribution method. No new console test or public submission was part of packaging.

See the [2026-12-21 release review](RELEASE_REVIEW.md) for updated evidence and open questions.

## Header and interface notice update — 2026-12-21

See the [review follow-up](RELEASE_REVIEW.md) for the header inventory and dated statement. The app directs users to the release ZIP for full licence texts. Keep the four acknowledgements in the [inventory](../THIRD_PARTY_NOTICES.md) with release materials. Review the generated notices again when dependencies change.
