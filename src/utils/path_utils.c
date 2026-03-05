#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700

#include "path_utils.h"
#include "string_utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/stat.h>
#include <errno.h>
#include <limits.h>

#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#define mkdir(path, mode) _mkdir(path)
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#ifndef PATH_MAX
#define PATH_MAX MAX_PATH
#endif
#else
#include <unistd.h>
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif
#endif

char *path_join(const char *base, const char *path) {
    if (!base || !path) return NULL;

    size_t base_len = strlen(base);
    size_t path_len = strlen(path);

    bool has_sep = (base_len > 0 && (base[base_len - 1] == '/' || base[base_len - 1] == '\\'));

    size_t result_len = base_len + path_len + (has_sep ? 0 : 1) + 1;
    char *result = malloc(result_len);
    if (!result) return NULL;

    if (has_sep) {
        snprintf(result, result_len, "%s%s", base, path);
    } else {
        snprintf(result, result_len, "%s/%s", base, path);
    }

    return result;
}

char *path_dirname(const char *path) {
    if (!path) return NULL;

    char *dup = str_dup(path);
    if (!dup) return NULL;

    char *last_sep = strrchr(dup, '/');
    if (!last_sep) {
        last_sep = strrchr(dup, '\\');
    }

    if (last_sep) {
        *last_sep = '\0';
    } else {
        free(dup);
        return str_dup(".");
    }

    return dup;
}

char *path_absolute(const char *path) {
    if (!path) return NULL;

#ifdef _WIN32
    char abs[MAX_PATH];
    if (_fullpath(abs, path, MAX_PATH)) {
        return str_dup(abs);
    }
#else
    char abs[PATH_MAX];
    if (realpath(path, abs)) {
        return str_dup(abs);
    }
#endif

    return str_dup(path);
}

bool path_exists(const char *path) {
    if (!path) return false;

    struct stat st;
    return stat(path, &st) == 0;
}

bool path_is_dir(const char *path) {
    if (!path) return false;

    struct stat st;
    if (stat(path, &st) != 0) {
        return false;
    }

    return S_ISDIR(st.st_mode);
}

int path_mkdir_recursive(const char *path) {
    if (!path) return -1;

    char *dup = str_dup(path);
    if (!dup) return -1;

    char *p = dup;

    if (*p == '/') p++;
#ifdef _WIN32
    if (p[0] && p[1] == ':') p += 2;
    if (*p == '\\' || *p == '/') p++;
#endif

    for (; *p; p++) {
        if (*p == '/' || *p == '\\') {
            *p = '\0';

            if (!path_exists(dup)) {
                if (mkdir(dup, 0755) != 0 && errno != EEXIST) {
                    free(dup);
                    return -1;
                }
            }

            *p = '/';
        }
    }

    if (!path_exists(dup)) {
        if (mkdir(dup, 0755) != 0 && errno != EEXIST) {
            free(dup);
            return -1;
        }
    }

    free(dup);
    return 0;
}
