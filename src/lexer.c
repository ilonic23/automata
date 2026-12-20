#include <string.h>
#include <ctype.h>

#include <log.h>
#include <token.h>
#include <lexer.h>
#include "../nob.h"
#include "str.h"

void lexer_new(lexer_t *l, const char *src) {
    l->src = src;
    l->len = strlen(src);
}

void lexer_free(lexer_t *l) {
    nob_da_free(l->tokens);
}

static inline int at_end(lexer_t *l) {
    return l->cur >= l->len;
}

static inline char advance(lexer_t *l) {
    return l->src[l->cur++];
}

static inline void add_token_empty(lexer_t *l, enum token_type type) {
    nob_da_append(&l->tokens, ((token_t){.type = type, .value = STRNULL}));
}

static inline void add_token(lexer_t *l, enum token_type type,
			     str value) {
    nob_da_append(&l->tokens, ((token_t){.type = type, .value = value}));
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

static inline char peek_next(lexer_t *l) {
    if (l->cur + 1 >= l->len) return '\0';
    return l->src[l->cur+1];
}

// TODO: Escape sequences support
static inline void consume_string(lexer_t *l) {
    while (peek(l) != '"' && !at_end(l)) {
	if (peek(l) == '\n')
	    ++l->line;
	advance(l);
    }	
    if (at_end(l)) {
	log_msg("LEXER", ERR, "Unterminated string.");
	++l->err;
	return;
    }
    
    advance(l); // consume the closing '"'
    add_token(l, SLIT, subcstr(l->src, l->start+1, l->cur-1));
}

static inline void consume_number(lexer_t *l) {
    while (isdigit(peek(l))) advance(l);
    enum token_type type = ILIT;

    if (peek(l) == '.' && isdigit(peek_next(l))) {
	type = FLIT;
	advance(l);
	while (isdigit(peek(l))) advance(l);
    }
    
    add_token(l, type, subcstr(l->src, l->start, l->cur));
}

// TODO: Convert keywords to their type.
static inline void consume_id(lexer_t *l) {
    while (isalnum(peek(l)) || peek(l) == '_') advance(l);
    
    size_t len = l->cur-l->start;
    char *sub = calloc(len+1, 1);
    char *p = sub;
    for (size_t i = l->start; i < l->cur; ++i)
	*p++ = toupper(l->src[i]);
    //memcpy(sub, l->src + l->start, len);
    int type = token_from(sub);
    if (type < 0)
	add_token(l, ID, subcstr(l->src, l->start, l->cur));
    else add_token(l, type, subcstr(l->src, l->start, l->cur));
    free(sub);
}

// TODO: +=, -=, *=, /=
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

	case '"': consume_string(l); break;

	default:
	    if (isdigit(c))
		consume_number(l);
	    else if (isalnum(c) || c == '_')
		consume_id(l);
	    else {
		log_msg("LEXER", ERR, "Unexpected character: '%c' '%d'.", c, c);
		++l->err;
	    }
	    break;
    }
}

void lexer_scan_tokens(lexer_t *l) {
    while (!at_end(l)) {
	l->start = l->cur;
	scan_token(l);
    }
    add_token_empty(l, END);
}
