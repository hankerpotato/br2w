#include "config.h"
#include "../utils/logger.h"
#include "../utils/string_utils.h"
#include "../utils/path_utils.h"
#include "../../include/br2_bootstrap.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#define getcwd _getcwd
#else
#include <unistd.h>
#endif

br2_config_t *config_create(void) {
    br2_config_t *config = calloc(1, sizeof(br2_config_t));
    if (!config) {
        return NULL;
    }

    config->br_ver = str_dup(getenv("BR_VER") ? getenv("BR_VER") : BR2_VER_DEFAULT);
    config->br_dir = getenv("BR_DIR") ? str_dup(getenv("BR_DIR")) : NULL;

    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd))) {
        config->root_dir = str_dup(cwd);
    }

    return config;
}

void config_destroy(br2_config_t *config) {
    if (!config) return;

    free(config->ext_name);
    free(config->out_name);
    free(config->root_dir);
    free(config->br_dir);
    free(config->br_ver);
    free(config);
}

static void print_usage(const char *prog) {
    fprintf(stderr, "Buildroot External Tree Bootstrapper v%s\n\n", BR2_VERSION);
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s <ext_name> <out_name> [--fetch]\n\n", prog);
    fprintf(stderr, "Examples:\n");
    fprintf(stderr, "  %s demo board\n", prog);
    fprintf(stderr, "  BR_DIR=~/src/buildroot-2025.02 %s demo board\n", prog);
    fprintf(stderr, "  BR_VER=2025.02 %s demo board\n", prog);
    fprintf(stderr, "  BR_VER=2024.05 %s demo board --fetch\n\n", prog);
    fprintf(stderr, "Environment:\n");
    fprintf(stderr, "  BR_DIR  - Path to existing Buildroot directory\n");
    fprintf(stderr, "  BR_VER  - Buildroot version (default: %s)\n\n", BR2_VER_DEFAULT);
    fprintf(stderr, "Output:\n");
    fprintf(stderr, "  ./br2-external-<ext_name>/\n");
    fprintf(stderr, "  ./br2w   (wrapper script)\n");
    fprintf(stderr, "  ./out/<out_name>/   (build output)\n");
}

int config_parse_args(br2_config_t *config, int argc, char **argv) {
    if (argc < 3) {
        print_usage(argv[0]);
        return -1;
    }

    config->ext_name = str_dup(argv[1]);
    config->out_name = str_dup(argv[2]);
    config->fetch_mode = 0;

    for (int i = 3; i < argc; i++) {
        if (strcmp(argv[i], "--fetch") == 0) {
            config->fetch_mode = 1;
        }
    }

    if (!config->ext_name || !config->out_name) {
        log_error("Failed to allocate config strings");
        return -1;
    }

    return 0;
}

int config_resolve_paths(br2_config_t *config) {
    if (!config->root_dir) {
        log_error("Root directory not set");
        return -1;
    }

    return 0;
}

void config_print(const br2_config_t *config) {
    if (!config) return;

    log_info("Configuration:");
    log_info("  ext_name:    %s", config->ext_name);
    log_info("  out_name:    %s", config->out_name);
    log_info("  root_dir:    %s", config->root_dir);
    log_info("  br_dir:      %s", config->br_dir ? config->br_dir : "(auto-detect)");
    log_info("  br_ver:      %s", config->br_ver);
    log_info("  fetch_mode:  %s", config->fetch_mode ? "enabled" : "disabled");
}
