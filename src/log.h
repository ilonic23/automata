#ifndef LOG_H
#define LOG_H

#include <enum_helper.h>

#define LOG_LEVEL(X)\
    X(PANIC),       \
    X(ERR),       \
    X(WRN),        \
    X(INF),        \
    X(DBG),

enum log_level { LOG_LEVEL(AS_ENUM) };

// step - at which step we've got the log
// level - which level to log. PANIC - panics and quits
// message - description message.
void log_msg(const char *step, enum log_level level, const char *message, ...);

#endif // LOG_H
