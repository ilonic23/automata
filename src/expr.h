#ifndef EXPR_H
#define EXPR_H

#include <enum_helper.h>
#include <token.h>
#include <literal.h>

#define EXPR_TYPE(X)\
    X(BINARY_EXPR) \
    X(GROUP_EXPR)  \
    X(LITERAL_EXPR)\
    X(UNARY_EXPR)  

enum expr_type { EXPR_TYPE(AS_ENUM) };

typedef struct expr {
    enum expr_type type;
    union {
	struct  {
	    struct expr *lvalue;
	    token_t     operator;
	    struct expr *rvalue;
	} binary;

	struct {
	    struct expr *expr;
	} group;

	struct {
	    literal_t literal;
	} literal;

	struct {
	    token_t      operator;
	    struct expr *rvalue;
	} unary;
    };
} expr_t;

expr_t *expr_new(enum expr_type type);
expr_t *expr_bin_new(expr_t *lvalue, token_t operator, expr_t *rvalue);
expr_t *expr_unr_new(token_t operator, expr_t *rvalue);
expr_t *expr_lit_new(literal_t l);
expr_t *expr_grp_new(expr_t *expr);
void expr_free(expr_t *e);
str expr_fmt(const expr_t *e);

#endif // EXPR_H
