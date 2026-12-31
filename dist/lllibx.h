/*
 * llLibX - Single-header distribution
 * Automatically generated. Do not edit.
 */

/*
MIT License

Copyright (c) 2026 Christophe Anfry

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#ifndef LLLIBX_H
#define LLLIBX_H

/* ============================================
 * VERSION
 * ============================================ */

#define LLLIBX_VERSION_MAJOR 0
#define LLLIBX_VERSION_MINOR 1
#define LLLIBX_VERSION_PATCH 0

#define LLLIBX_VERSION_STRING "0.1.0-dev"

/* ============================================
 * C/C++ INTEROPERABILITY
 * ============================================ */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Returns the library version.
 *
 * @return A null-terminated, immutable version string.
 *
 * @note The caller must not modify or free the returned string.
 */
const char *llx_version_string(void);

#ifdef __cplusplus
}
#endif

#endif /* LLLIBX_H */

#ifdef __cplusplus

#ifndef LLLIBX_HPP
#define LLLIBX_HPP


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

#endif /* __cplusplus */

#ifdef LLLIBX_IMPLEMENTATION
#ifndef LLLIBX_IMPLEMENTATION_INCLUDED
#define LLLIBX_IMPLEMENTATION_INCLUDED

const char *llx_version_string(void) {
    return LLLIBX_VERSION_STRING;
}

#endif /* LLLIBX_IMPLEMENTATION_INCLUDED */
#endif /* LLLIBX_IMPLEMENTATION */
