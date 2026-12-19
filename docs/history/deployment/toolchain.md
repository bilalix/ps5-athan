# M0a: local toolchain and minimal ELF

Verified on 2026-12-04 (Europe/London). Scope: local bootstrap and cross-build only. The original M0a verification was local only. Subsequently, one authorized hello-world transfer produced a user-observed notification; see [C01 retry](../compatibility/C01_RETRY_01.md). Full lifecycle and firmware compatibility are not established.

## Environment

| Item | Observed value |
|---|---|
| Distribution | Ubuntu 24.04.5 LTS, amd64 |
| WSL kernel | 6.6.87.2-microsoft-standard-WSL2 |
| Available project filesystem space before setup | 926 GiB reported by df -h |
| Existing host tools | GCC 13.3.0, GNU Make 4.3, Python 3.12.3, Git, curl, wget, readelf, pkg-config, unzip |
| Missing at initial inspection | Clang, LLD, llvm-config; no SDK in checked conventional paths or SDK environment variables |
| Selected compiler/linker | Ubuntu Clang and LLD 18.1.3, package version 1:18.1.3-1ubuntu1 |
| Local tools footprint | Approximately 852 MiB before the isolated bootstrap check |

Noninteractive sudo was unavailable. The bootstrap downloads and extracts Ubuntu packages under `.local/llvm`, leaving system packages unchanged. It is intentionally limited to Ubuntu 24.04 amd64 and depends on host runtime libraries; this is not a hermetic container or a promise of bit-identical output on other hosts. The installed host runtime-library baseline is recorded in [host-runtime.txt](host-runtime.txt).

## Pinned sources and licensing

- SDK: [6dfb63e80473652badecb1bbe56897a884fd0733](https://github.com/ps5-payload-dev/sdk/tree/6dfb63e80473652badecb1bbe56897a884fd0733).
- Loader reference only: [569a642092ede64a5fc15f5f859d810bc20fe6e3](https://github.com/ps5-payload-dev/elfldr/tree/569a642092ede64a5fc15f5f859d810bc20fe6e3). This does not identify the user's installed loader and is not a request to replace it.
- Source revisions are locked in [toolchain.lock](../../../tools/toolchain.lock); all eleven downloaded LLVM packages are pinned by version and [SHA-256](../../../tools/llvm-packages.sha256). Packages came from Ubuntu's configured APT repositories. Git commit identity and package hashes record the retrieved inputs; no separate upstream signed SDK release was selected or verified.
- The SDK declares GPLv3-or-later except separately licensed files, including BSD material in `include/freebsd`. Its hello-world sample is GPLv3-or-later. The loader declares GPLv3-or-later. See [third-party notices](../../../THIRD_PARTY_NOTICES.md). Application licensing/distribution remains a separate decision.

The SDK README lists clang-18/lld-18, but the pinned Makefile.inc also requires llvm-config and uses its bindir for clang, llvm-ar and ld.lld. This is why the bootstrap includes LLVM development/tool packages. C++ support via libcxx.sh is deliberately not built: it is unnecessary for this C sample and would introduce additional fetched dependencies.

## Repeat the build

In Ubuntu, from the project root:

```bash
make toolchain
make sample
```

The first command verifies cached package hashes, downloads missing exact-version packages, checks out pinned sources, then cleans/builds/installs the SDK into `.local/ps5-payload-sdk`. It refuses to overwrite tracked source changes. The compiler environment is scoped to scripts via tools/env.sh; no shell profile changes are needed. If a pinned package is removed from the configured repository, bootstrap fails rather than silently selecting a new version. Review and update the lock/checksums deliberately.

The second command copies the upstream hello_world source and Makefile unchanged into `build/probes/hello_world`, runs its clean build, and records:

- `hello_world.elf`, `SHA256SUMS` and `build.log`;
- `elf-inspection.txt` from readelf headers, segments, symbols and dynamic metadata;
- `build-manifest.json` with source/compiler identities, project base commit, dirty-state flag, input hashes, command and artifact hash.

SDK build output is in `build/toolchain/sdk-build.log`. Both `.local/` and `build/` are ignored by Git. There is no deployment target in the project Makefile. Do not run the upstream sample's `test` target: it deploys. Do not run the PS5 ELF on Ubuntu.

## Local verification result

The SDK built successfully. Its build emitted upstream warnings for unimplemented libc helpers, a vfork declaration and libufs pointer signedness; it was not warning-free. The unmodified sample compiled with its upstream `-Wall -Werror -g` options and no sample warnings.

A fresh isolated SDK bootstrap using the checked package cache passed. Final shell syntax, manifest/input-hash, ignored-artifact, Markdown file-link and Git whitespace checks passed.

Two clean sample builds at the same path produced the same SHA-256:

```text
c048b9aef37d0ed96e2b084eb754135c9f3e97113a390f9f0c33efd9d7f8b955
```

Artifact size: 112608 bytes. ELF64, little-endian x86-64, DYN/PIE, entry 0x64. Dynamic dependencies: libkernel_web.sprx, libSceLibcInternal.sprx and libSceNet.sprx. These are PS5 imports, not Linux runtime libraries. A snapshot of the build manifest is [m0a-build.json](m0a-build.json). Debug information contains the build location, so the hash is a local baseline, not a cross-directory reproducibility claim.

The sample calls sceKernelSendNotificationRequest with "Hello, world!" and returns its result. A visible notification alone would not prove process cleanup, lifetime during gameplay or background audio. Subsequently the user observed its notification and a responsive console on one authorized send; see [C01 retry evidence](../compatibility/C01_RETRY_01.md). C01 clean exit and C02–C12 criteria remain open.

## Source evidence and limits

The pinned [SDK kernel initialization](https://github.com/ps5-payload-dev/sdk/blob/6dfb63e80473652badecb1bbe56897a884fd0733/crt/kernel.c) includes a 0x13600000 firmware case. The [startup runtime](https://github.com/ps5-payload-dev/sdk/blob/6dfb63e80473652badecb1bbe56897a884fd0733/crt/crt.c) initializes kernel access, patches and dynamic linking before main. A small main function is therefore not a side-effect-free native executable: use the exact-stack compatibility gate before target execution.

The loader source has an elfldr_spawn path creating a separate process, consistent with its README's background-process description. This is upstream implementation evidence, not proof about the installed loader, process survival or rest-mode behavior. The user has since reported kstuff-ng 1.03, the startup sequence and forced-shutdown recovery fallback; see [console setup](../compatibility/CONSOLE_SETUP.md). Installed loader identity/version remains unknown and recovery has not been validated for our probes.

## Next probe design

1. C01: use the unmodified sample as an initial SDK smoke test only after console deployment is authorized; capture startup/notification and independent process-exit evidence. Record exact stack and ELF hash.
2. C02: prepare a separate finite-duration heartbeat probe with monotonic timestamps and bounded output; survive sender disconnect and recorded game transitions, then exit automatically. Do not reuse the notification-only sample as lifetime evidence or reload it as an ongoing scheduler.
3. C04: a separate explicit notification during gameplay, with channel outcome and process health recorded. Arabic remains C05.
4. C06/C12: inspect a supported native audio interface or pinned audio implementation first. No audio backend or valid game-mixing API has yet been selected. Begin with a short low-gain tone and bounded auto-stop; then validate explicit cancellation before licensed audio playback.

The finite lifetime bounds the early probe even before a general service-stop API exists. It does not replace testing controlled shutdown for the eventual long-running service. See [FIRST_MILESTONE.md](../FIRST_MILESTONE.md).

## Later lifecycle probe

The authorized [C02 heartbeat test](../compatibility/C02_HEARTBEAT_01.md) adds make heartbeat and make observer PID=<pid>, plus tools/send-probe.py for deliberate one-shot sends under user authorization. Gameplay notifications and PID presence were observed, but the final observer transfer timed out and termination remains unverified. This does not replace the earlier M0a build evidence or establish an audio API.

Lifecycle follow-up: [independent PID absence](../compatibility/C02_EXIT_RECOVERY.md) was obtained after the transfer timeout did not recur. The Makefile now also provides make audio-tone; see the [native tone candidate](../compatibility/C06_AUDIO_PLAN.md). These are feasibility probes, not application targets, and build commands never deploy.
