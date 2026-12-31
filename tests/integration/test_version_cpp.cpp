#include <lllibx/lllibx.hpp>

#include <cstdlib>
#include <iostream>
#include <string_view>

std::string_view get_version_from_cpp_helper() noexcept;

int main() {
    const std::string_view version = lllibx::version();
    const std::string_view helper_version = get_version_from_cpp_helper();

    if (version != LLLIBX_VERSION_STRING) {
        std::cerr << "Incorrect version string.\n";
        return EXIT_FAILURE;
    }

    if (version != helper_version) {
        std::cerr << "Helper version mismatch.\n";
        return EXIT_FAILURE;
    }

    std::cout << "llLibX C++ version: " << version << '\n';
    std::cout << "Multiple translation units: PASSED\n";

    return EXIT_SUCCESS;
}
