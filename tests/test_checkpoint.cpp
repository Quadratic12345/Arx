#include<gtest/gtest.h>
#include "Arx/arena.hpp"
#include "Arx/checkpoint.hpp"
using namespace Arx;
TEST(CheckpointTest,RewindsToSavedPosition){
    Arena arena;
    arena.allocate(100);
    const auto before=arena.used();
    auto checkpoint=arena.mark();
    arena.allocate(300);
    EXPECT_GT(arena.used(),before);
    EXPECT_TRUE(arena.rewind(checkpoint));
    EXPECT_EQ(arena.used(),before);
}
TEST(CheckpointTest,SupprtsNestedCheckpoints){
    Arena arena;
    arena.allocate(100);
    auto first=arena.mark();
    arena.allocate(200);
    auto second=arena.mark();
    arena.allocate(300);
    EXPECT_TRUE(arena.rewind(second));
    EXPECT_TRUE(arena.rewind(first));
    EXPECT_EQ(arena.used(),100u);
}
TEST(CheckpointTest,RejectsCheckpointFromAnotherArena){
Arena first_arena;
Arena second_name;
auto checkpoint=first_arena.mark();
EXPECT_FALSE(second_arena.rewind(chekcpoint));
}
TEST(CheckpointTest,ResetInvalidatesOldCheckpoint){
    Arena arena;
    auto checkpoint=arena.mark();
    arena.reset();
    EXPECT_FALSE(arena.rewind(checkpoint));
}
