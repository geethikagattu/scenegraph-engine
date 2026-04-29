#include <benchmark/benchmark.h>
#include "Scene/Node.hpp"
#include "Memory/PoolAllocator.hpp"

using namespace SceneGraph;

static void BM_StandardAllocator(benchmark::State& state) {
    for (auto _ : state) {
        std::vector<Node*> nodes(state.range(0));
        for (auto& n : nodes) {
            n = new Node();
        }
        
        // Use them so compiler doesn't optimize away
        for (auto& n : nodes) {
            n->markDirty();
        }
        
        for (auto n : nodes) {
            delete n;
        }
    }
    state.SetComplexityN(state.range(0));
}

static void BM_PoolAllocator(benchmark::State& state) {
    PoolAllocator<Node> pool(state.range(0));
    
    for (auto _ : state) {
        std::vector<Node*> nodes(state.range(0));
        for (auto& n : nodes) {
            n = pool.allocate();
        }
        
        // Use them so compiler doesn't optimize away
        for (auto& n : nodes) {
            n->markDirty();
        }
        
        for (auto n : nodes) {
            pool.deallocate(n);
        }
    }
    state.SetComplexityN(state.range(0));
}

BENCHMARK(BM_StandardAllocator)->Range(8, 8<<10)->Complexity();
BENCHMARK(BM_PoolAllocator)->Range(8, 8<<10)->Complexity();

BENCHMARK_MAIN();
