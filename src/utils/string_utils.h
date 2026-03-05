#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <stddef.h>

char *str_dup(const char *s);
char *str_upper(const char *s);
char *str_trim(char *s);
int str_ends_with(const char *str, const char *suffix);

#endif /* STRING_UTILS_H */
