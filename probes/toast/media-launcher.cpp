/* SPDX-License-Identifier: GPL-3.0-or-later
 * Uses the pinned native template's self-update example as the reference
 * for the loopback loader protocol and SceNet socket layout.
 */
#include "demo_renderer.hpp"
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>

extern "C" {
int sceKernelOpen(const char *, int, unsigned int);
int sceKernelClose(int);
int64_t sceKernelRead(int, void *, size_t);
int sceNetSocket(const char *, int, int, int);
int sceNetSocketClose(int);
int sceNetConnect(int, const void *, uint32_t);
int sceNetSend(int, const void *, size_t, int);
int sceNetRecv(int, void *, size_t, int);
int sceNetSetsockopt(int, int, int, const void *, uint32_t);
int scePthreadCreate(pthread_t *, const pthread_attr_t *, void *(*)(void *), void *, const char *);
int scePthreadDetach(pthread_t);
#ifdef ADHAN_BROWSER_LAUNCHER
int sceUserServiceInitialize(void *);
int sceUserServiceTerminate();
int sceSystemServiceLaunchWebBrowser(const char *, void *);
#ifdef ADHAN_QUIET_LAUNCHER
int sceSystemServiceHideSplashScreen();
#endif
#ifdef ADHAN_MENU_OVERLAY
int sceSystemServiceLoadExec(const char *, const char **);
#endif
#endif
}

namespace {
enum class Result { starting, ready, existing, loader_error, file_error, transfer_error, no_ready };
std::atomic<Result> result{Result::starting};
std::atomic<long> service_pid{0};
#ifdef ADHAN_BROWSER_LAUNCHER
#ifndef ADHAN_QUIET_LAUNCHER
std::atomic<bool> frame_ready{false};
#endif
std::atomic<bool> browser_requested{false};
std::atomic<int> browser_result{0};
#endif
#ifdef ADHAN_SERVICE_LAUNCHER
constexpr int expected_duration = 0;
#else
constexpr int expected_duration = 180;
#endif

// The pinned template passes this SceNet address layout to its self-update loader.
struct NetAddress {
    uint8_t length, family;
    uint16_t port;
    uint32_t address;
    uint16_t virtual_port;
    uint8_t padding[6];
};
static_assert(sizeof(NetAddress) == 16);

int connect_loopback(unsigned port) {
    const NetAddress address = {sizeof(NetAddress), 2, static_cast<uint16_t>((port << 8) | (port >> 8)),
                                0x0100007f, 0, {}};
    const int timeout = 3000000;
    int socket = sceNetSocket("athan-launcher", 2, 1, 6);
    if (socket < 0)
        return -1;
    if (sceNetSetsockopt(socket, 0xffff, 0x1105, &timeout, sizeof(timeout)) < 0 ||
        sceNetSetsockopt(socket, 0xffff, 0x1106, &timeout, sizeof(timeout)) < 0 ||
        sceNetSetsockopt(socket, 0xffff, 0x1109, &timeout, sizeof(timeout)) < 0 ||
        sceNetConnect(socket, &address, sizeof(address)) < 0) {
        sceNetSocketClose(socket);
        return -1;
    }
    return socket;
}

bool send_all(int socket, const void *data, size_t size) {
    const auto *bytes = static_cast<const unsigned char *>(data);
    for (size_t offset = 0; offset < size;) {
        int moved = sceNetSend(socket, bytes + offset, size - offset, 0);
        if (moved <= 0)
            return false;
        offset += static_cast<size_t>(moved);
    }
    return true;
}

bool find_service() {
    int socket = connect_loopback(18080);
    if (socket < 0)
        return false;
    constexpr char query[] = "GET /athan-launcher/status HTTP/1.1\r\n"
                             "Host: 127.0.0.1:18080\r\nConnection: close\r\n\r\n";
    char reply[768]{};
    size_t used = 0;
    if (send_all(socket, query, sizeof(query) - 1)) {
        for (int read = 0; read < 8 && used < sizeof(reply) - 1; ++read) {
            int count = sceNetRecv(socket, reply + used, sizeof(reply) - used - 1, 0);
            if (count <= 0)
                break;
            used += static_cast<size_t>(count);
        }
    }
    sceNetSocketClose(socket);
    const char *body = std::strstr(reply, "\r\n\r\n");
    long pid = 0;
    int consumed = 0;
    if (std::strncmp(reply, "HTTP/1.1 200 OK\r\n", 17) != 0 || !body ||
        std::sscanf(body + 4,
#ifdef ADHAN_SERVICE_LAUNCHER
                    "ATHAN_MEDIA_SERVICE_V3 pid=%ld%n",
#elif defined(ADHAN_SCHEDULE_LAUNCHER)
                    "ATHAN_MEDIA_SERVICE_V2 pid=%ld%n",
#else
                    "ATHAN_MEDIA_SERVICE_V1 pid=%ld%n",
#endif
                    &pid, &consumed) != 1 ||
        pid <= 1 || std::strcmp(body + 4 + consumed, "\n") != 0)
        return false;
    service_pid.store(pid);
    return true;
}

Result transfer_service(int program, int socket) {
    unsigned char buffer[8192];
    size_t sent = 0;
    constexpr size_t max_size = 512 * 1024;
    for (;;) {
        const auto count = sceKernelRead(program, buffer, sizeof(buffer));
        if (count == 0)
            break;
        if (count < 0 || static_cast<size_t>(count) > max_size - sent)
            return Result::transfer_error;
        if (!send_all(socket, buffer, static_cast<size_t>(count)))
            return Result::transfer_error;
        sent += static_cast<size_t>(count);
    }
    if (sent == 0)
        return Result::file_error;
    char reply[160]{};
    size_t used = 0;
    while (used < sizeof(reply) - 1) {
        int count = sceNetRecv(socket, reply + used, sizeof(reply) - used - 1, 0);
        if (count <= 0)
            break;
        used += static_cast<size_t>(count);
        if (std::strchr(reply, '\n'))
            break;
    }
    long pid = 0;
    int port = 0, duration = 0;
    if (std::sscanf(reply, "ATHAN_HTTP READY pid=%ld port=%d duration=%d", &pid, &port, &duration) == 3
        && pid > 1 && port == 18080 && duration == expected_duration) {
        service_pid.store(pid);
        return Result::ready;
    }
    return Result::no_ready;
}

void show_result(Result outcome) {
    result.store(outcome);
#ifdef ADHAN_BROWSER_LAUNCHER
    if (outcome != Result::ready && outcome != Result::existing)
        return;
#ifndef ADHAN_QUIET_LAUNCHER
    // Wait briefly for the launcher to present before asking the shell to open the browser.
    for (int i = 0; i < 40 && !frame_ready.load(); ++i) {
        const timespec pause{0, 100000000};
        (void)nanosleep(&pause, nullptr);
    }
#endif
    const int initialized = sceUserServiceInitialize(nullptr);
    const int rc = sceSystemServiceLaunchWebBrowser("http://127.0.0.1:18080/", nullptr);
    browser_result.store(rc);
    browser_requested.store(true);
    if (initialized == 0)
        (void)sceUserServiceTerminate();
#endif
}

void *launch_service(void *) {
    if (find_service()) {
        show_result(Result::existing);
        return nullptr;
    }
    int file = sceKernelOpen("/app0/athan-service.elf", O_RDONLY, 0);
    if (file < 0) {
        result.store(Result::file_error);
        return nullptr;
    }
    int socket = connect_loopback(9021);
    Result outcome = socket >= 0 ? transfer_service(file, socket) : Result::loader_error;
    if (socket >= 0)
        sceNetSocketClose(socket);
    sceKernelClose(file);
    if (outcome == Result::no_ready && find_service())
        outcome = Result::existing;
    show_result(outcome);
    return nullptr;
}

void draw(ps5::demo::Canvas &canvas) noexcept {
    using ps5::demo::Color;
    canvas.clear(Color::background);
#if defined(ADHAN_BROWSER_LAUNCHER) && !defined(ADHAN_QUIET_LAUNCHER)
    static unsigned initial_frames = 0;
    if (initial_frames < 3 && ++initial_frames == 3)
        frame_ready.store(true);
#endif
#ifdef ADHAN_SERVICE_LAUNCHER
    canvas.text(90, 65, "ADHAN", 8, Color::white);
#elif defined(ADHAN_SCHEDULE_LAUNCHER)
    canvas.text(90, 65, "ADHAN REMINDER TEST", 7, Color::white);
#else
    canvas.text(90, 65, "PS5 ATHAN LAUNCH PROBE", 7, Color::white);
#endif
    const Result current = result.load();
    switch (current) {
    case Result::starting: canvas.text(90, 190, "STARTING TEST SERVICE", 4, Color::cyan); break;
    case Result::ready:
    case Result::existing: {
        char message[80];
        std::snprintf(message, sizeof(message), "%s  PID %ld",
                      current == Result::existing ? "SERVICE ALREADY RUNNING" : "SERVICE READY",
                      service_pid.load());
        canvas.text(90, 190, message, 4, Color::cyan);
        canvas.text(90, 270, "OPEN HTTP://<PS5 ADDRESS>:18080", 4, Color::white);
#if defined(ADHAN_BROWSER_LAUNCHER)
        if (!browser_requested.load()) {
            canvas.text(90, 345, "OPENING PS5 SETTINGS PAGE", 4, Color::white);
        } else if (browser_result.load() != 0) {
            char error[80];
            std::snprintf(error, sizeof(error), "PS5 BROWSER ERROR %08X",
                          static_cast<unsigned>(browser_result.load()));
            canvas.text(90, 345, error, 4, Color::white);
        }
#elif defined(ADHAN_SCHEDULE_LAUNCHER) || defined(ADHAN_SERVICE_LAUNCHER)
        canvas.text(90, 345, "SET PRAYER TIMES IN YOUR BROWSER", 4, Color::white);
#else
        canvas.text(90, 345, "USE THE ORIGINAL TV CODE", 4, Color::white);
#endif
        break;
    }
    case Result::loader_error: canvas.text(90, 190, "COULD NOT REACH ELF LOADER", 4, Color::white); break;
    case Result::file_error: canvas.text(90, 190, "SERVICE FILE COULD NOT BE READ", 4, Color::white); break;
    case Result::transfer_error: canvas.text(90, 190, "SERVICE TRANSFER FAILED", 4, Color::white); break;
    case Result::no_ready: canvas.text(90, 190, "NO READY REPLY - PORT MAY BE BUSY", 4, Color::white); break;
    }
}
}

int main() {
#ifdef ADHAN_QUIET_LAUNCHER
    (void)sceSystemServiceHideSplashScreen();
    (void)launch_service(nullptr);
    if (browser_requested.load() && browser_result.load() == 0) {
#ifdef ADHAN_MENU_OVERLAY
        // Give the shell time to take focus before ending this launcher.
        const timespec handoff{0, 750000000};
        (void)nanosleep(&handoff, nullptr);
        (void)sceSystemServiceLoadExec("exit", nullptr);
#endif
        // Keep the title available for normal PS5 menu closure, with no video surface.
        for (;;) {
            const timespec pause{60, 0};
            (void)nanosleep(&pause, nullptr);
        }
    }
#else
    pthread_t worker{};
    if (scePthreadCreate(&worker, nullptr, launch_service, nullptr, "athan-launch") != 0)
        result.store(Result::loader_error);
    else
        (void)scePthreadDetach(worker);
#endif
    ps5::demo::run_frames(draw, "PS5 Athan launch probe");
}
