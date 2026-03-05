#include "string_utils.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char *str_dup(const char *s) {
    if (!s) return NULL;
    size_t len = strlen(s);
    char *dup = malloc(len + 1);
    if (dup) {
        memcpy(dup, s, len + 1);
    }
    return dup;
}

char *str_upper(const char *s) {
    if (!s) return NULL;
    size_t len = strlen(s);
    char *upper = malloc(len + 1);
    if (!upper) return NULL;

    for (size_t i = 0; i < len; i++) {
        upper[i] = toupper((unsigned char)s[i]);
    }
    upper[len] = '\0';
    return upper;
}

char *str_trim(char *s) {
    if (!s) return NULL;

    char *end;
    while (isspace((unsigned char)*s)) s++;

    if (*s == 0) return s;

    end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end)) end--;

    end[1] = '\0';
    return s;
}

int str_ends_with(const char *str, const char *suffix) {
    if (!str || !suffix) return 0;

    size_t str_len = strlen(str);
    size_t suffix_len = strlen(suffix);

    if (suffix_len > str_len) return 0;

    return strcmp(str + str_len - suffix_len, suffix) == 0;
}
