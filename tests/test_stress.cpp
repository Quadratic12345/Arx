#include<gtest/gtest.h>
#include<vector>
#include<cstring>
#include "Arx/arena.hpp"
using namespace Arx;
TEST(StressTest,HandlesManyAllocations){
    Arena arena;
    std::vector<void*>pointers;
    for(int i=0;i<10000;i++){
        void*ptr=arena.allocate(32);
        ASSERT_NE(ptr,nullptr);
        pointers.push_back(ptr);
    }
    EXPECT_EQ(pointers.size(),10000u);
}
TEST(StressTest,AllocationsDoNotOverlap){
    Arena arena;
    constexpr std::size_t block_size=64;
    constexpr std::size_t count=1000;
    std::vector<void*> pointers;
    for(std::size_t i=0;i<count;++i){
        pointers.push_back(arena.allocate(block_size));
    }
    for(std::size_t i=0;i<count;++i){
        ASSERT_NE(pointers[i],nullptr);
        for(std::size_t i=0;i<count;++i){
            ASSERT_NE(pointers[i],nullptr);
            for(std::size_t j=i+1;j<count;++j){
                auto a=reinterpret_cast<std::uintptr_t>(pointers[i]);
                auto b=reinterpret_cast<std::uintptr_t>(pointers[j]);
                EXPECT_TRUE(a+block_size<=b || b+block_size<=a);
            }
        }
    }
    TEST(StressTest,MemoryCanBeReusedAfterReset){
        Arena arena;
        for(int i=0;i<1000;++i){
            ASSERT_NE(arena.allocate(128),nullptr);
        }
        arena.reset();
        EXPECT_EQ(arena.used(),0u);
        for(int i=0;i<1000;++i){
            ASSERT_NE(arena.allocate(128),nullptr);
        }
    }
