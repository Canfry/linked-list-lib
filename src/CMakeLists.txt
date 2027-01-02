# ============================================
# LLLIBX C CORE
# ============================================

add_library(
    lllibx STATIC
    version.c
    status.c
    allocator.c
)

add_library(
    lllibx::lllibx ALIAS lllibx
)

target_include_directories(
    lllibx
    PUBLIC
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:include>"
)

target_compile_features(
    lllibx
    PUBLIC
        c_std_11
)

lllibx_set_project_warnings(lllibx)
lllibx_enable_sanitizers(lllibx)

# ============================================
# C++ INTERFACE
# ============================================

add_library(lllibx_cpp INTERFACE)

add_library(lllibx::cpp ALIAS lllibx_cpp)

target_link_libraries(
    lllibx_cpp
    INTERFACE
        lllibx
)

target_compile_features(
    lllibx_cpp
    INTERFACE
        cxx_std_17
)
