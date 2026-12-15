#include <stdio.h>
#include <log.h>

int main() {
    printf("autc - the Automata compiler.\n");
    log_msg("MAIN", WRN, "Hello! Here's a number!", "%d", 123);
    log_msg("MAIN", PANIC, "Bye!");
    return 0;
}
