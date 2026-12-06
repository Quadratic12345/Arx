#include<chrono>
#include<cstddef>
#include<iostream>
#include<memory>
#include<vector>
#include "Arx/arena.hpp"
using namespace Arx;
constexpr std::size_t ALLOCATION_COUNT=100000;
constexpr std::size_t ALLOCATION_SIZE=64;
int main(){
    using Clock=std::chrono::steady_clock;
    auto heap_start=Clock::now();
    std::vector<std::unique_ptr<std::byte[]>>heap_blocks;
    heap_blocks.reserve(ALLOCATION_COUNT);
    for(std::size_t i=0;i<ALLOCATION_COUNT;++i){
        heap_blocks.push_back(std::make_unique<std::byte[]>(ALLOCATION_SIZE)
        );
    }
    auto heap_end=Clock::now();
    auto heap_time=std::chrono::duration_cast<std::chrono::microseconds>(head_end-head_start).count();
    Arena arena;
    auto arena_start=Clock::now();
    for(std::size_t i=0;i<ALLOCATION_COUNT;++i){
        arena.allocate(ALLOCATION_SIZE);
    }
    auto arena_end=Clock::now();
    auto arena_time=std::chrono::duration_cast<std::chrono::microseconds>(arena_end-arena_start).count();
    std::cout<<"Arx Benchmark\n";
    std::cout << "Allocations: " << ALLOCATION_COUNT << '\n';
       std::cout << "Allocation size: " << ALLOCATION_SIZE << " bytes\n\n";

       std::cout << "Heap allocation: "
                 << heap_time << " microseconds\n";

       std::cout << "Arena allocation: "
                 << arena_time << " microseconds\n";

       if (arena_time > 0) {
           std::cout << "Speedup: "
                     << static_cast<double>(heap_time) / arena_time
                     << "x\n";
       }

       std::cout << "\nArena memory used: "
                 << arena.used() << " bytes\n";

       return 0;
   }
