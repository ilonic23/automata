#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>

#include <lexer.h>
#include <expr.h>

typedef struct {
    token_da tokens;
    size_t   cur;
    int      err;
} parser_t;

void parser_new(parser_t *p, token_da tokens);
void parser_free(parser_t *p);
expr_t *parser_parse(parser_t *p);

#endif
