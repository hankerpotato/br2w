#include "file_gen.h"
#include "../utils/logger.h"
#include "../utils/path_utils.h"
#include "../utils/string_utils.h"
#include <stdio.h>
#include <stdlib.h>

static int write_file(const char *path, const char *content) {
    if (path_exists(path)) {
        log_debug("File already exists, skipping: %s", path);
        return 0;
    }

    FILE *f = fopen(path, "w");
    if (!f) {
        log_error("Failed to create file: %s", path);
        return -1;
    }

    fprintf(f, "%s", content);
    fclose(f);

    log_debug("Generated: %s", path);
    return 0;
}

int generate_external_desc(const external_tree_t *tree, const br2_config_t *config) {
    char *path = path_join(tree->ext_dir, "external.desc");
    if (!path) return -1;

    char *ext_name_upper = str_upper(config->ext_name);
    if (!ext_name_upper) {
        free(path);
        return -1;
    }

    char content[1024];
    snprintf(content, sizeof(content),
             "name: BR2_EXTERNAL_%s\n"
             "desc: %s external tree (%s) for Buildroot\n",
             ext_name_upper, config->ext_name, config->out_name);

    int ret = write_file(path, content);

    free(path);
    free(ext_name_upper);
    return ret;
}

int generate_external_mk(const external_tree_t *tree) {
    char *path = path_join(tree->ext_dir, "external.mk");
    if (!path) return -1;

    const char *content =
        "# Minimal BR2_EXTERNAL tree.\n"
        "# Add package/board hooks later if you need.\n";

    int ret = write_file(path, content);
    free(path);
    return ret;
}

int generate_config_in(const external_tree_t *tree) {
    char *path = path_join(tree->ext_dir, "Config.in");
    if (!path) return -1;

    const char *content =
        "# Minimal BR2_EXTERNAL Config.in\n"
        "# You can include board/package menus here later.\n";

    int ret = write_file(path, content);
    free(path);
    return ret;
}

int generate_readme(const external_tree_t *tree, const br2_config_t *config) {
    char *path = path_join(tree->ext_dir, "README.md");
    if (!path) return -1;

    char content[4096];
    snprintf(content, sizeof(content),
             "# br2-external-%s\n\n"
             "- Buildroot: %s\n"
             "- External:  %s\n"
             "- Output:    %s\n"
             "- Defconfig: %s\n\n"
             "## Quick start (from %s)\n"
             "./br2w init\n"
             "./br2w menuconfig\n"
             "./br2w save\n"
             "./br2w build -j$(nproc)\n\n"
             "## Buildroot selection\n"
             "Priority:\n"
             "1) BR_DIR=/path/to/buildroot\n"
             "2) BR_VER=<version>  -> ./buildroot-<version>\n"
             "3) Auto-detect ./buildroot-* (pick newest)\n\n"
             "## Notes\n"
             "- save uses: make savedefconfig BR2_DEFCONFIG=<external/configs/...>\n",
             config->ext_name,
             config->br_dir ? config->br_dir : "(auto-detected)",
             tree->ext_dir,
             tree->out_dir,
             tree->defconfig_name,
             config->root_dir);

    int ret = write_file(path, content);
    free(path);
    return ret;
}

int generate_defconfig(const external_tree_t *tree, const br2_config_t *config) {
    (void)config;  // Unused parameter - reserved for future use

    char *configs_dir = path_join(tree->ext_dir, "configs");
    if (!configs_dir) return -1;

    char *path = path_join(configs_dir, tree->defconfig_name);
    free(configs_dir);

    if (!path) return -1;

    char content[512];
    snprintf(content, sizeof(content),
             "# %s\n"
             "# Placeholder. Run:\n"
             "#   ./br2w init\n"
             "#   ./br2w menuconfig\n"
             "#   ./br2w save\n",
             tree->defconfig_name);

    int ret = write_file(path, content);
    free(path);
    return ret;
}
