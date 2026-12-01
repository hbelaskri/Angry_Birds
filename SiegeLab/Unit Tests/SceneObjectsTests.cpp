#include <gtest/gtest.h>

#include "HeavyProjectile.h"
#include "PillarBlock.h"
#include "ProbeEntity.h"
#include "RecordingRegistrar.h"
#include "SceneObjects.h"
#include "StandardProjectile.h"

TEST(SceneObjects, GO01_CreateEntityReturnsLiveId)
{
    SceneObjects scene;
    const EntityId id = scene.createEntity<StandardProjectile>();

    EXPECT_TRUE(id.isValid());
    EXPECT_NE(scene.get(id), nullptr);
    EXPECT_EQ(scene.size(), 1u);
}

TEST(SceneObjects, GO02_EntityKnowsItsOwnId)
{
    SceneObjects scene;
    const EntityId id = scene.createEntity<HeavyProjectile>();

    ASSERT_NE(scene.get(id), nullptr);
    EXPECT_EQ(scene.get(id)->id(), id);
}

TEST(SceneObjects, GO03_DerivedDestructorRunsThroughBasePointer)
{
    int destroyed = 0;
    RecordingRegistrar registrar;
    SceneObjects scene;
    const EntityId id = scene.createEntity<ProbeEntity>(destroyed);

    scene.requestRemove(id);
    scene.flushRemovals(registrar);
    EXPECT_EQ(destroyed, 1);
}

TEST(SceneObjects, GO05_OldIdNeverResolvesToNewEntity)
{
    RecordingRegistrar registrar;
    SceneObjects scene;
    const EntityId old = scene.createEntity<StandardProjectile>();

    scene.requestRemove(old);
    scene.flushRemovals(registrar);
    const EntityId fresh = scene.createEntity<HeavyProjectile>();
    EXPECT_EQ(scene.get(old), nullptr);
    EXPECT_NE(scene.get(fresh), nullptr);
    EXPECT_NE(old, fresh);
}

TEST(SceneObjects, GO06_RemovalIsDeferredAndUnregistersFirst)
{
    RecordingRegistrar registrar;
    SceneObjects scene;
    const EntityId id = scene.createEntity<PillarBlock>();

    scene.requestRemove(id);
    scene.requestRemove(id);
    EXPECT_NE(scene.get(id), nullptr);
    EXPECT_EQ(scene.pendingRemovals(), 1u);
    scene.flushRemovals(registrar);
    ASSERT_EQ(registrar.removed.size(), 1u);
    EXPECT_EQ(registrar.removed[0], id);
    EXPECT_EQ(scene.get(id), nullptr);
}

TEST(SceneObjects, ClearUnregistersEveryEntity)
{
    RecordingRegistrar registrar;
    SceneObjects scene;

    scene.createEntity<StandardProjectile>();
    scene.createEntity<PillarBlock>();
    scene.clear(registrar);
    EXPECT_EQ(registrar.removed.size(), 2u);
    EXPECT_EQ(scene.size(), 0u);
}

TEST(SceneObjects, ConceptAcceptsOnlyConcreteEntities)
{
    static_assert(ConcreteEntity<StandardProjectile>);
    static_assert(ConcreteEntity<PillarBlock>);
    static_assert(!ConcreteEntity<Projectile>);
    static_assert(!ConcreteEntity<Block>);
    static_assert(!ConcreteEntity<int>);
    SUCCEED();
}
