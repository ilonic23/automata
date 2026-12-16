#include <stdio.h>
#include <log.h>
#include <token.h>
#include <lexer.h>
#include "../nob.h"

const char *ttypes[] = {
    TOKEN_TYPE(AS_STRING)
};

int main() {
    const char *src = "\"asvfghasdkfkasd\\n\"432 123.123 abc_de _fghi // hello :D\n"
		      "(( )){}\n"
		      "!*+-/=<> <= ==\n";
    lexer_t l = {0};
    lexer_new(&l, src);
    lexer_scan_tokens(&l);
    nob_da_foreach(token_t, t, &l.tokens) {
	printf("(%-10s, %s)\n", ttypes[t->type], t->value);
    }
    return 0;
}
