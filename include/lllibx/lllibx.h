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
