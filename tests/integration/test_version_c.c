#include <lllibx/lllibx.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *get_version_from_c_helper(void);

int main(void) {
    const char *version = llx_version_string();
    const char *helper_version = get_version_from_c_helper();

    if (version == NULL || helper_version == NULL) {
        fprintf(stderr, "Version string is NULL.\n");
        return EXIT_FAILURE;
    }

    if (strcmp(version, LLLIBX_VERSION_STRING) != 0) {
        fprintf(stderr, "Incorrect version string.\n");
        return EXIT_FAILURE;
    }

    if (strcmp(version, helper_version) != 0) {
        fprintf(stderr, "Helper version mismatch.\n");
        return EXIT_FAILURE;
    }

    printf("llLibX C version: %s\n", version);
    printf("Multiple translation units: PASSED\n");

    return EXIT_SUCCESS;
}
