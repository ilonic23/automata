#include <stdio.h>
#define NOB_IMPLEMENTATION
#include "../nob.h"
#include <log.h>
#include <token.h>
#include <lexer.h>
#include <str.h>
#include <expr.h>

int main() {
    /*const char *src = "\"asvfghasdkfkasd\\n\"432 123.123 abc_de _fghi "
                      "void int// hello :D\n"
		      "(( )){}\n"
		      "!*+-/=<> <= ==\n";
    lexer_t l = {0};
    lexer_new(&l, src);
    lexer_scan_tokens(&l);
    nob_da_foreach(token_t, t, &l.tokens) {
	printf("(%.*s, %.*s)\n", strfmt(ttype_fmt(*t)), strfmt(t->value));
    }*/
    expr_t *e1 = expr_new(BINARY_EXPR);
    expr_t *e2 = expr_new(UNARY_EXPR);
    expr_t *e3 = expr_new(LITERAL_EXPR);
    expr_t *e4 = expr_new(GROUP_EXPR);
    expr_t *e5 = expr_new(LITERAL_EXPR);

    e3->literal.literal = literal_int_from(fromcstr("123"));
    e5->literal.literal = literal_frac_from(fromcstr("45.67"));
    e2->unary.rvalue = e3;
    e2->unary.operator = (token_t){.type = MINUS, .value = fromcstr("-")};
    e4->group.expr = e5;

    e1->binary.operator = (token_t){.type = AST, .value = fromcstr("*")};
    e1->binary.lvalue = e2;
    e1->binary.rvalue = e4;

    str s = expr_fmt(e1);
    printf("%.*s\n", strfmt(s));
    return 0;
}
