# ============================================
# PYTHON INTERPRETER
# ============================================

find_package(Python3 REQUIRED COMPONENTS Interpreter)

# ============================================
# GENERATOR AND INPUT FILES
# ============================================

set(
    LLLIBX_HEADER_GENERATOR
    "${PROJECT_SOURCE_DIR}/tools/generate_header.py"
)

set(
    LLLIBX_HEADER_INPUTS
    "${PROJECT_SOURCE_DIR}/include/lllibx/lllibx.h"
    "${PROJECT_SOURCE_DIR}/include/lllibx/lllibx.hpp"
    "${PROJECT_SOURCE_DIR}/src/version.c"
    "${PROJECT_SOURCE_DIR}/src/status.c"
    "${PROJECT_SOURCE_DIR}/src/allocator.c"
    "${PROJECT_SOURCE_DIR}/LICENSE"
)

set(
    LLLIBX_GENERATED_HEADER_DIR
    "${CMAKE_CURRENT_BINARY_DIR}/generated"
)

set(
    LLLIBX_GENERATED_HEADER
    "${LLLIBX_GENERATED_HEADER_DIR}/lllibx.h"
)

# ============================================
# AUTOMATIC HEADER GENERATION
# ============================================

add_custom_command(
    OUTPUT
        "${LLLIBX_GENERATED_HEADER}"
    COMMAND
        "${Python3_EXECUTABLE}"
        "${LLLIBX_HEADER_GENERATOR}"
        --output "${LLLIBX_GENERATED_HEADER}"
    DEPENDS
        "${LLLIBX_HEADER_GENERATOR}"
        ${LLLIBX_HEADER_INPUTS}
    COMMENT
        "Generating llLibX single-header distribution"
    VERBATIM
)

add_custom_target(
    lllibx_generate_header ALL
    DEPENDS
        "${LLLIBX_GENERATED_HEADER}"
)

# ============================================
# UPDATE PUBLIC DISTRIBUTION
# ============================================

add_custom_target(
    lllibx_update_dist
    COMMAND
        "${Python3_EXECUTABLE}"
        "${LLLIBX_HEADER_GENERATOR}"
        --output "${PROJECT_SOURCE_DIR}/dist/lllibx.h"
    COMMENT
        "Updating llLibX public distribution"
    VERBATIM
)
