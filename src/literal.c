#include <literal.h>
#include <str.h>
#include <../nob.h>

#include <string.h>
#include <inttypes.h>

str literal_fmt(const literal_t *l) {
    Nob_String_Builder sb = {0};
    switch (l->type) {
	case STRING_LITERAL: nob_sb_appendf(&sb, "%.*s", strfmt(l->string));
	    break;
	case INTEGER_LITERAL: nob_sb_appendf(&sb, "%" PRId64, l->integer);
	    break;
	case FLOAT_LITERAL: nob_sb_appendf(&sb, "%lf", l->fraction);
	    break;
    }
    nob_sb_append_null(&sb);

    const char *result = strdup(sb.items);
    nob_sb_free(sb);
    return fromcstr(result);
}
