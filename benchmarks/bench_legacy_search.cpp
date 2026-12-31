#include "LinkedList.hpp"

#include <benchmark/benchmark.h>

static void bench_search_last(benchmark::State& state) {
    LinkedList list;

    const int size = static_cast<int>(state.range(0));

    for (int i = 0; i < size; ++i) {
        list.append(i);
    }

    const int search_value = size - 1;

    for ([[maybe_unused]] auto iteration : state) {
        bool found = list.search(search_value);

        benchmark::DoNotOptimize(found);
    }
}

BENCHMARK(bench_search_last)->RangeMultiplier(4)->Range(64, 4096);
