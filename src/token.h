#ifndef TOKEN_H
#define TOKEN_H

#include <enum_helper.h>

#define TOKEN_TYPE(X)\
    X(ID),           \
    X(HASH),         \
    X(LPAREN),       \
    X(RPAREN),       \
    X(LBRACK),       \
    X(RBRACK),       \
    X(SLIT),         \
    X(ILIT),         \
    X(FLIT),         \
    X(COLON),        \
    X(SEMI),	     \
    X(EXCL),	     \
    X(PLUS),         \
    X(MINUS),        \
    X(AST),          \
    X(DIV),          \
    X(ASSIGN),       \
    X(EQUAL),        \
    X(NEQUAL),       \
    X(GT),           \
    X(GTE),          \
    X(LT),           \
    X(LTE),          \
    X(AMPER),        \
    X(END),

enum token_type { TOKEN_TYPE(AS_ENUM) };

typedef struct {
    enum token_type type;
    char *value;
} token_t;

#endif // TOKEN_H
