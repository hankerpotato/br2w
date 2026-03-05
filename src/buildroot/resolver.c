#include "resolver.h"
#include "../utils/logger.h"
#include "../utils/path_utils.h"
#include "../utils/string_utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <dirent.h>

static int compare_versions(const void *a, const void *b) {
    return strcmp(*(const char **)b, *(const char **)a);
}

static char *auto_detect_buildroot(const char *root_dir) {
    DIR *dir = opendir(root_dir);
    if (!dir) {
        return NULL;
    }

    char **candidates = NULL;
    size_t count = 0;
    size_t capacity = 0;

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, "buildroot-", 10) == 0) {
            char *full_path = path_join(root_dir, entry->d_name);
            if (full_path && path_is_dir(full_path)) {
                if (count >= capacity) {
                    capacity = capacity == 0 ? 8 : capacity * 2;
                    char **new_candidates = realloc(candidates, capacity * sizeof(char *));
                    if (!new_candidates) {
                        free(full_path);
                        break;
                    }
                    candidates = new_candidates;
                }
                candidates[count++] = full_path;
            } else {
                free(full_path);
            }
        }
    }
    closedir(dir);

    if (count == 0) {
        free(candidates);
        return NULL;
    }

    qsort(candidates, count, sizeof(char *), compare_versions);

    char *result = str_dup(candidates[0]);

    for (size_t i = 0; i < count; i++) {
        free(candidates[i]);
    }
    free(candidates);

    return result;
}

char *buildroot_resolve_dir(const br2_config_t *config) {
    if (!config) {
        return NULL;
    }

    if (config->br_dir && path_is_dir(config->br_dir)) {
        log_info("Using BR_DIR: %s", config->br_dir);
        return str_dup(config->br_dir);
    }

    char pattern[256];
    snprintf(pattern, sizeof(pattern), "buildroot-%s", config->br_ver);
    char *by_ver = path_join(config->root_dir, pattern);

    if (by_ver && path_is_dir(by_ver)) {
        log_info("Using buildroot by version: %s", by_ver);
        return by_ver;
    }

    char *detected = auto_detect_buildroot(config->root_dir);
    if (detected) {
        log_info("Auto-detected buildroot: %s", detected);
        free(by_ver);
        return detected;
    }

    log_warn("Buildroot not found, expected: %s", by_ver ? by_ver : "(unknown)");
    return by_ver;
}

int buildroot_validate_dir(const char *br_dir) {
    if (!br_dir || !path_is_dir(br_dir)) {
        return -1;
    }

    char *makefile = path_join(br_dir, "Makefile");
    int valid = path_exists(makefile);
    free(makefile);

    return valid ? 0 : -1;
}
