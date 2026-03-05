#include "wrapper_gen.h"
#include "../utils/logger.h"
#include "../utils/path_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int generate_wrapper_script(const br2_config_t *config, const external_tree_t *tree, const char *br_dir) {
    if (!config || !tree || !br_dir) {
        return -1;
    }

    char *wrapper_path = path_join(config->root_dir, "br2w");
    if (!wrapper_path) {
        return -1;
    }

    FILE *f = fopen(wrapper_path, "w");
    if (!f) {
        log_error("Failed to create wrapper script: %s", wrapper_path);
        free(wrapper_path);
        return -1;
    }

    fprintf(f, "#!/usr/bin/env bash\n");
    fprintf(f, "set -euo pipefail\n\n");
    fprintf(f, "BR_DIR=\"%s\"\n", br_dir);
    fprintf(f, "EXT_DIR=\"%s\"\n", tree->ext_dir);
    fprintf(f, "OUT_DIR=\"%s\"\n", tree->out_dir);
    fprintf(f, "DEFCONFIG_NAME=\"%s\"\n\n", tree->defconfig_name);
    fprintf(f, "cd \"${BR_DIR}\"\n\n");
    fprintf(f, "cmd=\"${1:-}\"\n");
    fprintf(f, "shift || true\n\n");
    fprintf(f, "run_make() {\n");
    fprintf(f, "  make BR2_EXTERNAL=\"${EXT_DIR}\" O=\"${OUT_DIR}\" \"$@\"\n");
    fprintf(f, "}\n\n");
    fprintf(f, "ensure_config() {\n");
    fprintf(f, "  if [[ ! -f \"${OUT_DIR}/.config\" ]]; then\n");
    fprintf(f, "    echo \"[WARN] ${OUT_DIR}/.config not found, auto init first...\"\n");
    fprintf(f, "    run_make \"${DEFCONFIG_NAME}\"\n");
    fprintf(f, "  fi\n");
    fprintf(f, "}\n\n");
    fprintf(f, "case \"${cmd}\" in\n");
    fprintf(f, "  init)\n");
    fprintf(f, "    echo \"[INIT] make ${DEFCONFIG_NAME}\"\n");
    fprintf(f, "    run_make \"${DEFCONFIG_NAME}\"\n");
    fprintf(f, "    echo \"[OK] config written to ${OUT_DIR}/.config\"\n");
    fprintf(f, "    ;;\n\n");
    fprintf(f, "  menuconfig|nconfig|xconfig|gconfig)\n");
    fprintf(f, "    ensure_config\n");
    fprintf(f, "    echo \"[CFG] make ${cmd}\"\n");
    fprintf(f, "    run_make \"${cmd}\"\n");
    fprintf(f, "    ;;\n\n");
    fprintf(f, "  save|savedefconfig)\n");
    fprintf(f, "    ensure_config\n");
    fprintf(f, "    echo \"[SAVE] olddefconfig (normalize .config)\"\n");
    fprintf(f, "    run_make olddefconfig\n");
    fprintf(f, "    echo \"[SAVE] savedefconfig -> ${EXT_DIR}/configs/${DEFCONFIG_NAME}\"\n");
    fprintf(f, "    run_make savedefconfig BR2_DEFCONFIG=\"${EXT_DIR}/configs/${DEFCONFIG_NAME}\"\n");
    fprintf(f, "    if [[ ! -f \"${EXT_DIR}/configs/${DEFCONFIG_NAME}\" ]]; then\n");
    fprintf(f, "      echo \"[ERROR] savedefconfig did not generate: ${EXT_DIR}/configs/${DEFCONFIG_NAME}\"\n");
    fprintf(f, "      exit 1\n");
    fprintf(f, "    fi\n");
    fprintf(f, "    echo \"[OK] saved: ${EXT_DIR}/configs/${DEFCONFIG_NAME}\"\n");
    fprintf(f, "    ;;\n\n");
    fprintf(f, "  build|\"\")\n");
    fprintf(f, "    ensure_config\n");
    fprintf(f, "    echo \"[BUILD] make $*\"\n");
    fprintf(f, "    run_make \"$@\"\n");
    fprintf(f, "    ;;\n\n");
    fprintf(f, "  clean)\n");
    fprintf(f, "    rm -rf \"${OUT_DIR}\"\n");
    fprintf(f, "    echo \"[OK] removed: ${OUT_DIR}\"\n");
    fprintf(f, "    ;;\n\n");
    fprintf(f, "  show)\n");
    fprintf(f, "    echo \"BR_DIR=${BR_DIR}\"\n");
    fprintf(f, "    echo \"EXT_DIR=${EXT_DIR}\"\n");
    fprintf(f, "    echo \"OUT_DIR=${OUT_DIR}\"\n");
    fprintf(f, "    echo \"DEFCONFIG_NAME=${DEFCONFIG_NAME}\"\n");
    fprintf(f, "    ;;\n\n");
    fprintf(f, "  *)\n");
    fprintf(f, "    cat <<USAGE\n");
    fprintf(f, "Usage:\n");
    fprintf(f, "  ./br2w init\n");
    fprintf(f, "  ./br2w menuconfig|nconfig|xconfig|gconfig\n");
    fprintf(f, "  ./br2w save\n");
    fprintf(f, "  ./br2w build -j\\$(nproc)\n");
    fprintf(f, "  ./br2w clean\n");
    fprintf(f, "  ./br2w show\n\n");
    fprintf(f, "Notes:\n");
    fprintf(f, "  - menuconfig 前必须先 init（装载 defconfig），否则会看到默认架构（常见 i386）。\n");
    fprintf(f, "  - save 使用 BR2_DEFCONFIG 直接写入 external/configs，避免依赖 O= 目录下 defconfig。\n");
    fprintf(f, "USAGE\n");
    fprintf(f, "    exit 2\n");
    fprintf(f, "    ;;\n");
    fprintf(f, "esac\n");

    fclose(f);

#ifndef _WIN32
    chmod(wrapper_path, 0755);
#endif

    log_info("Generated wrapper script: %s", wrapper_path);
    free(wrapper_path);
    return 0;
}
