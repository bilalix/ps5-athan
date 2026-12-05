/* SPDX-License-Identifier: GPL-3.0-or-later
 * Uses the pinned template's GPL renderer. One quiet attempt per app launch.
 */
#include "demo_renderer.hpp"
#include "probes/native-audio/audio_probe.h"
#include <cstdio>
#include <ctime>
#ifdef ATHAN_DELAYED
#include <atomic>
#include <cerrno>
#include <pthread.h>
extern "C" int scePthreadCreate(pthread_t *, const pthread_attr_t *, void *(*)(void *), void *, const char *);
extern "C" int scePthreadDetach(pthread_t);
#endif
namespace {
struct native_audio_result result{};
#ifdef ATHAN_DELAYED
enum class Phase { waiting, running, complete, failed, expired };
std::atomic<Phase> phase{Phase::waiting};
std::atomic<long> elapsed_ms{-1};
void *delayed_audio(void *) {
    timespec start{};
    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
        phase.store(Phase::failed);
        return nullptr;
    }
    timespec remaining{25, 0};
    while (nanosleep(&remaining, &remaining) != 0) {
        if (errno == EINTR) continue;
        phase.store(Phase::failed);
        return nullptr;
    }
    timespec now{};
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
        phase.store(Phase::failed);
        return nullptr;
    }
    const long elapsed = (now.tv_sec - start.tv_sec) * 1000L +
                         (now.tv_nsec - start.tv_nsec) / 1000000L;
    elapsed_ms.store(elapsed);
    if (elapsed > 30000) {
        phase.store(Phase::expired);
        return nullptr;
    }
    phase.store(Phase::running);
    result = native_audio_run();
    phase.store(Phase::complete);
    return nullptr;
}
#else
bool attempted = false;
bool clock_failed = false;
std::time_t first_frame = 0;
#endif
void draw(ps5::demo::Canvas &canvas) noexcept {
    using ps5::demo::Color;
#ifdef ATHAN_DELAYED
    const auto current = phase.load();
#else
    struct timespec now{};
    if (!attempted) {
        if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
            clock_failed = true;
        } else if (!clock_failed) {
            if (first_frame == 0) first_frame = now.tv_sec;
            if (now.tv_sec - first_frame >= 3) {
                attempted = true; // Set before API calls so redraw/resume cannot replay.
                result = native_audio_run();
            }
        }
    }
#endif
    canvas.clear(Color::background);
    canvas.text(90, 65, "ATHAN AUDIO PROBE", 8, Color::white);
    canvas.text(90, 175, "LOCAL FEASIBILITY TEST - NOT THE ATHAN SERVICE", 4, Color::cyan);
    canvas.text(90, 240, "ONE QUIET TONE PER LAUNCH - NO VOLUME CHANGES", 4, Color::white);
#ifdef ATHAN_DELAYED
    if (current != Phase::complete) {
        const char *message = "WAITING FOR WORKER - TARGET 25 SECONDS";
        if (current == Phase::running) message = "CHECKING AUDIO ROUTE";
        if (current == Phase::failed) message = "WORKER OR TIMER FAILED";
        if (current == Phase::expired) message = "TONE WINDOW EXPIRED";
        canvas.text(90, 350, message, 5, Color::yellow);
    } else {
#else
    if (clock_failed) {
        canvas.text(90, 350, "CLOCK CHECK FAILED - AUDIO NOT STARTED", 5, Color::yellow);
    } else if (!attempted) {
        canvas.text(90, 350, "WAITING THREE SECONDS BEFORE ROUTE CHECK", 5, Color::yellow);
    } else {
#endif
        const char *status = result.tone_attempted ? "TONE ATTEMPT FINISHED - DID YOU HEAR IT?" : "NO USABLE ROUTE - TONE SKIPPED";
        canvas.text(90, 340, status, 5, Color::yellow);
        char line[128];
        std::snprintf(line, sizeof(line), "INIT %08X USER LOOKUP %08X USER OPEN %08X", (unsigned)result.init_rc, (unsigned)result.user_rc, (unsigned)result.user_open_rc);
        canvas.text(90, 435, line, 4, Color::white);
        std::snprintf(line, sizeof(line), "HANDLE %08X ACTIVE USER %d", (unsigned)result.handle, result.active_user);
        canvas.text(90, 495, line, 4, Color::white);
        std::snprintf(line, sizeof(line), "PORT STATE %08X THEN %08X ROUTE %u TO %u", (unsigned)result.state0_rc, (unsigned)result.state1_rc, result.route_before, result.route_after);
        canvas.text(90, 555, line, 4, Color::white);
        std::snprintf(line, sizeof(line), "GAIN %08X OUTPUT %08X CLOSE %08X", (unsigned)result.gain_rc, (unsigned)result.output_rc, (unsigned)result.close_rc);
        canvas.text(90, 615, line, 4, Color::white);
        std::snprintf(line, sizeof(line), "TONE FRAMES %u PEAK 512 OF 32767", result.frames);
        canvas.text(90, 675, line, 4, Color::cyan);
        canvas.text(90, 755, "API SUCCESS DOES NOT PROVE AUDIBLE PLAYBACK", 4, Color::yellow);
    }
#ifdef ATHAN_DELAYED
    if (const auto elapsed = elapsed_ms.load(); elapsed >= 0) {
        char timing[96];
        std::snprintf(timing, sizeof(timing), "WORKER WAKE %ld MS - TARGET 25000 MS", elapsed);
        canvas.text(90, 825, timing, 4, Color::cyan);
    }
#endif
    canvas.text(90, 895, "CLOSE THIS TEST USING THE PS5 HOME MENU", 4, Color::white);
    canvas.text(90, 955, "NO FILE WRITES OR NETWORK SERVICES", 4, Color::cyan);
}
}
int main() {
    // The template keeps its registered title alive for shell-mediated closure.
    // Avoid a new unverified exit path in this firmware-dependent launch model.
#ifdef ATHAN_DELAYED
    pthread_t worker{};
    if (scePthreadCreate(&worker, nullptr, delayed_audio, nullptr, "athan-tone") != 0) {
        phase.store(Phase::failed);
    } else {
        (void)scePthreadDetach(worker);
    }
#endif
    ps5::demo::run_frames(draw, "Athan native audio probe ready");
}
