#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <log.h>

static const char *levels[] = {
    LOG_LEVEL(AS_STRING)
};

void log_msg(const char *step, enum log_level level, ...) {
    fprintf(stderr, "[%s]: [%s] ", step, levels[level]);
    va_list args;
    va_start(args, level);
    const char *fmt = va_arg(args, const char *);
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\n");
    if (level == PANIC)
	exit(-1);
}
