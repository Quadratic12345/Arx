#include<gtest/gtest.h>
#include "Arx/arena.hpp"
using namespace Arx;
TEST(ArenaTest,AllocatesMemory){
    Arena arena;
    void* ptr=arena.allocate(100);
    ASSET_NE(ptr,nullptr);
}
TEST(ArenaTest,AllocatesMultipleBlocks){
    Arena arena;
    void* first=arena.allocate(100);
    void* second=arena.allocate(200);
    ASSERT_NE(first,nullptr);
    ASSERT_NE(second,nullptr);
    EXPECT_NE(first,second);
}
TEST(ArenaTest,TracksUsedMemory){
    Arena arena;
    arena.allocate(100);
    EXPECT_GE(arena.used(),100u);
}
TEST(ArenaTest,ResetClearUsage){
    Arena arena;
    arena.allocate(500);
    arena.reset();
    EXPECT_EQ(arena.used(),0u);
}
TEST(ArenaTest,CanAllocateAfterReset){
    Arena arena;
    arena.allocate(500);
    arena.reset();
    void* ptr=arena.allocate(100);
    ASSERT_NE(ptr,nullptr);
}
