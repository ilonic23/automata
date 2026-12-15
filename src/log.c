#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <log.h>

static const char *levels[] = {
    LOG_LEVEL(AS_STRING)
};

void log_msg(const char *step, enum log_level level, const char *message, ...) {
    fprintf(stderr, "[%s]: [%s] %s ", step, levels[level], message);
    va_list args;
    va_start(args, message);
    const char *fmt = va_arg(args, const char *);
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\n");
    if (level == PANIC)
	exit(-1);
}
