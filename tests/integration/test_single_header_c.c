#include "lllibx.h"
#include "lllibx.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    const char *version = llx_version_string();

    if (version == NULL) {
        fprintf(stderr, "Version string is NULL.\n");
        return EXIT_FAILURE;
    }

    if (strcmp(version, LLLIBX_VERSION_STRING) != 0) {
        fprintf(stderr, "Incorrect version string.\n");
        return EXIT_FAILURE;
    }

    printf("Single-header C version: %s\n", version);

    return EXIT_SUCCESS;
}
