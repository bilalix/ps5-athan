# Audio launch-model proposal

Date: 2026-12-04. Status: the user authorized a local feasibility title build, now completed; the user later authorized deploying/testing the new title, and foreground sound succeeded; no production helper architecture approved.

## Problem and evidence

The plain ELF survives gameplay and delivers notifications, but its tested system-user MAIN/BGM audio ports report no output route even after explicit owned-handle gain setup. Active-user open fails with 0x80260011; owned-stream association with the audio-focus application fails with 0x809b00ff. The first tone was inaudible with otherwise normal TV audio. See [console evidence](../compatibility/C06_ROUTING_DIAGNOSTICS.md).

Do not infer that every launch context or background audio API is impossible. We have not validated a working route, and more loud/long tones do not answer the registration/context question.

## Concrete next options

| Option | Proposed work | Required evidence and product impact |
|---|---|---|
| Investigate a registered homebrew audio helper | Identify an existing user-installed, app-owned launch path; inspect its packaging/build contract and audio eligibility; prepare a minimal app-context tone experiment before building the service | Must prove sound in that context, then survival/mixing during game launch. A foreground-only success does not satisfy background Athan; registration may still not grant music/background privileges. Adds a second component only if evidence justifies it |
| Keep the single-ELF boundary and continue source research | Research other documented stream/process eligibility interfaces, with a specific hypothesis before another probe | Preserves original packaging, but there is no presently validated routing fix or delivery estimate. No blind credential/offset experiments |

Recommendation: investigate the first option as a feasibility branch while retaining the background scheduler design, rather than committing to an unproven helper architecture. The user has been asked whether this launch-model investigation is acceptable. Do not remove Athan audio from requirements without an explicit product decision.

Shell-process injection and identity borrowing appear in some upstream projects, but are outside this proposal. They would change a central console process rather than simply own a new audio handle, and must not be adopted silently as a small audio fix. Public release, firmware-wide compatibility and continuous gameplay audio remain unproven under either option.

## Before deployment or helper architecture adoption

Inspect the installed launcher/mount/upload path and exact revisions before deploying the now-built standalone probe. The local artifact and candidate launch steps are in NATIVE_AUDIO_APP.md; compatibility of that path with the user stack is still unverified. Keep existing successful notification/lifetime evidence and exact-stack labels. Full application implementation stays behind the established design checkpoint.

Source-planning follow-up: [APP_CONTEXT_PLAN.md](../compatibility/APP_CONTEXT_PLAN.md) distinguishes manager/ELF launch from a registered title and records a pinned template candidate. The user supplied tools and ordinary game examples; no audio-capable homebrew host was established, and none is required for further source planning. Do not ask them to repeat the same inventory or imply their console lacks apps. No helper has been built/deployed or adopted as the application architecture.

Authorized feasibility work: the user approved inspecting/building a standalone sound test locally, without installation. [The concrete native title](../compatibility/NATIVE_AUDIO_APP.md) is built as a media app with provisional ID PPSA97941, one quiet attempt and on-screen results. This approves the local experiment only; it is not evidence of audible output, firmware compatibility, gameplay survival or an adopted two-component service design.

Hardware follow-up: [native app test 01](../compatibility/NATIVE_AUDIO_APP_TEST_01.md) now establishes audible foreground playback and normal user-observed closure. The proposed registered-app route therefore has positive evidence, but game coexistence and background runtime are still open. Next design a bounded delayed-audio worker test independent of render callbacks before selecting a production split architecture.
