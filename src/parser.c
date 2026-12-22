#include <parser.h>
#include <lexer.h>
#include <expr.h>
#include <token.h>
#include "../nob.h"
#include "log.h"

void parser_new(parser_t *p, token_da tokens) {
    p->tokens = tokens;
}

void parser_free(parser_t *p) {
    nob_da_free(p->tokens);
}

static inline token_t peek(parser_t *p) {
    return p->tokens.items[p->cur];
}

static inline token_t previous(parser_t *p) {
    return p->tokens.items[p->cur-1];
}

static inline int at_end(parser_t *p) {
    return peek(p).type == EOF;
}

static inline token_t advance(parser_t *p) {
    if (!at_end(p)) ++p->cur;
    return previous(p);
}

static int check(parser_t *p, int type) {
    if (at_end(p)) return 0;
    return peek(p).type == type;
}

// -1 is the terminator
static int match(parser_t *p, const int *types) {
    for (int i = 0; types[i] != -1; ++i) {
	enum token_type type = types[i];
	if (check(p, type)) {
	    advance(p);
	    return 1;
	}
    }
    return 0;
}

static void error(token_t t, const char *msg) {
    // TODO: Add line number
    if (t.type == EOF) {
	log_msg("PARSER", ERR, "Line: %d: %s at end.", -1, msg);
    } else {
	log_msg("PARSER", ERR, "Line: %d: %s at token: '%.*s'", -1, msg,
		ttype_fmt(t));
    }	
}

static token_t consume(parser_t *p, enum token_type t, const char *msg) {
    if (!check(p, t)) 
	error(peek(p), msg);
    return advance(p);
}

// ------------------------------------
// refer to prototypes/000_syntax_spec.txt

static expr_t *expression(parser_t *p);

static inline expr_t *primary(parser_t *p) {
    // TODO: match nil keyword for later (make it a 0 nlit)
    
    static const int types[] = {ILIT, FLIT, SLIT, -1};
    if (match(p, types)) {
	return expr_lit_new(literal_token_from(previous(p)));
    }
    
    static const int paren[] = {LPAREN, -1};
    if (match(p, paren)) {
	expr_t *expr = expression(p);
	consume(p, RPAREN, "Expected ')' after expression");
	return expr_grp_new(expr);
    }
    error(peek(p), "Expected expression.");
    return expr_lit_new(literal_int_from(fromcstr("0")));
}

static inline expr_t *unary(parser_t *p) {
    static const int types[] = {EXCL, MINUS, -1};
    if (match(p, types)) {
	token_t operator = previous(p);
	expr_t *rvalue = unary(p);
	return expr_unr_new(operator, rvalue);
    }

    return primary(p);
}

static inline expr_t *factor(parser_t *p) {
    expr_t *expr = unary(p);

    static const int types[] = {DIV, AST, -1};
    while (match(p, types)) {
	token_t operator = previous(p);
	expr_t *rvalue = unary(p);
	expr = expr_bin_new(expr, operator, rvalue);
    }

    return expr;
}

static inline expr_t *term(parser_t *p) {
    expr_t *expr = factor(p);

    static const int types[] = {MINUS, PLUS, -1};
    while (match(p, types)) {
	token_t operator = previous(p);
	expr_t *rvalue = factor(p);
	expr = expr_bin_new(expr, operator, rvalue);
    }

    return expr;
}

static inline expr_t *comparison(parser_t *p) {
    expr_t *expr = term(p);

    static const int types[] = {GT, GTE, LT, LTE, -1};
    while (match(p, types)) {
	token_t operator = previous(p);
	expr_t *rvalue = term(p);
	expr = expr_bin_new(expr, operator, rvalue);
    }

    return expr;
}

static inline expr_t *equality(parser_t *p) {
    expr_t *expr = comparison(p);

    static const int types[] = {EQUAL, NEQUAL, -1};
    while (match(p, types)) {
	token_t operator = previous(p);
	expr_t *rvalue = comparison(p);
	expr = expr_bin_new(expr, operator, rvalue);
    }

    return expr;
}

static expr_t *expression(parser_t *p) {
    return equality(p);
}

expr_t *parser_parse(parser_t *p) {
    return expression(p);
}
