#include<gtest/gtest.h>
#include<cstdint>
#include "Arx/arena.hpp"
using namespace Arx;
TEST(AlignmentTest,AlignsToEightBytes){
    Arena arena;
    void* ptr=arena.allocate(32,8);
    ASSERT_NE(ptr,nullptr);
    EXPECT_EQ(reinterpret_cast<std::uintptr_t>(ptr)%8,0u);
}
TEST(AlignmentTest,AlignsToSixteenBytes){
    Arena arena;
    void* ptr=arena.allocate(32,16);
    ASSERT_NE(ptr,nullptr);
    EXPECT_EQ(reinterpret_cast<std::uintptr_t>(ptr)%16,0u);
}
TEST(AlignmentTest,AlignsToSixtyFourBytes){
    Arena arena;
    void* ptr=arena.allocate(32,64);
    ASSERT_NE(ptr,nullptr);
    EXPECT_EQ(reinterpret_cast<std::uintptr_t>(ptr)%64,0u);
}
TEST(AlignmentTest,MultipleAllocationsRemainAligned){
    Arena arena;
    for(std::size_t i=0;i<100;++i){
        void* ptr=arena.allocate(24,32);
        ASSERT_NE(ptr,nullptr);
        EXPECT_EQ(reinterpret_cast<std::uintptr_t>(ptr)%32,0u);
    }
}
