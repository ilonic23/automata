#ifndef STR_H
#define STR_H

#include <stddef.h>
#include <string.h>

typedef struct {
    size_t      len;
    const char *src;
} str;

#define STRNULL (str){.src = (void *)0, .len = 0}

#define subcstr(s, start, end) ((str){.src = (s)+(start), .len = (end)-(start)})
#define substr(s, start, end) subcstr((s).src, start, end)

#define fromcstr(s) subcstr((s), 0, strlen((s)))

// for printf
#define strfmt(s) (int)(s).len, (s).src

#endif
