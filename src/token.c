#include <str.h>
#include <token.h>

static const char * ttypes[] = { TOKEN_TYPE(AS_STRING) };

str ttype_fmt(token_t t) {
    return fromcstr(ttypes[t.type]);
}
