#ifndef EXTERNAL_TREE_H
#define EXTERNAL_TREE_H

#include "../config/config.h"

typedef struct {
    char *ext_dir;
    char *out_dir;
    char *defconfig_name;
} external_tree_t;

external_tree_t *external_tree_create(const br2_config_t *config);
void external_tree_destroy(external_tree_t *tree);
int external_tree_setup(external_tree_t *tree, const br2_config_t *config);

#endif /* EXTERNAL_TREE_H */
