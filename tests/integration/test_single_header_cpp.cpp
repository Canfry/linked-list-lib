#include "lllibx.h"
#include "lllibx.h"

#include <cstdlib>
#include <iostream>
#include <string_view>

int main() {
    const std::string_view version = lllibx::version();

    if (version != LLLIBX_VERSION_STRING) {
        std::cerr << "Incorrect version string.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Single-header C++ version: " << version << '\n';

    return EXIT_SUCCESS;
}
