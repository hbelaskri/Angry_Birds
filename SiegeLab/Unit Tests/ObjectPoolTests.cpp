#include <gtest/gtest.h>

#include "ObjectPool.h"

TEST(ObjectPool, P01_CreateStoresAndReturnsValue)
{
    ObjectPool<int, 3> pool;
    const std::optional<EntityId> id = pool.create(42);

    ASSERT_TRUE(id.has_value());
    ASSERT_NE(pool.get(*id), nullptr);
    EXPECT_EQ(*pool.get(*id), 42);
    EXPECT_EQ(pool.size(), 1u);
}

TEST(ObjectPool, P02_StaleIdIsRejectedAfterRecycle)
{
    ObjectPool<int, 1> pool;
    const EntityId first = *pool.create(1);

    EXPECT_TRUE(pool.destroy(first));
    const EntityId second = *pool.create(2);
    EXPECT_EQ(first.slot, second.slot);
    EXPECT_NE(first, second);
    EXPECT_EQ(pool.get(first), nullptr);
    EXPECT_FALSE(pool.destroy(first));
    EXPECT_EQ(*pool.get(second), 2);
}

TEST(ObjectPool, P03_CreateFailsWhenFull)
{
    ObjectPool<int, 2> pool;

    EXPECT_TRUE(pool.create(1).has_value());
    EXPECT_TRUE(pool.create(2).has_value());
    EXPECT_FALSE(pool.create(3).has_value());
    EXPECT_EQ(pool.size(), 2u);
}

TEST(ObjectPool, P04_LiveAddressesStayStable)
{
    ObjectPool<int, 4> pool;
    const EntityId a = *pool.create(1);
    const EntityId b = *pool.create(2);
    const int* before = pool.get(a);

    pool.destroy(b);
    pool.create(3);
    EXPECT_EQ(pool.get(a), before);
}

TEST(ObjectPool, P05_ClearInvalidatesEveryId)
{
    ObjectPool<int, 3> pool;
    const EntityId a = *pool.create(1);
    const EntityId b = *pool.create(2);
    int visited = 0;

    pool.forEach([&visited](EntityId, int&) { ++visited; });
    EXPECT_EQ(visited, 2);
    pool.clear();
    EXPECT_EQ(pool.size(), 0u);
    EXPECT_EQ(pool.get(a), nullptr);
    EXPECT_EQ(pool.get(b), nullptr);
}
