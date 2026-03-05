#ifndef BUILDROOT_RESOLVER_H
#define BUILDROOT_RESOLVER_H

#include "../config/config.h"

char *buildroot_resolve_dir(const br2_config_t *config);
int buildroot_validate_dir(const char *br_dir);

#endif /* BUILDROOT_RESOLVER_H */
