/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#ifdef ATHAN_PS5
#include <sys/sysctl.h>
#endif
#include <unistd.h>
#include "../common/toast.h"

#ifndef ATHAN_HTTP_PORT
#define ATHAN_HTTP_PORT 8080
#define ATHAN_HTTP_PORT_FALLBACK 18080
#endif
#ifdef ADHAN_LONG_RUNNING
#define ADHAN_DURATION_SECONDS 0
#else
#define ADHAN_DURATION_SECONDS 180
#endif
enum { PORT = ATHAN_HTTP_PORT, REQUEST_MS = 2000, MAX_FAILURES = 5 };

#ifdef ADHAN_SETTINGS_PREVIEW
#include "settings-store.h"
#include "adhan-page.h"
static int settings_dir;
static struct settings active_settings;
static long long last_test = -3000;
#ifdef ADHAN_NATIVE_SCHEDULER
#include "prayer-scheduler.h"
static struct reminder_ledger ledger;
static const char *scheduler_status = "Waiting for a reminder.";
#endif
#else
static const char page[] =
    "<!doctype html><html lang=en><meta charset=utf-8>"
    "<meta name=viewport content='width=device-width,initial-scale=1'>"
    "<title>PS5 Athan notification test</title>"
    "<style>body{background:#f3f5f0;color:#18312b;font:1rem system-ui;margin:8vh auto;"
    "max-width:30rem;padding:1rem}form{background:white;padding:1.25rem;border-radius:1rem}"
    "input,button{display:block;margin:.5rem 0 1rem;font:inherit;padding:.55rem}"
    "button{background:#245743;color:white;border:0;border-radius:.4rem}</style>"
    "<h1>Test a PS5 notification</h1>"
    "<form><label for=code>One-time code shown on your TV</label>"
    "<input id=code required maxlength=8 pattern='[A-Fa-f0-9]{8}' autocomplete=off "
    "autocapitalize=off spellcheck=false>"
    "<button>Test notification</button><p role=status id=result></p></form>"
    "<script>document.querySelector('form').onsubmit=async e=>{e.preventDefault();"
    "const button=e.submitter;button.disabled=true;const code=document.querySelector('#code');"
    "const result=document.querySelector('#result');try{const reply=await fetch('/api/v1/test/notification',"
    "{method:'POST',headers:{'X-Athan-Code':code.value.toLowerCase()}});"
    "result.textContent=await reply.text();if(reply.ok)code.value='';else button.disabled=false;}"
    "catch{result.textContent='The test preview is unavailable.';button.disabled=false;}};</script></html>";
#endif

static long long milliseconds(void) {
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return -1;
    return (long long)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

static bool socket_ready(int fd, short events, long long deadline) {
    struct pollfd socket_poll = {.fd = fd, .events = events};
    long long now = milliseconds();
    return now >= 0 && now < deadline &&
        poll(&socket_poll, 1, (int)(deadline - now)) > 0 && (socket_poll.revents & events);
}

static bool reply_bytes(int fd, const char *data, size_t size, long long deadline) {
    while (size > 0 && socket_ready(fd, POLLOUT, deadline)) {
        ssize_t sent = send(fd, data, size, MSG_DONTWAIT | MSG_NOSIGNAL);
        if (sent <= 0)
            return false;
        data += sent;
        size -= (size_t)sent;
    }
    return size == 0;
}

static void reply(int fd, const char *status, const char *type, const char *body) {
    char response[512];
    int length = snprintf(response, sizeof(response),
        "HTTP/1.1 %s\r\nContent-Type: %s; charset=utf-8\r\nContent-Length: %zu\r\n"
        "Cache-Control: no-store\r\nConnection: close\r\nX-Content-Type-Options: nosniff\r\n"
        "Content-Security-Policy: default-src 'none'; script-src 'unsafe-inline'; "
        "style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'\r\n\r\n",
        status, type, strlen(body));
    long long deadline = milliseconds() + REQUEST_MS;
    if (length > 0 && (size_t)length < sizeof(response) &&
        reply_bytes(fd, response, (size_t)length, deadline))
        (void)reply_bytes(fd, body, strlen(body), deadline);
}

static bool read_headers(int fd, char request[4096], long long deadline) {
    size_t used = 0;
    while (used < 4095 && socket_ready(fd, POLLIN, deadline)) {
        ssize_t count = recv(fd, request + used, 4095 - used, MSG_DONTWAIT);
        if (count <= 0 || memchr(request + used, '\0', (size_t)count))
            return false;
        used += (size_t)count;
        request[used] = '\0';
        if (strstr(request, "\r\n\r\n"))
            return true;
    }
    return false;
}

static bool header_value(const char *headers, const char *name, char *out, size_t capacity) {
    bool found = false;
    size_t name_length = strlen(name);
    for (const char *line = headers; *line != '\r';) {
        const char *end = strstr(line, "\r\n");
        if (!end)
            return false;
        if ((size_t)(end - line) > name_length && line[name_length] == ':' &&
            strncasecmp(line, name, name_length) == 0) {
            const char *value = line + name_length + 1;
            while (value < end && (*value == ' ' || *value == '\t'))
                value++;
            size_t length = (size_t)(end - value);
            if (found || length >= capacity)
                return false;
            memcpy(out, value, length);
            out[length] = '\0';
            found = true;
        }
        line = end + 2;
    }
    return found;
}

static bool header_is(const char *headers, const char *name, const char *expected) {
    char actual[64];
    return header_value(headers, name, actual, sizeof(actual)) && strcmp(actual, expected) == 0;
}

#ifdef ADHAN_SETTINGS_PREVIEW
#ifdef ADHAN_NATIVE_SCHEDULER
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
#endif

static void reply_settings(int fd, const struct settings *settings) {
    char body[1200];
    long long remaining = -1;
    char next_json[100] = "null";
#ifdef ADHAN_NATIVE_SCHEDULER
    long long now = time(NULL);
    const struct prayer_zone *zone = find_zone(settings->timezone);
    long long next;
    if (zone && scheduler_clock_ok(now)) {
        int prayer = next_reminder(&ledger, settings, zone, now, &next);
        if (prayer >= 0) {
            remaining = next - now;
            char local_text[40];
            time_t local = (time_t)(next + offset_at(zone, next));
            struct tm *parts = gmtime(&local);
            if (parts && strftime(local_text, sizeof(local_text), "%a %d %b at %H:%M", parts))
                snprintf(next_json, sizeof(next_json), "\"%s · %s\"", prayer_names[prayer], local_text);
        }
    }
#endif
    int used = snprintf(body, sizeof(body), "{\"timezone\":\"%s\",\"revision\":%u,\"next\":%s,\"nextSeconds\":%lld,\"prayers\":{",
                        settings->timezone, settings->revision, next_json, remaining);
    for (size_t i = 0; i < PRAYERS; ++i) {
        int length = snprintf(body + used, sizeof(body) - (size_t)used,
            "%s\"%s\":{\"enabled\":%s,\"time\":\"%s\"}", i ? "," : "", prayer_names[i],
            settings->enabled & (1U << i) ? "true" : "false", settings->times[i]);
        if (length < 0 || (size_t)length >= sizeof(body) - (size_t)used - 2)
            return;
        used += length;
    }
    body[used++] = '}';
#ifdef ADHAN_NATIVE_SCHEDULER
    if (settings->automatic) {
        int length = snprintf(body + used, sizeof(body) - (size_t)used,
            ",\"mode\":\"automatic\",\"calculation\":{\"city\":\"%s\",\"latitude\":%.8f,"
            "\"longitude\":%.8f,\"method\":\"%s\",\"asr\":%u,\"high_latitude\":\"%s\"},\"today\":{",
            settings->city, settings->latitude, settings->longitude,
            calculation_methods[settings->method], settings->asr,
            settings->angle_adjustment ? "angle" : "none");
        if (length < 0 || (size_t)length >= sizeof(body) - (size_t)used)
            return;
        used += length;
        long long times[PRAYERS] = {0};
        if (zone && scheduler_clock_ok(now))
            prayer_day(zone, (now + offset_at(zone, now)) / SECONDS_PER_DAY, settings, times);
        for (size_t i = 0; i < PRAYERS; ++i) {
            char text[16] = "null";
            if (times[i]) {
                int minutes = (int)((times[i] + offset_at(zone, times[i])) % SECONDS_PER_DAY) / 60;
                snprintf(text, sizeof(text), "\"%02d:%02d\"", minutes / 60, minutes % 60);
            }
            length = snprintf(body + used, sizeof(body) - (size_t)used, "%s\"%s\":%s",
                              i ? "," : "", prayer_names[i], text);
            if (length < 0 || (size_t)length >= sizeof(body) - (size_t)used - 2)
                return;
            used += length;
        }
        body[used++] = '}';
    }
#endif
    body[used++] = '}';
    body[used] = '\0';
    reply(fd, "200 OK", "application/json", body);
}

static void save_and_reply(int fd, const struct settings *candidate) {
    int saved = settings_save(settings_dir, candidate);
    if (saved >= 0)
        active_settings = *candidate;
    if (saved == 0)
        reply_settings(fd, &active_settings);
    else
        reply(fd, "503 Service Unavailable", "application/json",
              saved < 0 ? "{\"error\":\"Could not save. Previous settings are still active.\"}" :
              "{\"error\":\"Settings changed, but storage confirmation failed. Reload to check.\"}");
}

static bool settings_request(int fd, const char *request, const char *headers, const char *origin) {
    if (strcmp(request, "GET /api/v1/config HTTP/1.1") == 0) {
        reply_settings(fd, &active_settings);
#ifdef ADHAN_LONG_RUNNING
    } else if (strcmp(request, "GET /api/v1/cities HTTP/1.1") == 0) {
        char query[513], result[9*512+1];
        if (!catalog)
            reply(fd, "503 Unavailable", "text/plain", "City database unavailable");
        else if (header_value(headers, "X-City-ID", query, sizeof(query))) {
            const char *row = catalog_find(query);
            reply(fd, row ? "200 OK" : "404 Not Found", "text/plain", row ? row : "");
        } else if (header_value(headers, "X-City-Search", query, sizeof(query)) &&
                   catalog_search(query, result))
            reply(fd, "200 OK", "text/plain", result);
        else
            reply(fd, "400 Bad Request", "text/plain", "Invalid search");
#endif
    } else if (strcmp(request, "GET /api/v1/browser HTTP/1.1") == 0) {
#ifdef ADHAN_NATIVE_SCHEDULER
        static const char browser_json[] =
            "{\"authenticated\":true,\"pairing\":false,\"settingsWire\":true,\"scheduling\":true,\"preview\":true"
#ifdef ADHAN_LONG_RUNNING
            ",\"persistentService\":true,\"citySearch\":true"
#endif
            ",\"cities\":" ADHAN_CITY_JSON "}";
        reply(fd, "200 OK", "application/json", browser_json);
#else
        reply(fd, "200 OK", "application/json", "{\"authenticated\":true,\"pairing\":false,\"settingsWire\":true}");
#endif
#ifdef ADHAN_AUTO_PREVIEW
    } else if (strcmp(request, "GET /api/v1/reference HTTP/1.1") == 0) {
        const struct prayer_zone *zone = find_zone("Europe/London");
        const struct settings london = {.automatic = true, .latitude = 51.5074,
            .longitude = -0.1278, .asr = 1, .angle_adjustment = true};
        const long long dates[] = {20792, 20625};
        char body[160];
        size_t used = 0;
        if (!zone)
            return false;
        for (size_t i = 0; i < 2; ++i) {
            long long times[PRAYERS];
            prayer_day(zone, dates[i], &london, times);
            for (size_t j = 0; j < PRAYERS; ++j) {
                int minutes = (int)((times[j] + offset_at(zone, times[j])) % SECONDS_PER_DAY) / 60;
                int length = snprintf(body + used, sizeof(body) - used, "%02d:%02d%c",
                                      minutes / 60, minutes % 60, j == PRAYERS - 1 ? '\n' : ' ');
                if (length <= 0 || (size_t)length >= sizeof(body) - used)
                    return false;
                used += (size_t)length;
            }
        }
        reply(fd, "200 OK", "text/plain", body);
#endif
    } else if (strcmp(request, "GET /api/v1/status HTTP/1.1") == 0) {
#ifdef ADHAN_NATIVE_SCHEDULER
        char body[128];
        snprintf(body, sizeof(body), "{\"message\":\"%s\"}", scheduler_status);
        reply(fd, "200 OK", "application/json", body);
#else
        reply(fd, "200 OK", "application/json", "{\"message\":\"Automatic reminders are off in this settings test.\"}");
#endif
    } else if (!header_is(headers, "Origin", origin)) {
        reply(fd, "403 Forbidden", "application/json", "{\"error\":\"Open the page directly on the PS5 address.\"}");
    } else if (strcmp(request, "POST /api/v1/config/reset HTTP/1.1") == 0) {
        char revision[16];
        snprintf(revision, sizeof(revision), "%u", active_settings.revision);
        if (active_settings.revision >= UINT_MAX - 1)
            reply(fd, "400 Bad Request", "application/json", "{\"error\":\"Could not reset settings.\"}");
        else if (!header_is(headers, "X-Adhan-Revision", revision))
            reply(fd, "409 Conflict", "application/json", "{\"error\":\"Settings changed. Reload the page before saving.\"}");
        else {
            const struct settings blank = {.revision = active_settings.revision + 1};
            save_and_reply(fd, &blank);
        }
    } else if (strcmp(request, "PUT /api/v1/config HTTP/1.1") == 0
#ifdef ADHAN_NATIVE_SCHEDULER
               || strcmp(request, "PUT /api/v1/preview HTTP/1.1") == 0
#endif
               ) {
        char wire[SETTINGS_MAX];
        struct settings candidate;
        if (!header_value(headers, "X-Adhan-Settings", wire, sizeof(wire)) ||
            !parse_settings(wire, &candidate) || !candidate.timezone[0] || candidate.revision == UINT_MAX - 1
#ifdef ADHAN_NATIVE_SCHEDULER
            || !find_zone(candidate.timezone)
#endif
            ) {
            reply(fd, "400 Bad Request", "application/json", "{\"error\":\"Check the timezone and prayer times.\"}");
        } else if (candidate.revision != active_settings.revision) {
            reply(fd, "409 Conflict", "application/json", "{\"error\":\"Settings changed. Reload the page before saving.\"}");
#ifdef ADHAN_NATIVE_SCHEDULER
        } else if (strcmp(request, "PUT /api/v1/preview HTTP/1.1") == 0) {
            reply_settings(fd, &candidate);
#endif
        } else {
            candidate.revision++;
            save_and_reply(fd, &candidate);
        }
    } else if (strcmp(request, "POST /api/v1/test/notification HTTP/1.1") == 0) {
        long long now = milliseconds();
        if (now < 0 || now - last_test < 3000)
            reply(fd, "429 Too Many Requests", "application/json", "{\"error\":\"Wait a few seconds before testing again.\"}");
        else {
            last_test = now;
            const char *label = header_is(headers, "X-Adhan-Language", "ar")
                ? "الأذان: إشعار تجريبي" : "Adhan: Test notification";
            int rc = send_toast(label, "", 6);
            reply(fd, rc == 0 ? "200 OK" : "503 Service Unavailable", "application/json",
                  rc == 0 ? "{\"message\":\"Sent. Check your PS5 for a popup and blip.\"}" :
                  "{\"error\":\"The PS5 notification call failed.\"}");
        }
    } else if (strcmp(request, "POST /api/v1/service/stop HTTP/1.1") == 0) {
        reply(fd, "200 OK", "application/json",
#ifdef ADHAN_LONG_RUNNING
              "{\"message\":\"Adhan stopped.\"}");
#else
              "{\"message\":\"Settings test stopped.\"}");
#endif
        return true;
    } else {
        reply(fd, "404 Not Found", "application/json", "{\"error\":\"Page unavailable.\"}");
    }
    return false;
}
#endif

static bool handle_client(int fd, const char *code, long long end, int *failures) {
    char request[4096];
    long long deadline = milliseconds() + REQUEST_MS;
    if (!read_headers(fd, request, deadline < end ? deadline : end))
        return false;
    char *line_end = strstr(request, "\r\n");
    *line_end = '\0';
    const char *headers = line_end + 2;
    struct sockaddr_in local = {0};
    socklen_t length = sizeof(local);
    char address[INET_ADDRSTRLEN];
    char host[32];
    char origin[40];
    if (getsockname(fd, (struct sockaddr *)&local, &length) != 0 ||
        !inet_ntop(AF_INET, &local.sin_addr, address, sizeof(address)))
        return false;
    snprintf(host, sizeof(host), "%s:%d", address, (int)ntohs(local.sin_port));
    snprintf(origin, sizeof(origin), "http://%s", host);
    if (!header_is(headers, "Host", host)) {
        reply(fd, "403 Forbidden", "text/plain", "Open the preview by its PS5 address.");
#if !defined(ATHAN_HTTP_PORT_FALLBACK) && !defined(ADHAN_AUTO_PREVIEW) && (!defined(ADHAN_SETTINGS_PREVIEW) || defined(ADHAN_NATIVE_SCHEDULER))
    } else if (local.sin_addr.s_addr == htonl(INADDR_LOOPBACK) &&
               strcmp(request, "GET /athan-launcher/status HTTP/1.1") == 0) {
        struct sockaddr_in peer = {0};
        socklen_t peer_length = sizeof(peer);
        if (getpeername(fd, (struct sockaddr *)&peer, &peer_length) == 0 &&
            peer.sin_addr.s_addr == htonl(INADDR_LOOPBACK)) {
            char status[80];
            snprintf(status, sizeof(status),
#ifdef ADHAN_LONG_RUNNING
                     "ATHAN_MEDIA_SERVICE_V3 pid=%ld\n",
#elif defined(ADHAN_NATIVE_SCHEDULER)
                     "ATHAN_MEDIA_SERVICE_V2 pid=%ld\n",
#else
                     "ATHAN_MEDIA_SERVICE_V1 pid=%ld\n",
#endif
                     (long)getpid());
            reply(fd, "200 OK", "text/plain", status);
        }
#endif
    } else if (strcmp(request, "GET / HTTP/1.1") == 0) {
        reply(fd, "200 OK", "text/html", page);
#ifdef ADHAN_SETTINGS_PREVIEW
    } else {
        (void)code;
        (void)failures;
        return settings_request(fd, request, headers, origin);
#else
    } else if (strcmp(request, "POST /api/v1/test/notification HTTP/1.1") == 0 &&
               header_is(headers, "Origin", origin)) {
        if (!header_is(headers, "X-Athan-Code", code)) {
            ++*failures;
            reply(fd, "403 Forbidden", "text/plain", "Check the code shown on your TV.");
            return false;
        }
        int rc = send_toast("Athan HTTP test notification", "", 6);
        reply(fd, rc == 0 ? "200 OK" : "503 Service Unavailable", "text/plain",
              rc == 0 ? "Sent. Check your PS5 for a popup and blip." : "The PS5 notification call failed.");
        return true;
    } else {
        reply(fd, "404 Not Found", "text/plain", "Page unavailable.");
#endif
    }
    return false;
}

int main(void) {
    struct sockaddr_in address = {.sin_family = AF_INET, .sin_port = htons(PORT)};
#ifdef ATHAN_PS5
    address.sin_len = sizeof(address);
#endif
    int listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) {
        printf("ATHAN_HTTP ERROR socket errno=%d\n", errno);
        return 1;
    }
#ifdef ADHAN_SETTINGS_PREVIEW
    int reuse = 1;
    if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) != 0) {
        printf("ATHAN_HTTP ERROR socket errno=%d\n", errno);
        close(listener);
        return 1;
    }
#endif
    int bound = bind(listener, (struct sockaddr *)&address, sizeof(address));
#ifdef ATHAN_HTTP_PORT_FALLBACK
    if (bound != 0 && errno == EADDRINUSE) {
        address.sin_port = htons(ATHAN_HTTP_PORT_FALLBACK);
        bound = bind(listener, (struct sockaddr *)&address, sizeof(address));
    }
#endif
    if (bound != 0) {
        printf("ATHAN_HTTP ERROR bind errno=%d\n", errno);
        close(listener);
        return 1;
    }
    if (listen(listener, 4) != 0) {
        printf("ATHAN_HTTP ERROR listen errno=%d\n", errno);
        close(listener);
        return 1;
    }
#ifdef ADHAN_SETTINGS_PREVIEW
#ifdef ADHAN_LONG_RUNNING
    if (!load_catalog())
        puts("ADHAN city database unavailable, using built-in presets");
#endif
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
#ifdef ADHAN_NATIVE_SCHEDULER
    if (ledger_load(&ledger) != 0) {
        puts("ATHAN_HTTP ERROR storage");
        close(settings_dir);
        close(listener);
        return 1;
    }
#endif
    const char *code = NULL;
#ifdef ADHAN_LONG_RUNNING
    const char *label = "Adhan is running on port 18080";
#elif defined(ADHAN_AUTO_PREVIEW)
    const char *label = "Adhan automatic preview on port 18081";
#else
    const char *label = "Adhan settings ready on port 18080";
#endif
#else
    uint32_t random_code;
#ifdef ATHAN_PS5
    int random_mib[] = {CTL_KERN, KERN_ARND};
    size_t random_size = sizeof(random_code);
    if (sysctl(random_mib, 2, &random_code, &random_size, NULL, 0) != 0 ||
        random_size != sizeof(random_code)) {
        close(listener);
        puts("ATHAN_HTTP ERROR random");
        return 1;
    }
#else
    arc4random_buf(&random_code, sizeof(random_code));
#endif
    char code[9];
    char label[64];
    snprintf(code, sizeof(code), "%08x", (unsigned)random_code);
    snprintf(label, sizeof(label), "Athan HTTP test code: %s", code);
#endif
    long long start = milliseconds();
    if (start < 0 || send_toast(label, "", 5) != 0) {
        close(listener);
        puts("ATHAN_HTTP ERROR startup");
        return 1;
    }
    printf("ATHAN_HTTP READY pid=%ld port=%d duration=%d\n",
           (long)getpid(), (int)ntohs(address.sin_port), ADHAN_DURATION_SECONDS);
    fflush(stdout);
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
#ifdef ADHAN_LONG_RUNNING
    const long long end = LLONG_MAX;
#else
    const long long end = start + ADHAN_DURATION_SECONDS * 1000LL;
#endif
    int failures = 0;
    while (failures < MAX_FAILURES) {
#ifdef ADHAN_NATIVE_SCHEDULER
        long long now = milliseconds();
        if (now < 0 || now >= end)
            break;
        scheduler_tick();
        long long wake = now + 1000;
        if (!socket_ready(listener, POLLIN, wake < end ? wake : end))
            continue;
#else
        if (!socket_ready(listener, POLLIN, end))
            break;
#endif
        int client = accept(listener, NULL, NULL);
        if (client < 0)
            break;
        bool consumed = handle_client(client, code, end, &failures);
        close(client);
        if (consumed)
            break;
    }
    close(listener);
#ifdef ADHAN_SETTINGS_PREVIEW
    close(settings_dir);
#endif
    return 0;
}
