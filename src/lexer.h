#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>
#include <token.h>

typedef struct {
    token_t *items;
    size_t  count;
    size_t  capacity;
} token_da;

typedef struct {
    const char       *src;
          size_t      len;
          size_t      start; // start of lexeme
          size_t      cur;   // current char
          size_t      line;  // current line
          token_da    tokens;
	  int         err; // 0 no errors, >0 errors
} lexer_t;

void lexer_new(lexer_t *l, const char *src);
void lexer_free(lexer_t *l);
void lexer_scan_tokens(lexer_t *l);

#endif
