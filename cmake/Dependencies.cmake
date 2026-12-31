# ============================================
# DEVELOPMENT DEPENDENCIES
# ============================================

include(FetchContent)

# ============================================
# GOOGLE TEST
# ============================================

if(LLLIBX_BUILD_TESTS AND NOT TARGET GTest::gtest_main)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG 063de7e9578f82b369302001269680b4b1553359
    )

    # GoogleTest v1.18.0
    set(BUILD_GMOCK OFF)
    set(INSTALL_GTEST OFF)
    set(GTEST_HAS_ABSL OFF)

    if(MSVC)
        set(gtest_force_shared_crt ON)
    endif()

    FetchContent_MakeAvailable(googletest)

endif()

# ============================================
# GOOGLE BENCHMARK
# ============================================

if(LLLIBX_BUILD_BENCHMARKS
   AND NOT TARGET benchmark::benchmark_main)

    FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG a6b4a9f00b36c19af9997d68a1cf6e0b5b3d032c
    )

    # Google Benchmark v1.10.0
    set(BENCHMARK_ENABLE_TESTING OFF)
    set(BENCHMARK_ENABLE_GTEST_TESTS OFF)
    set(BENCHMARK_ENABLE_INSTALL OFF)
    set(BENCHMARK_ENABLE_WERROR OFF)
    set(BENCHMARK_DOWNLOAD_DEPENDENCIES OFF)

    FetchContent_MakeAvailable(benchmark)

endif()
