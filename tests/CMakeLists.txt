# ============================================
# LINKED LIST TESTS
# ============================================

add_executable(
    linked_list_tests
    test_linked_list.cpp
)

target_link_libraries(
    linked_list_tests
    PRIVATE
        linked_list
        GTest::gtest_main
)

lllibx_set_project_warnings(linked_list)
lllibx_enable_sanitizers(linked_list)

include(GoogleTest)

gtest_discover_tests(linked_list_tests)

# ============================================
# C INTEGRATION TEST
# ============================================

add_executable(
    lllibx_test_version_c
    integration/test_version_c.c
    integration/version_helper.c
)

target_link_libraries(
    lllibx_test_version_c
    PRIVATE
        lllibx::lllibx
)

lllibx_set_project_warnings(lllibx_test_version_c)
lllibx_enable_sanitizers(lllibx_test_version_c)

add_test(
    NAME lllibx.integration.version_c
    COMMAND lllibx_test_version_c
)

# ============================================
# C++ INTEGRATION TEST
# ============================================

add_executable(
    lllibx_test_version_cpp
    integration/test_version_cpp.cpp
    integration/version_helper.cpp
)

target_link_libraries(
    lllibx_test_version_cpp
    PRIVATE
        lllibx::cpp
)

lllibx_set_project_warnings(lllibx_test_version_cpp)
lllibx_enable_sanitizers(lllibx_test_version_cpp)

add_test(
    NAME lllibx.integration.version_cpp
    COMMAND lllibx_test_version_cpp
)

# ============================================
# SINGLE-HEADER INTEGRATION TESTS
# ============================================

if(LLLIBX_GENERATE_HEADER)

    function(lllibx_add_single_header_test name)

        set(target "lllibx_test_${name}")

        add_executable(
            ${target}
            ${ARGN}
        )

        add_dependencies(
            ${target}
            lllibx_generate_header
        )

        target_include_directories(
            ${target}
            PRIVATE
                "${LLLIBX_GENERATED_HEADER_DIR}"
        )

        lllibx_set_project_warnings(${target})
        lllibx_enable_sanitizers(${target})

        add_test(
            NAME "lllibx.integration.${name}"
            COMMAND ${target}
        )

    endfunction()

    # Pure C
    lllibx_add_single_header_test(
        single_header_c
        integration/single_header_impl.c
        integration/test_single_header_c.c
    )

    # Pure C++
    lllibx_add_single_header_test(
        single_header_cpp
        integration/single_header_impl.cpp
        integration/test_single_header_cpp.cpp
    )

    # Mixed C and C++
    lllibx_add_single_header_test(
        single_header_mixed
        integration/single_header_impl.c
        integration/test_single_header_cpp.cpp
    )

    # Distribution consistency
    add_test(
        NAME lllibx.integration.header_reproducible
        COMMAND
            "${CMAKE_COMMAND}" -E compare_files
            "${LLLIBX_GENERATED_HEADER}"
            "${PROJECT_SOURCE_DIR}/dist/lllibx.h"
    )

endif()
