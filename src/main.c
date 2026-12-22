#include <stdio.h>
#define NOB_IMPLEMENTATION
#include "../nob.h"
#include <log.h>
#include <token.h>
#include <lexer.h>
#include <parser.h>
#include <str.h>
#include <expr.h>

int main() {
    const char *src = //"\"asvfghasdkfkasd\\n\"432 123.123 abc_de _fghi "
                      //"// hello :D\n"
		      "( -11 + (123+321 )/35 <= 22 == 11 != 0 + !22 ){}\n";
		      //"!*+-/=<> <= ==\n";
			//"123";
    printf("Original expr: %s\n", src);
    lexer_t l = {0};
    lexer_new(&l, src);
    lexer_scan_tokens(&l);
    nob_da_foreach(token_t, t, &l.tokens) {
	printf("(%.*s, %.*s)\n", strfmt(ttype_fmt(*t)), strfmt(t->value));
    }
    parser_t p = {0};
    parser_new(&p, l.tokens);
    expr_t *e = parser_parse(&p);
    str s = expr_fmt(e);
    printf("%.*s\n", strfmt(s));
    return 0;
}
