#include <stdlib.h>
#include <string.h>

#include <expr.h>
#include <token.h>
#include <str.h>
#include "../nob.h"

expr_t *expr_new(enum expr_type type) {
    expr_t *e = calloc(1, sizeof(expr_t));
    if (!e) return NULL;
    e->type = type;
    return e;
}

expr_t *expr_bin_new(expr_t *lvalue, token_t operator, expr_t *rvalue) {
    expr_t *e = expr_new(BINARY_EXPR);
    e->binary.lvalue = lvalue;
    e->binary.operator = operator;
    e->binary.rvalue = rvalue;
    return e;
}

expr_t *expr_unr_new(token_t operator, expr_t *rvalue) {
    expr_t *e = expr_new(UNARY_EXPR);
    e->unary.operator = operator;
    e->unary.rvalue = rvalue;
    return e;
}

expr_t *expr_lit_new(literal_t l) {
    expr_t *e = expr_new(LITERAL_EXPR);
    e->literal.literal = l;
    return e;
}

expr_t *expr_grp_new(expr_t *expr) {
    expr_t *e = expr_new(GROUP_EXPR);
    e->group.expr = expr;
    return e;
}

void expr_free(expr_t *e) {
    free(e);
}

static inline str expr_bin_fmt(const expr_t *e) {
    Nob_String_Builder sb = {0};
    str lvalue = expr_fmt(e->binary.lvalue);
    str rvalue = expr_fmt(e->binary.rvalue);

    nob_sb_appendf(&sb, "(%.*s %.*s %.*s)", 
	      	    strfmt(ttype_fmt(e->binary.operator)),
		    strfmt(lvalue),
		    strfmt(rvalue));
    nob_sb_append_null(&sb);

    // the caller frees the formatting, isn't that genious? I think it is.
    // I'm genious, I prevented a memory leak!
    free((char *)lvalue.src);
    free((char *)rvalue.src);

    const char *result = strdup(sb.items);
    nob_sb_free(sb);
    return fromcstr(result);
}

static inline str expr_grp_fmt(const expr_t *e) {
    Nob_String_Builder sb = {0};
    str expr = expr_fmt(e->group.expr);

    nob_sb_appendf(&sb, "(group %.*s)", strfmt(expr));
    nob_sb_append_null(&sb);

    free((char *)expr.src);

    const char *result = strdup(sb.items);
    nob_sb_free(sb);
    return fromcstr(result);
}

static inline str expr_lit_fmt(const expr_t *e) {
    return literal_fmt(&e->literal.literal);
}

static inline str expr_unr_fmt(const expr_t *e) {
    Nob_String_Builder sb = {0};
    str rvalue = expr_fmt(e->unary.rvalue);

    nob_sb_appendf(&sb, "(%.*s %.*s)",
		    strfmt(ttype_fmt(e->unary.operator)),
		    strfmt(rvalue));
    nob_sb_append_null(&sb);

    free((char *)rvalue.src);

    const char *result = strdup(sb.items);
    nob_sb_free(sb);
    return fromcstr(result);
}

str expr_fmt(const expr_t *e) {
    switch (e->type) {
	case BINARY_EXPR: return expr_bin_fmt(e); break;
	case GROUP_EXPR: return expr_grp_fmt(e); break;
	case LITERAL_EXPR: return expr_lit_fmt(e); break;
	case UNARY_EXPR: return expr_unr_fmt(e); break;
    }
}
