
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    printf("crashme: starting...\n");

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <text up to 7 chars>\n", argv[0]);
        return 1;
    }

    char buf[8];
    // Copy safely and ensure NUL-termination
    strncpy(buf, argv[1], sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    printf("You said: %s\n", buf);
    printf("crashme: done.\n");
    return 0;
}