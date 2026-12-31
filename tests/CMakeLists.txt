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
