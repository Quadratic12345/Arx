
#include <gtest/gtest.h>

#include <vector>

#include "arena.hpp"

using namespace Arx;


// Object used to test destructor calls.
struct TestObject {

    int* counter;

    explicit TestObject(int* value)
        : counter(value) {}

    ~TestObject() noexcept {

        ++(*counter);
    }
};


// Test 1: Destructor called during reset.
TEST(DestructorTest, CallsDestructorOnReset) {

    Arena arena;

    int counter = 0;

    arena.make<TestObject>(&counter);

    EXPECT_EQ(counter, 0);

    arena.reset();

    EXPECT_EQ(counter, 1);
}


// Test 2: Destructor called during rewind.
TEST(DestructorTest, CallsDestructorOnRewind) {

    Arena arena;

    int counter = 0;

    auto checkpoint = arena.mark();

    arena.make<TestObject>(&counter);

    EXPECT_TRUE(arena.rewind(checkpoint));

    EXPECT_EQ(counter, 1);
}


// Test 3: Preserve objects before checkpoint.
TEST(DestructorTest, PreservesObjectsBeforeCheckpoint) {

    Arena arena;

    int counter = 0;

    arena.make<TestObject>(&counter);

    auto checkpoint = arena.mark();

    arena.make<TestObject>(&counter);

    EXPECT_TRUE(arena.rewind(checkpoint));

    EXPECT_EQ(counter, 1);

    arena.reset();

    EXPECT_EQ(counter, 2);
}


// Test 4: Destructors run in reverse order.
TEST(DestructorTest, CallsDestructorsInReverseOrder) {

    Arena arena;

    std::vector<int> order;

    struct OrderedObject {

        std::vector<int>* order;

        int id;

        OrderedObject(std::vector<int>* o, int i)
            : order(o), id(i) {}

        ~OrderedObject() noexcept {

            order->push_back(id);
        }
    };

    arena.make<OrderedObject>(&order, 1);

    arena.make<OrderedObject>(&order, 2);

    arena.make<OrderedObject>(&order, 3);

    arena.reset();

    ASSERT_EQ(order.size(), 3u);

    EXPECT_EQ(order[0], 3);

    EXPECT_EQ(order[1], 2);

    EXPECT_EQ(order[2], 1);
}


// Test 5: Destructor called when arena is destroyed.
TEST(DestructorTest, CallsDestructorOnArenaDestruction) {

    int counter = 0;

    {
        Arena arena;

        arena.make<TestObject>(&counter);

        EXPECT_EQ(counter, 0);
    }

    EXPECT_EQ(counter, 1);
}


// Test 6: Trivially destructible types work.
TEST(DestructorTest, SupportsTrivialTypes) {

    Arena arena;

    int* value = arena.make<int>(100);

    ASSERT_NE(value, nullptr);

    EXPECT_EQ(*value, 100);
}
