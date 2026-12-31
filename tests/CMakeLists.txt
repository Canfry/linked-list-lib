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
