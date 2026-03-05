#ifndef PATH_UTILS_H
#define PATH_UTILS_H

#include <stdbool.h>

char *path_join(const char *base, const char *path);
char *path_dirname(const char *path);
char *path_absolute(const char *path);
bool path_exists(const char *path);
bool path_is_dir(const char *path);
int path_mkdir_recursive(const char *path);

#endif /* PATH_UTILS_H */
