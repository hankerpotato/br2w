#include "config/config.h"
#include "buildroot/resolver.h"
#include "buildroot/fetcher.h"
#include "external/tree.h"
#include "generator/file_gen.h"
#include "generator/wrapper_gen.h"
#include "utils/logger.h"
#include "utils/path_utils.h"
#include "../include/br2_bootstrap.h"
#include <stdio.h>
#include <stdlib.h>

static void print_error_suggestions(const br2_config_t *config, const char *br_dir) {
    fprintf(stderr, "\nERROR: Buildroot dir not found: %s\n\n", br_dir);
    fprintf(stderr, "Choose one:\n");
    fprintf(stderr, "  1) Point to an existing Buildroot:\n");
    fprintf(stderr, "     export BR_DIR=/path/to/buildroot\n");
    fprintf(stderr, "     ./br2-bootstrap %s %s\n\n", config->ext_name, config->out_name);
    fprintf(stderr, "  2) Select a version under this repo:\n");
    fprintf(stderr, "     export BR_VER=2024.05\n");
    fprintf(stderr, "     # expected path: %s/buildroot-$BR_VER\n", config->root_dir);
    fprintf(stderr, "     ./br2-bootstrap %s %s\n\n", config->ext_name, config->out_name);
    fprintf(stderr, "  3) Auto download Buildroot here:\n");
    fprintf(stderr, "     export BR_VER=%s\n", config->br_ver);
    fprintf(stderr, "     ./br2-bootstrap %s %s --fetch\n\n", config->ext_name, config->out_name);
}

static void print_success_summary(const br2_config_t *config, const external_tree_t *tree, const char *br_dir) {
    printf("====================================================\n");
    printf("[OK] Buildroot:      %s\n", br_dir);
    printf("[OK] External tree:  %s\n", tree->ext_dir);
    printf("[OK] Wrapper:        %s/br2w\n", config->root_dir);
    printf("\n");
    printf("Next:\n");
    printf("  cd %s\n", config->root_dir);
    printf("  ./br2w init\n");
    printf("  ./br2w menuconfig\n");
    printf("  ./br2w save\n");
    printf("  ./br2w build -j$(nproc)\n");
    printf("====================================================\n");
}

int main(int argc, char **argv) {
    log_init(LOG_INFO);

    br2_config_t *config = config_create();
    if (!config) {
        log_error("Failed to create configuration");
        return 1;
    }

    if (config_parse_args(config, argc, argv) != 0) {
        config_destroy(config);
        return 1;
    }

    if (config_resolve_paths(config) != 0) {
        config_destroy(config);
        return 1;
    }

    char *br_dir = buildroot_resolve_dir(config);
    if (!br_dir) {
        log_error("Failed to resolve Buildroot directory");
        config_destroy(config);
        return 1;
    }

    if (!path_is_dir(br_dir)) {
        if (config->fetch_mode) {
            log_info("Buildroot not found, attempting to fetch...");
            if (buildroot_fetch(config->root_dir, config->br_ver) != 0) {
                log_error("Failed to fetch Buildroot");
                print_error_suggestions(config, br_dir);
                free(br_dir);
                config_destroy(config);
                return 1;
            }
        } else {
            print_error_suggestions(config, br_dir);
            free(br_dir);
            config_destroy(config);
            return 1;
        }
    }

    if (buildroot_validate_dir(br_dir) != 0) {
        log_error("Invalid Buildroot directory: %s", br_dir);
        free(br_dir);
        config_destroy(config);
        return 1;
    }

    log_info("Using Buildroot: %s", br_dir);

    external_tree_t *tree = external_tree_create(config);
    if (!tree) {
        log_error("Failed to create external tree structure");
        free(br_dir);
        config_destroy(config);
        return 1;
    }

    if (external_tree_setup(tree, config) != 0) {
        external_tree_destroy(tree);
        free(br_dir);
        config_destroy(config);
        return 1;
    }

    if (generate_external_desc(tree, config) != 0 ||
        generate_external_mk(tree) != 0 ||
        generate_config_in(tree) != 0 ||
        generate_readme(tree, config) != 0 ||
        generate_defconfig(tree, config) != 0) {
        log_error("Failed to generate external tree files");
        external_tree_destroy(tree);
        free(br_dir);
        config_destroy(config);
        return 1;
    }

    if (generate_wrapper_script(config, tree, br_dir) != 0) {
        log_error("Failed to generate wrapper script");
        external_tree_destroy(tree);
        free(br_dir);
        config_destroy(config);
        return 1;
    }

    print_success_summary(config, tree, br_dir);

    external_tree_destroy(tree);
    free(br_dir);
    config_destroy(config);

    return 0;
}

