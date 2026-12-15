#include <lexer.h>
#include <string.h>
#include <token.h>
#include <stdlib.h>
#include <log.h>
#include "../nob.h"

void lexer_new(lexer_t *l, const char *src) {
    l->src = src;
    l->len = strlen(src);
}

void lexer_free(lexer_t *l) {
    nob_da_free(l->tokens);
}

static inline int at_end(lexer_t *l) {
    return l->cur > l->len;
}

static inline char advance(lexer_t *l) {
    return l->src[l->cur++];
}

static inline void add_token_empty(lexer_t *l, enum token_type type) {
    nob_da_append(&l->tokens, ((token_t){.type = type, .value = NULL}));
}

static inline void add_token(lexer_t *l, enum token_type type) {
    size_t len = l->cur-l->start;
    char *str = calloc(1, len+1);
    memcpy(str, l->src + l->start, len);
    nob_da_append(&l->tokens, ((token_t){.type = type, .value = str}));
}

static inline int expect(lexer_t *l, char expected) {
    if (at_end(l)) return 0;
    if (l->src[l->cur] != expected) return 0;
    
    ++l->cur;
    return 1;
}

static inline char peek(lexer_t *l) {
    if (at_end(l)) return '\0';
    return l->src[l->cur];
}

static void scan_token(lexer_t *l) {
    char c = advance(l);
    switch (c) {
	case '(': add_token_empty(l, LPAREN); break;
	case ')': add_token_empty(l, RPAREN); break;
	case '{': add_token_empty(l, LBRACK); break;
	case '}': add_token_empty(l, RBRACK); break;
	case ':': add_token_empty(l, COLON);  break;
	case ';': add_token_empty(l, SEMI);   break;
	case '&': add_token_empty(l, AMPER);  break;
	case '+': add_token_empty(l, PLUS);   break;
	case '-': add_token_empty(l, MINUS);  break;
	case '*': add_token_empty(l, AST);    break;

	case '=': add_token_empty(l, expect(l, '=') ? EQUAL  : ASSIGN); break;
	case '!': add_token_empty(l, expect(l, '=') ? NEQUAL : EXCL);   break;
	case '<': add_token_empty(l, expect(l, '=') ? LTE    : LT);     break;
	case '>': add_token_empty(l, expect(l, '=') ? GTE    : GT);     break;
	case '/':
	    if (expect(l, '/'))
		while (peek(l) != '\n' && !at_end(l)) (void)advance(l);
	    else add_token_empty(l, DIV);
	    break;
	
	case ' ':
	case '\r':
	case '\t':
	break;
	
	case '\n': ++l->line; break;

	default:
	    log_msg("LEXER", ERR, "Unexpected character:", "'%c'", c);
	    l->err += 1;
	    break;
    }
}

void lexer_scan_tokens(lexer_t *l) {
    while (!at_end(l)) {
	l->start = l->cur;
	scan_token(l);
    }
    add_token_empty(l, EOF);
}
