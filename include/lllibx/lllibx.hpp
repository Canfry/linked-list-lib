#ifndef LLLIBX_HPP
#define LLLIBX_HPP

#include "lllibx.h"

#include <string_view>

namespace lllibx {

/**
 * @brief Returns the library version.
 *
 * @return A non-owning view of the library version string.
 */
inline std::string_view version() noexcept {
    return ::llx_version_string();
}

} // namespace lllibx

#endif // LLLIBX_HPP
