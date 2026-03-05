#include "tree.h"
#include "../utils/logger.h"
#include "../utils/path_utils.h"
#include "../utils/string_utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

external_tree_t *external_tree_create(const br2_config_t *config) {
    if (!config) {
        return NULL;
    }

    external_tree_t *tree = calloc(1, sizeof(external_tree_t));
    if (!tree) {
        return NULL;
    }

    char ext_name[256];
    snprintf(ext_name, sizeof(ext_name), "br2-external-%s", config->ext_name);
    tree->ext_dir = path_join(config->root_dir, ext_name);

    char out_path[256];
    snprintf(out_path, sizeof(out_path), "out/%s", config->out_name);
    tree->out_dir = path_join(config->root_dir, out_path);

    char defconfig[256];
    snprintf(defconfig, sizeof(defconfig), "%s_%s_defconfig", config->ext_name, config->out_name);
    tree->defconfig_name = str_dup(defconfig);

    if (!tree->ext_dir || !tree->out_dir || !tree->defconfig_name) {
        external_tree_destroy(tree);
        return NULL;
    }

    return tree;
}

void external_tree_destroy(external_tree_t *tree) {
    if (!tree) return;

    free(tree->ext_dir);
    free(tree->out_dir);
    free(tree->defconfig_name);
    free(tree);
}

static int create_directory_structure(external_tree_t *tree, const br2_config_t *config) {
    char *configs_dir = path_join(tree->ext_dir, "configs");
    char *board_path = path_join(tree->ext_dir, "board");
    char *board_ext_path = path_join(board_path, config->ext_name);
    char *board_full_path = path_join(board_ext_path, config->out_name);
    char *package_dir = path_join(tree->ext_dir, "package");

    int ret = 0;
    if (path_mkdir_recursive(configs_dir) != 0 ||
        path_mkdir_recursive(board_full_path) != 0 ||
        path_mkdir_recursive(package_dir) != 0 ||
        path_mkdir_recursive(tree->out_dir) != 0) {
        log_error("Failed to create directory structure");
        ret = -1;
    }

    free(configs_dir);
    free(board_path);
    free(board_ext_path);
    free(board_full_path);
    free(package_dir);

    return ret;
}

int external_tree_setup(external_tree_t *tree, const br2_config_t *config) {
    if (!tree || !config) {
        return -1;
    }

    log_info("Creating external tree: %s", tree->ext_dir);

    if (create_directory_structure(tree, config) != 0) {
        return -1;
    }

    log_info("External tree directory structure created");
    return 0;
}
