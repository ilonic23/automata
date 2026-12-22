#define NOB_IMPLEMENTATION
#include "nob.h"

#include <stddef.h>

#define CC "cc"
// define CFLAGS if needed.
//#define CFLAGS

#define OUT "autc"
#define SRC "src"

#define C_WILDCARD ".c"

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    Nob_File_Paths files = {0};
    if (!nob_read_entire_dir(SRC, &files)) return 1;

    Nob_Cmd cmd = {0};
#ifdef CFLAGS
    nob_cmd_append(&cmd, CC, CFLAGS, "-o " OUT, "-I" SRC);
#else
    nob_cmd_append(&cmd, CC, "-o" OUT, "-I" SRC);
#endif
    for (size_t i = 0; i < files.count; ++i) {
	Nob_String_View name = nob_sv_from_cstr(files.items[i]);
	if (nob_sv_end_with(name, C_WILDCARD))
	    nob_cmd_append(&cmd, nob_temp_sprintf(SRC"/%s", files.items[i]));
    }

    if (!nob_cmd_run(&cmd)) return 1;
}
