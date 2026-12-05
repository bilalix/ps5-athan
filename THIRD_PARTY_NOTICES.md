# Third-party inventory

Current use is local toolchain preparation and an unmodified upstream sample. Downloaded tools, sources and generated artifacts are ignored, not vendored or released by this repository.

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
