#include <lllibx/lllibx.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main(void) {
    llx_status unknown = (llx_status)99;

    const char *result = llx_status_string(unknown);

    if (strcmp(result, "Unknown status") == 0) {
        return EXIT_SUCCESS;
    } else {
        return EXIT_FAILURE;
    }
}
