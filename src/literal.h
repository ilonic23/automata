#ifndef LITERAL_H
#define LITERAL_H

#include <stdint.h>
#include <stdlib.h>

#include <enum_helper.h>
#include <token.h>
#include <str.h>

#define LITERAL_TYPE(X) \
    X(STRING_LITERAL)  	\
    X(INTEGER_LITERAL) 	\
    X(FLOAT_LITERAL)   	\
    X(INVALID_LITERAL)

enum literal_type { LITERAL_TYPE(AS_ENUM) };

typedef struct {
    enum literal_type type;
    union {
	str string;
	int64_t integer;
	double fraction;
    };
} literal_t;

static inline literal_t literal_str_from(str s) {
    return (literal_t){ .type = STRING_LITERAL, .string = s };
}

static inline literal_t literal_int_from(str s) {
    char *temp = calloc(s.len + 1, sizeof(*temp));
    memcpy(temp, s.src, s.len);
    int64_t r = strtoll(temp, NULL, 10);
    return (literal_t){ .type = INTEGER_LITERAL, .integer = r };
}

static inline literal_t literal_frac_from(str s) {
    char *temp = calloc(s.len + 1, sizeof(*temp));
    memcpy(temp, s.src, s.len);
    double r = strtod(temp, NULL);
    return (literal_t){ .type = FLOAT_LITERAL, .fraction = r };
}

static inline literal_t literal_token_from(token_t t) {
    switch (t.type) {
	case ILIT: return literal_int_from(t.value);          break;
	case FLIT: return literal_frac_from(t.value);         break;
	case SLIT: return literal_str_from(t.value);  	      break;
	default: return (literal_t){.type = INVALID_LITERAL}; break;
    }
}

str literal_fmt(const literal_t *l);

#endif
