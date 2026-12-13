
cmake_minimum_required(VERSION 3.20)

project(LinkedList LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ============================================
# ADDRESS SANITIZER
# ============================================

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

if(ENABLE_ASAN)
    message(STATUS "AddressSanitizer enabled")

    add_compile_options(
        -fsanitize=address
        -fno-omit-frame-pointer
        -g
    )

    add_link_options(
        -fsanitize=address
    )
endif()

# Download GoogleTest locally into this project's build directory
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG 03597a01ee50ed33e9dfd640b249b4be3799d395
)

# We only need GoogleTest, not GoogleMock
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

# Do not install GoogleTest
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Your linked-list library
add_library(linked_list
    src/LinkedList.cpp
)

target_include_directories(linked_list
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Add executable
add_executable(linked_list_app
    src/main.cpp
)

target_link_libraries(linked_list_app
    PRIVATE linked_list
)

# Testing
enable_testing()

add_executable(linked_list_tests
    tests/test_linked_list.cpp
)

target_link_libraries(linked_list_tests
    PRIVATE
        linked_list
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(linked_list_tests)
