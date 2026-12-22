/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "http.h"
#include "../location/city_search.h"
#include "../platform/ps5/notifications.h"
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef ATHAN_HTTP_PORT
#define ATHAN_HTTP_PORT 18080
#endif

int settings_dir;
struct settings active_settings;
struct reminder_ledger ledger;
const char *scheduler_status = "Waiting for a reminder.";

static void scheduler_tick(void) {
    long long now = time(NULL);
    const struct prayer_zone *zone = find_zone(active_settings.timezone);
    if (!active_settings.enabled)
        return;
    if (!scheduler_clock_ok(now) || !zone) {
        scheduler_status = "Check the PS5 clock and saved timezone.";
        return;
    }
    struct reminder_ledger candidate = ledger;
    if (ledger.effective == 0 || ledger.revision != active_settings.revision) {
        candidate.revision = active_settings.revision;
        candidate.effective = now;
        if (ledger_save(settings_dir, &candidate) == 0) {
            ledger = candidate;
            scheduler_status = "Waiting for a reminder.";
        } else {
            scheduler_status = "Could not save the reminder record.";
        }
        return;
    }
    int prayer = claim_due(&candidate, &active_settings, zone, now);
    if (memcmp(ledger.claimed, candidate.claimed, sizeof(ledger.claimed)) == 0)
        return;
    if (ledger_save(settings_dir, &candidate) != 0) {
        scheduler_status = "Could not save the reminder record.";
        return;
    }
    ledger = candidate;
    if (prayer >= 0) {
        char message[80];
        snprintf(message, sizeof(message), "Adhan reminder: %s", prayer_names[prayer]);
        scheduler_status = send_toast(message, "", 8) == 0 ?
            "Scheduled reminder sent." : "The scheduled notification call failed.";
    }
}

/* A busy port is only a successful repeat if the local launcher handshake matches.
 * The bind is the single-instance gate, before any settings or claim writes. */
static bool adhan_running(struct sockaddr_in address) {
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return false;
    bool found = false;
    char request[160], reply[768] = {0};
    int length = snprintf(request, sizeof(request),
        "GET /athan-launcher/status HTTP/1.1\r\nHost: 127.0.0.1:%u\r\nConnection: close\r\n\r\n",
        (unsigned)ntohs(address.sin_port));
    long long now = milliseconds();
    if (now < 0 || length <= 0 || (size_t)length >= sizeof(request) ||
        fcntl(fd, F_SETFL, O_NONBLOCK) < 0)
        goto done;
    long long deadline = now + 3000;
    if (connect(fd, (struct sockaddr *)&address, sizeof(address)) < 0 && errno != EINPROGRESS)
        goto done;
    for (int sent = 0; sent < length;) {
        if (!socket_ready(fd, POLLOUT, deadline))
            goto done;
        ssize_t n = send(fd, request + sent, length - sent, MSG_NOSIGNAL);
        if (n <= 0)
            goto done;
        sent += (int)n;
    }
    for (size_t used = 0; used < sizeof(reply) - 1 && socket_ready(fd, POLLIN, deadline);) {
        ssize_t n = recv(fd, reply + used, sizeof(reply) - 1 - used, 0);
        if (n <= 0 || memchr(reply + used, 0, (size_t)n))
            break;
        used += (size_t)n;
        const char *body = strstr(reply, "\r\n\r\n");
        if (body && strchr(body + 4, '\n')) {
            int pid = 0, end = 0;
            found = strncmp(reply, "HTTP/1.1 200 OK\r\n", 17) == 0 &&
                sscanf(body + 4, "ATHAN_MEDIA_SERVICE_V3 pid=%9d%n", &pid, &end) == 1 &&
                pid > 1 && strcmp(body + 4 + end, "\n") == 0;
            break;
        }
    }
done:
    close(fd);
    return found;
}

int run_reminders(void) {
    struct sockaddr_in address = {.sin_family = AF_INET, .sin_port = htons(ATHAN_HTTP_PORT)};
#ifdef ATHAN_PS5
    address.sin_len = sizeof(address);
#else
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
#endif
    int listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) {
        printf("ATHAN_HTTP ERROR socket errno=%d\n", errno);
        return 1;
    }
    int reuse = 1;
    if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) != 0) {
        printf("ATHAN_HTTP ERROR socket errno=%d\n", errno);
        close(listener);
        return 1;
    }
    int bound = bind(listener, (struct sockaddr *)&address, sizeof(address));
    if (bound != 0) {
        int error = errno;
        close(listener);
        if (error == EADDRINUSE && adhan_running(address)) {
            puts("ATHAN_HTTP EXISTING");
            return 0;
        }
        printf("ATHAN_HTTP ERROR bind errno=%d\n", error);
        return 1;
    }
    if (listen(listener, 4) != 0) {
        printf("ATHAN_HTTP ERROR listen errno=%d\n", errno);
        close(listener);
        return 1;
    }
#ifndef ATHAN_PS5
    /* Host integration tests request an ephemeral loopback port. */
    socklen_t length = sizeof(address);
    if (getsockname(listener, (struct sockaddr *)&address, &length) != 0)
        return 1;
#endif
    if (!load_catalog())
        puts("ADHAN city database unavailable, using built-in presets");
    if (mkdir(ADHAN_SETTINGS_PATH, 0700) != 0 && errno != EEXIST) {
        puts("ATHAN_HTTP ERROR storage");
        close(listener);
        return 1;
    }
    settings_dir = open(ADHAN_SETTINGS_PATH, O_RDONLY | O_DIRECTORY | O_NOFOLLOW);
    struct stat identity;
    const char *storage_error = NULL;
    if (settings_dir < 0)
        storage_error = "storage_open";
    else if (fstat(settings_dir, &identity) != 0)
        storage_error = "storage_stat";
    else if ((identity.st_mode & 0777) != 0700)
        storage_error = "storage_mode";
    else if (settings_load(settings_dir, &active_settings) != 0)
        storage_error = "storage_load";
    if (storage_error) {
        printf("ATHAN_HTTP ERROR %s errno=%d\n", storage_error, errno);
        if (settings_dir >= 0)
            close(settings_dir);
        close(listener);
        return 1;
    }
    if (ledger_load(&ledger) != 0) {
        puts("ATHAN_HTTP ERROR storage");
        close(settings_dir);
        close(listener);
        return 1;
    }
    if (milliseconds() < 0) {
        close(settings_dir);
        close(listener);
        puts("ATHAN_HTTP ERROR startup");
        return 1;
    }
    printf("ATHAN_HTTP READY pid=%ld port=%d duration=0\n",
           (long)getpid(), (int)ntohs(address.sin_port));
    fflush(stdout);
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    for (;;) {
        long long now = milliseconds();
        if (now < 0)
            break;
        scheduler_tick();
        long long wake = now + 1000;
        if (!socket_ready(listener, POLLIN, wake))
            continue;
        int client = accept(listener, NULL, NULL);
        if (client < 0)
            break;
        bool consumed = handle_client(client);
        close(client);
        if (consumed)
            break;
    }
    close(listener);
    close(settings_dir);
    return 0;
}


#ifndef ADHAN_INSTALLER
int main(void) {
    return run_reminders();
}
#endif
