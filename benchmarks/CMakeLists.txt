# ============================================
# LLIBX BENCHMARKS
# ============================================

add_executable(
    lllibx_benchmarks
    bench_legacy_search.cpp
)

target_link_libraries(
    lllibx_benchmarks
    PRIVATE
        linked_list
        benchmark::benchmark_main
)

lllibx_set_project_warnings(lllibx_benchmarks)
