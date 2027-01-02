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

    const char *success = llx_status_string(LLX_OK);

    if (success == NULL) {
        fprintf(stderr, "Status is NULL.\n");
        return EXIT_FAILURE;
    }

    if (strcmp(success, "Success") != 0) {
        fprintf(stderr, "Status failed.\n");
        return EXIT_FAILURE;
    }

    const char *out_of_memory = llx_status_string(LLX_OUT_OF_MEMORY);

    if (out_of_memory == NULL) {
        fprintf(stderr, "Status is NULL.\n");
        return EXIT_FAILURE;
    }

    if (strcmp(out_of_memory, "Out of memory") != 0) {
        fprintf(stderr, "Status failed.\n");
        return EXIT_FAILURE;
    }

    const char *unknown = llx_status_string((llx_status)99);

    if (unknown == NULL) {
        fprintf(stderr, "Status is NULL.\n");
        return EXIT_FAILURE;
    }

    if (strcmp(unknown, "Unknown status") != 0) {
        fprintf(stderr, "Status failed.\n");
        return EXIT_FAILURE;
    }

    printf("Single-header C status API: PASSED\n");

    return EXIT_SUCCESS;
}
