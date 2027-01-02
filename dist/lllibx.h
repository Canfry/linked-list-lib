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

#include <stddef.h>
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

/**
 * @brief Implements status code to handle error.
 *
 * @return A numerical status code.
 *
 * @note The caller will have explicit error message if something goes wrong.
 */
typedef enum {
    LLX_OK = 0,
    LLX_INVALID_ARGUMENT = 1,
    LLX_OUT_OF_MEMORY = 2,
    LLX_OUT_OF_RANGE = 3,
    LLX_EMPTY = 4,
    LLX_NOT_FOUND = 5,
    LLX_OVERFLOW = 6,
    LLX_COPY_FAILED = 7
} llx_status;

const char *llx_status_string(llx_status status);

/**
 * @brief Declare callback types functions.
 *
 * @return status code, int, void.
 *
 * @note The caller can supplies these callbacks, and the library invokes them.
 */
typedef llx_status (*llx_copy_fn)(void *destination, const void *source, void *context);
typedef void (*llx_destroy_fn)(void *data, void *context);
typedef int (*llx_compare_fn)(const void *lhs, const void *rhs, void *context);

typedef struct {
    size_t element_size;
    llx_copy_fn copy;
    llx_destroy_fn destroy;
    llx_compare_fn compare;
    void *context;
} llx_element_ops;


/**
 * @brief Memory allocation system through function pointers and struc.
 *
 *
 * @note Custom allocation system not depending on malloc() and free().
 */

typedef void *(*llx_allocate_fn)(size_t size, void *context);
typedef void (*llx_deallocate_fn)(void *pointer, void *context);

typedef struct {
    llx_allocate_fn allocate;
    llx_deallocate_fn deallocate;
    void *context;
} llx_allocator;

llx_allocator llx_allocator_default(void);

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

const char *llx_status_string(llx_status status) {
    switch (status) {
    case LLX_OK:
        return "Success";
    case LLX_INVALID_ARGUMENT:
        return "Invalid argument";
    case LLX_OUT_OF_MEMORY:
        return "Out of memory";
    case LLX_OUT_OF_RANGE:
        return "Index out of range";
    case LLX_EMPTY:
        return "List is empty";
    case LLX_NOT_FOUND:
        return "Value not found";
    case LLX_OVERFLOW:
        return "Overflow";
    case LLX_COPY_FAILED:
        return "Copy failed";
    default:
        return "Unknown status";
    }
}

#include <stdlib.h>


static void *llx_default_allocate(size_t size, void *context) {
    (void)context;

    if (size == 0) {
        return NULL;
    }

    return malloc(size);
}

static void llx_default_deallocate(void *pointer, void *context) {
    (void)context;

    free(pointer);
}

llx_allocator llx_allocator_default(void) {
    llx_allocator allocator;

    allocator.allocate = llx_default_allocate;
    allocator.deallocate = llx_default_deallocate;
    allocator.context = NULL;

    return allocator;
}

#endif /* LLLIBX_IMPLEMENTATION_INCLUDED */
#endif /* LLLIBX_IMPLEMENTATION */
