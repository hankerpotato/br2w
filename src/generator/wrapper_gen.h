#ifndef WRAPPER_GEN_H
#define WRAPPER_GEN_H

#include "../config/config.h"
#include "../external/tree.h"

int generate_wrapper_script(const br2_config_t *config, const external_tree_t *tree, const char *br_dir);

#endif /* WRAPPER_GEN_H */
