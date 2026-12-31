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
