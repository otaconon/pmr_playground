#include <pmr_playground/linked_lists/linked_list.h>
#include <pmr_playground/linked_lists/pool_linked_list.h>
#include <print>
#include <benchmark/benchmark.h>

constexpr uint32_t N = 1000;

static void BM_LinkedListPush(benchmark::State &state) {
  for (auto _ : state) {
    linked_list::List<uint32_t> list;
    for (uint32_t i = 0; i < N; i++) {
      list.push(i);
    }

    while (list.first != nullptr) {
      list.pop();
    }
  }
}

static void BM_PoolLinkedListPush(benchmark::State &state) {
  for (auto _ : state) {
    pool_linked_list::List<uint32_t, N + 5> list;
    for (uint32_t i = 0; i < N; i++) {
      list.push(i);
    }
    while (list.first != nullptr) {
      list.pop();
    }
  }

}

BENCHMARK(BM_LinkedListPush);
BENCHMARK(BM_PoolLinkedListPush);

BENCHMARK_MAIN();