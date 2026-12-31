cmake_minimum_required(VERSION 3.21)

project(LinkedList LANGUAGES C CXX)

# ============================================
# LANGUAGE STANDARDS
# ============================================

if(NOT DEFINED CMAKE_C_STANDARD)
    set(CMAKE_C_STANDARD 11)
endif()

set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 17)
endif()

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ============================================
# BUILD OPTIONS
# ============================================

option(
    LLLIBX_BUILD_TESTS
    "Build llLibX tests"
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    LLLIBX_GENERATE_HEADER
    "Generate the single-header distribution during builds"
    ${LLLIBX_BUILD_TESTS}
)

option(
    LLLIBX_BUILD_BENCHMARKS
    "Build llLibX benchmarks"
    OFF
)

option(
    LLLIBX_WARNINGS_AS_ERRORS
    "Treat compiler warnings as errors"
    OFF
)

option(
    LLLIBX_ENABLE_ASAN
    "Enable AddressSanitizer"
    OFF
)

option(
    LLLIBX_ENABLE_UBSAN
    "Enable UndefinedBehaviorSanitizer"
    OFF
)

option(
    LLLIBX_ENABLE_TSAN
    "Enable ThreadSanitizer"
    OFF
)

# ============================================
# CMAKE MODULES
# ============================================

include(cmake/CompilerWarnings.cmake)
include(cmake/Sanitizers.cmake)

# ============================================
# LLLIBX PRODUCTION LIBRARY
# ============================================

add_subdirectory(src)

# ============================================
# SINGLE-HEADER GENERATION
# ============================================

if(LLLIBX_GENERATE_HEADER)
    include(cmake/GenerateHeader.cmake)
endif()

# ============================================
# LIBRARY
# ============================================

add_library(
    linked_list STATIC
    src/linkedList.cpp
)

target_include_directories(
    linked_list
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(
    linked_list
    PUBLIC
        cxx_std_17
)

lllibx_set_project_warnings(linked_list)
lllibx_enable_sanitizers(linked_list)

# ============================================
# LEGACY APPLICATION
# ============================================

if(PROJECT_IS_TOP_LEVEL)
    add_executable(
        linked_list_app
        src/main.cpp
    )

    target_link_libraries(
        linked_list_app
        PRIVATE linked_list
    )

    lllibx_set_project_warnings(linked_list)
    lllibx_enable_sanitizers(linked_list)
endif()

# ============================================
# BENCHMARK CONFIGURATION VALIDATION
# ============================================

if(LLLIBX_BUILD_BENCHMARKS AND
   (LLLIBX_ENABLE_ASAN OR
    LLLIBX_ENABLE_UBSAN OR
    LLLIBX_ENABLE_TSAN))

    message(FATAL_ERROR
        "Benchmarks must be built without sanitizers."
    )

endif()

# ============================================
# DEVELOPMENT DEPENDENCIES
# ============================================

if(LLLIBX_BUILD_TESTS)
    enable_testing()
endif()

if(LLLIBX_BUILD_TESTS OR LLLIBX_BUILD_BENCHMARKS)
    include(cmake/Dependencies.cmake)
endif()

# ============================================
# TESTING
# ============================================

if(LLLIBX_BUILD_TESTS)
    add_subdirectory(tests)
endif()

# ============================================
# BENCHMARKS
# ============================================

if(LLLIBX_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
