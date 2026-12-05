/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef ADHAN_STORAGE_PATH
#define ADHAN_STORAGE_PATH "/data/adhan-storage-probe-01"
#endif

static const char current[] =
    "{\"revision\":2,\"timezone\":\"Europe/London\",\"times\":"
    "[\"06:15\",\"12:30\",\"15:15\",\"17:00\",\"18:30\"]}\n";

static const char *verify_settings(int dir) {
    struct stat info;
    if (fstat(dir, &info) != 0 || (info.st_mode & 0777) != 0700)
        return "directory_mode";
    int fd = openat(dir, "settings.json", O_RDONLY | O_NONBLOCK | O_NOFOLLOW);
    if (fd < 0)
        return "open_settings";
    char bytes[sizeof(current)];
    size_t used = 0;
    const char *error = NULL;
    if (fstat(fd, &info) != 0 || !S_ISREG(info.st_mode) ||
        (info.st_mode & 0777) != 0600 || info.st_size != (off_t)(sizeof(current) - 1)) {
        error = "settings_mode_or_size";
    }
    while (!error && used < sizeof(bytes)) {
        ssize_t count = read(fd, bytes + used, sizeof(bytes) - used);
        if (count < 0 && errno == EINTR)
            continue;
        if (count < 0)
            error = "read_settings";
        if (count <= 0)
            break;
        used += (size_t)count;
    }
    if (close(fd) != 0 && !error)
        error = "close_settings";
    if (!error && (used != sizeof(current) - 1 || memcmp(bytes, current, used) != 0))
        error = "wrong_settings";
    return error;
}

#ifndef ADHAN_STORAGE_READ
static const char *write_file(int dir, const char *path, const char *data, size_t size) {
    int fd = openat(dir, path, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
    if (fd < 0)
        return "create_file";
    const char *error = NULL;
    while (size > 0) {
        ssize_t count = write(fd, data, size);
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0) {
            error = "write_file";
            break;
        }
        data += count;
        size -= (size_t)count;
    }
    if (!error && fsync(fd) != 0)
        error = "sync_file";
    if (close(fd) != 0 && !error)
        error = "close_file";
    return error;
}

static const char *replace_settings(int dir) {
    static const char initial[] = "{\"revision\":1}\n";
    const char *error = write_file(dir, "settings.json", initial, sizeof(initial) - 1);
    if (error)
        return error;
    error = write_file(dir, "settings.tmp", current, sizeof(current) - 1);
    if (error)
        return error;
    if (renameat(dir, "settings.tmp", dir, "settings.json") != 0)
        return "rename_settings";
    if (fsync(dir) != 0)
        return "sync_directory";
    return NULL;
}
#endif

int main(void) {
    const char *error = NULL;
#ifdef ADHAN_STORAGE_READ
    const char *mode = "read";
#else
    const char *mode = "write";
    if (mkdir(ADHAN_STORAGE_PATH, 0700) != 0)
        error = errno == EEXIST ? "path_exists" : "mkdir";
#endif
    int dir = -1;
    if (!error) {
        dir = open(ADHAN_STORAGE_PATH, O_RDONLY | O_DIRECTORY | O_NOFOLLOW);
        if (dir < 0)
            error = "open_directory";
    }
#ifndef ADHAN_STORAGE_READ
    if (!error)
        error = replace_settings(dir);
#endif
    if (!error)
        error = verify_settings(dir);
    if (dir >= 0 && close(dir) != 0 && !error)
        error = "close_directory";
    if (error)
        printf("ADHAN_STORAGE %s error=%s\n", mode, error);
    else
        printf("ADHAN_STORAGE %s ok revision=2\n", mode);
    return error != NULL;
}
