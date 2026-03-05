#include "logger.h"
#include <stdio.h>
#include <stdarg.h>
#include <time.h>

static log_level_t current_level = LOG_INFO;

void log_init(log_level_t level) {
    current_level = level;
}

static void log_message(log_level_t level, const char *level_str, const char *fmt, va_list args) {
    if (level < current_level) {
        return;
    }

    fprintf(stderr, "[%s] ", level_str);
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\n");
}

void log_debug(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    log_message(LOG_DEBUG, "DEBUG", fmt, args);
    va_end(args);
}

void log_info(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    log_message(LOG_INFO, "INFO", fmt, args);
    va_end(args);
}

void log_warn(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    log_message(LOG_WARN, "WARN", fmt, args);
    va_end(args);
}

void log_error(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    log_message(LOG_ERROR, "ERROR", fmt, args);
    va_end(args);
}
