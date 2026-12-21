/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "http.h"
#include "../location/city_search.h"
#include "../platform/ps5/notifications.h"
#include "../prayer/calculator.h"
#include "browser-cities.h"
#include "adhan-page.h"
#include <arpa/inet.h>
#include <errno.h>
#include <limits.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <unistd.h>

enum { REQUEST_MS = 2000 };
static long long last_test = -3000;

long long milliseconds(void) {
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return -1;
    return (long long)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

bool socket_ready(int fd, short events, long long deadline) {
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

static void reply_settings(int fd, const struct settings *settings) {
    char body[1200];
    long long remaining = -1;
    char next_json[100] = "null";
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
    } else if (strcmp(request, "GET /api/v1/cities HTTP/1.1") == 0) {
        char query[513], result[9*512+1];
        if (!catalog_ready())
            reply(fd, "503 Unavailable", "text/plain", "City database unavailable");
        else if (header_value(headers, "X-City-ID", query, sizeof(query))) {
            const char *row = catalog_find(query);
            reply(fd, row ? "200 OK" : "404 Not Found", "text/plain", row ? row : "");
        } else if (header_value(headers, "X-City-Search", query, sizeof(query)) &&
                   catalog_search(query, result))
            reply(fd, "200 OK", "text/plain", result);
        else
            reply(fd, "400 Bad Request", "text/plain", "Invalid search");
    } else if (strcmp(request, "GET /api/v1/browser HTTP/1.1") == 0) {
        static const char browser_json[] =
            "{\"authenticated\":true,\"pairing\":false,\"settingsWire\":true,\"scheduling\":true,\"preview\":true"
            ",\"persistentService\":true,\"citySearch\":true"
            ",\"cities\":" ADHAN_CITY_JSON "}";
        reply(fd, "200 OK", "application/json", browser_json);
    } else if (strcmp(request, "GET /api/v1/status HTTP/1.1") == 0) {
        char body[128];
        snprintf(body, sizeof(body), "{\"message\":\"%s\"}", scheduler_status);
        reply(fd, "200 OK", "application/json", body);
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
               || strcmp(request, "PUT /api/v1/preview HTTP/1.1") == 0
               ) {
        char wire[SETTINGS_MAX];
        struct settings candidate;
        if (!header_value(headers, "X-Adhan-Settings", wire, sizeof(wire)) ||
            !parse_settings(wire, &candidate, &active_settings) || !candidate.timezone[0] || candidate.revision == UINT_MAX - 1
            || !find_zone(candidate.timezone)
            ) {
            reply(fd, "400 Bad Request", "application/json", "{\"error\":\"Check the timezone and prayer times.\"}");
        } else if (candidate.revision != active_settings.revision) {
            reply(fd, "409 Conflict", "application/json", "{\"error\":\"Settings changed. Reload the page before saving.\"}");
        } else if (strcmp(request, "PUT /api/v1/preview HTTP/1.1") == 0) {
            reply_settings(fd, &candidate);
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
              "{\"message\":\"Adhan stopped.\"}");
        return true;
    } else {
        reply(fd, "404 Not Found", "application/json", "{\"error\":\"Page unavailable.\"}");
    }
    return false;
}

bool handle_client(int fd) {
    char request[4096];
    long long deadline = milliseconds() + REQUEST_MS;
    if (!read_headers(fd, request, deadline))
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
        reply(fd, "403 Forbidden", "text/plain", "Open Adhan by its PS5 address.");
    } else if (local.sin_addr.s_addr == htonl(INADDR_LOOPBACK) &&
               strcmp(request, "GET /athan-launcher/status HTTP/1.1") == 0) {
        struct sockaddr_in peer = {0};
        socklen_t peer_length = sizeof(peer);
        if (getpeername(fd, (struct sockaddr *)&peer, &peer_length) == 0 &&
            peer.sin_addr.s_addr == htonl(INADDR_LOOPBACK)) {
            char status[80];
            snprintf(status, sizeof(status),
                     "ATHAN_MEDIA_SERVICE_V3 pid=%ld\n",
                     (long)getpid());
            reply(fd, "200 OK", "text/plain", status);
        }
    } else if (strcmp(request, "GET / HTTP/1.1") == 0) {
        reply(fd, "200 OK", "text/html", page);
    } else {
        return settings_request(fd, request, headers, origin);
    }
    return false;
}
