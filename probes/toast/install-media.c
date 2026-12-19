/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <errno.h>
#include <stdbool.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#ifndef ADHAN_WEB_SHORTCUT
#include "../common/toast.h"
#endif

#ifndef ADHAN_HOME
#define ADHAN_HOME "/data/homebrew"
#endif

#ifdef ADHAN_WEB_SHORTCUT
#include <dlfcn.h>
#define TITLE "ADHN97943"
#define FILES(X) \
    X(icon, "sce_sys/", "icon0.png") \
    X(metadata, "sce_sys/", "param.json")
#else
#define TITLE "PPSA97943"
#define FILES(X) \
    X(launcher, "", "eboot.bin") \
    X(service, "", "athan-service.elf") \
    X(catalog, "", "cities.tsv") \
    X(runtime, "sce_module/", "libc.prx") \
    X(icon, "sce_sys/", "icon0.png") \
    X(metadata, "sce_sys/", "param.json")
#endif
#define DECLARE(symbol, directory, file) \
    extern const unsigned char symbol##_start[], symbol##_end[];
FILES(DECLARE)

static const struct {
    const char *path;
    const unsigned char *start, *end;
} files[] = {
#define ENTRY(symbol, directory, file) { directory file, symbol##_start, symbol##_end },
    FILES(ENTRY)
};

static int same_file(int base, size_t index, const char *path) {
    int fd = openat(base, path, O_RDONLY | O_NOFOLLOW | O_NONBLOCK);
    if (fd < 0)
        return 0;
    struct stat info;
    size_t size = (size_t)((uintptr_t)files[index].end - (uintptr_t)files[index].start);
    int matches = fstat(fd, &info) == 0 && S_ISREG(info.st_mode) && (off_t)size == info.st_size;
    unsigned char buffer[8192];
    for (size_t offset = 0; matches && offset < size;) {
        size_t wanted = size - offset < sizeof(buffer) ? size - offset : sizeof(buffer);
        ssize_t count = read(fd, buffer, wanted);
        if (count < 0 && errno == EINTR)
            continue;
        matches = count > 0 && memcmp(buffer, files[index].start + offset, (size_t)count) == 0;
        if (matches)
            offset += (size_t)count;
    }
    close(fd);
    return matches;
}

static int write_file(int base, size_t index) {
    const char *path = files[index].path;
    const bool metadata = strcmp(path, "sce_sys/param.json") == 0;
    const char *target = metadata ? "sce_sys/.adhan-param.tmp" : path;
    int fd = openat(base, target, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0777);
    if (fd < 0)
        return -1;
    const unsigned char *data = files[index].start;
    size_t remaining = (size_t)((uintptr_t)files[index].end - (uintptr_t)data);
    while (remaining > 0) {
        ssize_t count = write(fd, data, remaining);
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0)
            break;
        data += count;
        remaining -= (size_t)count;
    }
    int ok = remaining == 0 && fchmod(fd, 0777) == 0 && fsync(fd) == 0;
    if (close(fd) != 0)
        ok = 0;
    if (ok && same_file(base, index, target) &&
        (!metadata || renameat(base, target, base, path) == 0))
        return 0;
    (void)unlinkat(base, target, 0);
    return -1;
}

static int install_title(void) {
    int home = open(ADHAN_HOME, O_RDONLY | O_DIRECTORY | O_NOFOLLOW);
    if (home < 0)
        return -1;
    int created = mkdirat(home, TITLE, 0777) == 0;
    if (!created && errno != EEXIST) {
        close(home);
        return -1;
    }
    int base = openat(home, TITLE, O_RDONLY | O_DIRECTORY | O_NOFOLLOW);
    if (base < 0) {
        if (created)
            (void)unlinkat(home, TITLE, AT_REMOVEDIR);
        close(home);
        return -1;
    }
    const size_t count = sizeof(files) / sizeof(files[0]);
    int result = 0;
    if (!created) {
        for (size_t i = 0; i < count; ++i)
            if (!same_file(base, i, files[i].path))
                result = -2;
    } else {
        bool system = fchmod(base, 0777) == 0 && mkdirat(base, "sce_sys", 0777) == 0;
        bool ready = system && fchmodat(base, "sce_sys", 0777, 0) == 0;
#ifndef ADHAN_WEB_SHORTCUT
        bool module = ready && mkdirat(base, "sce_module", 0777) == 0;
        ready = module && fchmodat(base, "sce_module", 0777, 0) == 0;
#endif
        size_t written = 0;
        if (ready) {
            while (written < count && write_file(base, written) == 0)
                ++written;
        }
        if (written != count) {
            while (written > 0)
                (void)unlinkat(base, files[--written].path, 0);
#ifndef ADHAN_WEB_SHORTCUT
            if (module)
                (void)unlinkat(base, "sce_module", AT_REMOVEDIR);
#endif
            if (system)
                (void)unlinkat(base, "sce_sys", AT_REMOVEDIR);
            (void)unlinkat(home, TITLE, AT_REMOVEDIR);
            result = -1;
        }
    }
    close(base);
    close(home);
    return result == 0 && !created ? 1 : result;
}

int main(void) {
#ifdef ADHAN_WEB_SHORTCUT
    static const char entered[] = "ADHAN_SHORTCUT_STAGE main\n";
    (void)write(STDOUT_FILENO, entered, sizeof(entered) - 1);
    int (*initialize)(void) = dlsym(RTLD_DEFAULT, "sceAppInstUtilInitialize");
    int (*register_title)(const char *, const char *, void *) =
        dlsym(RTLD_DEFAULT, "sceAppInstUtilAppInstallTitleDir");
    int result = -4;
    if (initialize && register_title) {
        static const char resolved[] = "ADHAN_SHORTCUT_STAGE resolved\n";
        (void)write(STDOUT_FILENO, resolved, sizeof(resolved) - 1);
        result = initialize();
        if (result == 0) {
            static const char initialized[] = "ADHAN_SHORTCUT_STAGE initialized\n";
            (void)write(STDOUT_FILENO, initialized, sizeof(initialized) - 1);
            result = install_title();
            if (result >= 0) {
                static const char registering[] = "ADHAN_SHORTCUT_STAGE registering\n";
                (void)write(STDOUT_FILENO, registering, sizeof(registering) - 1);
                result = register_title(TITLE, ADHAN_HOME "/", NULL);
            }
        }
    }
    printf("ADHAN_SHORTCUT result=%d\n", result);
    return result != 0;
#else
    int result = install_title();
    const char *label = result == 0 ? "Adhan files are ready. Check Media." :
        result == 1 ? "Adhan files are already present. Check Media." :
        result == -2 ? "Adhan setup stopped: title folder already in use." :
        "Adhan setup failed. Check the installer result.";
    printf("ADHAN_INSTALL result=%d\n", result);
    fflush(stdout);
    (void)send_toast(label, "", 7);
    return result < 0 ? 1 : 0;
#endif
}
