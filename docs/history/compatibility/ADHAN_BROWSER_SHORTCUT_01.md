# Browser-only Adhan Media shortcut

2026-12-06. Built a separate **Adhan Browser Test** title under provisional ID ADHN97943. Its metadata uses a loopback URL and its files contain only metadata and the Adhan icon. The installed Adhan launcher remains a separate title. The reference [web shortcut metadata](https://github.com/owendswang/ps5-web-file-manager/blob/main/assets/param.json) and pinned [SDK title install sample](https://github.com/ps5-payload-dev/sdk/blob/6dfb63e80473652badecb1bbe56897a884fd0733/samples/install_app/payload.c) informed the design.

Build with `bash tools/build-adhan-shortcut.sh`. SHA-256 `a348bfc7a422d1b494e05dab2203f35280123e5f351e665e217bb55668c7fd2a`. All 55 host tests passed. Console preflight found no title or source collision. First send was refused at connection with zero bytes sent. Next retry when ELF Loader is ready, then test opening the shortcut with the scheduler running and stopped.

After ELF Loader was enabled, both the direct-linked and SDK dynamic-loading builds transferred fully but produced no startup reply. Read-only checks found neither a title registration nor a folder under `/user/app`. The current dynamic-loading build SHA-256 is `5f52468a8aba2df268713fd7e5a0374507fe28369b0f8bd41f1f012f29a5e433`. Staged and verified the two shortcut files separately under `/data/homebrew/ADHN97943`; a normal scan queued without deferral, but subsequent exact-title checks still found no registration. The warm and stopped-service tests could not run. The separate test source remains staged. The existing Adhan tile was left in place.

Later read-only comparison confirmed the test metadata and the working Web File Manager shortcut use the same top-level keys, Media category and loopback URL format. ShadowMount copied the test metadata to the app locations but logged two source mount failures during installation. The user confirmed the only visible tile is the original Adhan. Registration remains blocked, and no browser or service-start claim can be made for the separate shortcut.

The user refreshed ShadowMount and saw an installation attempt, but Media still showed only the original Adhan tile. The notification confirms an attempt, while registration remains unverified. No console restart was reported.

## Direct registration diagnostics

2026-12-06. Instrumented the existing dynamic-load installer. The ELF entered `main` and wrote its first checkpoint. It timed out before confirming the registrar symbols had resolved, so the registration call was not observed. A follow-up build looked up only symbols already available to the process. It returned `ADHAN_SHORTCUT result=-4`, meaning at least one required symbol was unavailable. The follow-up stopped before writing files or calling registration. SHA-256 `0a4e3ae7c64497e489a92fd3279f7ce3086c4af9f3726d7f1f30f57c7136c78d`. The current loader path has no verified direct registration method.

## Browser test cleanup

2026-12-07. Removed the obsolete Adhan Browser Test at the user’s request. All five files under /data/homebrew/ADHN97943 and /user/app/ADHN97943 matched the local test metadata and icon. Prospero FTP returned 226 for the first deletion, which the client treated as unexpected. Rechecked remaining files and completed cleanup. Both parent listings confirmed the test folders absent and PPSA97943 present. The main launcher, service, metadata, settings and reminder history matched across the resumed cleanup. Next check for any repeat install notice at the next normal ShadowMount Plus start.
