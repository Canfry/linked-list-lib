#include "lllibx.h"
#include "lllibx.h"

#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string_view>

int main() {
    const std::string_view version = lllibx::version();

    if (version != LLLIBX_VERSION_STRING) {
        std::cerr << "Incorrect version string.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Single-header C++ version: " << version << '\n';

    const char* success = llx_status_string(LLX_OK);

    if (success == nullptr) {
        std::cerr << "Status is NULL.\n";
        return EXIT_FAILURE;
    }

    const std::string_view str = success;
    if (str.compare("Success") != 0) {
        std::cerr << "Status failed.\n";
        return EXIT_FAILURE;
    }

    const char* out_of_memory = llx_status_string(LLX_OUT_OF_MEMORY);

    if (out_of_memory == nullptr) {
        std::cerr << "Status is NULL.\n";
        return EXIT_FAILURE;
    }

    const std::string_view str2 = out_of_memory;
    if (str2.compare("Out of memory") != 0) {
        std::cerr << "Status out of memory.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Single-header C++ status API: PASSED\n";

    return EXIT_SUCCESS;
}
