#include <lllibx/lllibx.hpp>
#include <lllibx/lllibx.hpp>

std::string_view get_version_from_cpp_helper() noexcept {
    return lllibx::version();
}
