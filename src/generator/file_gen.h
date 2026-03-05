#ifndef FILE_GEN_H
#define FILE_GEN_H

#include "../config/config.h"
#include "../external/tree.h"

int generate_external_desc(const external_tree_t *tree, const br2_config_t *config);
int generate_external_mk(const external_tree_t *tree);
int generate_config_in(const external_tree_t *tree);
int generate_readme(const external_tree_t *tree, const br2_config_t *config);
int generate_defconfig(const external_tree_t *tree, const br2_config_t *config);

#endif /* FILE_GEN_H */
