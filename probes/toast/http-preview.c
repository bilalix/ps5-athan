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
enum { PORT = ATHAN_HTTP_PORT, LIFETIME_MS = 180000, REQUEST_MS = 2000, MAX_FAILURES = 5 };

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

static long long milliseconds(void) {
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return -1;
    return (long long)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

static bool readable(int fd, long long deadline) {
    struct pollfd socket_poll = {.fd = fd, .events = POLLIN};
    long long now = milliseconds();
    return now >= 0 && now < deadline &&
        poll(&socket_poll, 1, (int)(deadline - now)) > 0 && (socket_poll.revents & POLLIN);
}

static void reply(int fd, const char *status, const char *type, const char *body) {
    char response[2048];
    int length = snprintf(response, sizeof(response),
        "HTTP/1.1 %s\r\nContent-Type: %s; charset=utf-8\r\nContent-Length: %zu\r\n"
        "Cache-Control: no-store\r\nConnection: close\r\nX-Content-Type-Options: nosniff\r\n"
        "Content-Security-Policy: default-src 'none'; script-src 'unsafe-inline'; "
        "style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'\r\n\r\n%s",
        status, type, strlen(body), body);
    if (length > 0 && (size_t)length < sizeof(response))
        (void)send(fd, response, (size_t)length, MSG_DONTWAIT | MSG_NOSIGNAL);
}

static bool read_headers(int fd, char request[4096], long long deadline) {
    size_t used = 0;
    while (used < 4095 && readable(fd, deadline)) {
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

static bool header_is(const char *headers, const char *name, const char *expected) {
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
            if (found || (size_t)(end - value) != strlen(expected) ||
                memcmp(value, expected, (size_t)(end - value)) != 0)
                return false;
            found = true;
        }
        line = end + 2;
    }
    return found;
}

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
#ifndef ATHAN_HTTP_PORT_FALLBACK
    } else if (local.sin_addr.s_addr == htonl(INADDR_LOOPBACK) &&
               strcmp(request, "GET /athan-launcher/status HTTP/1.1") == 0) {
        struct sockaddr_in peer = {0};
        socklen_t peer_length = sizeof(peer);
        if (getpeername(fd, (struct sockaddr *)&peer, &peer_length) == 0 &&
            peer.sin_addr.s_addr == htonl(INADDR_LOOPBACK)) {
            char status[80];
            snprintf(status, sizeof(status), "ATHAN_MEDIA_SERVICE_V1 pid=%ld\n", (long)getpid());
            reply(fd, "200 OK", "text/plain", status);
        }
#endif
    } else if (strcmp(request, "GET / HTTP/1.1") == 0) {
        reply(fd, "200 OK", "text/html", page);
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
    long long start = milliseconds();
    if (start < 0 || send_toast(label, "", 5) != 0) {
        close(listener);
        puts("ATHAN_HTTP ERROR startup");
        return 1;
    }
    printf("ATHAN_HTTP READY pid=%ld port=%d duration=180\n", (long)getpid(), (int)ntohs(address.sin_port));
    fflush(stdout);
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    long long end = start + LIFETIME_MS;
    int failures = 0;
    while (failures < MAX_FAILURES && readable(listener, end)) {
        int client = accept(listener, NULL, NULL);
        if (client < 0)
            break;
        bool consumed = handle_client(client, code, end, &failures);
        close(client);
        if (consumed)
            break;
    }
    close(listener);
    return 0;
}
