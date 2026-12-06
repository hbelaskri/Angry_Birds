#include <gtest/gtest.h>

#include "CubeBlock.h"
#include "Expect.h"
#include "LocalWorld.h"
#include "PillarBlock.h"
#include "RecordingRegistrar.h"

class BlocksTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        pillar.configurePhysics();
        cube.configurePhysics();
    }

    PillarBlock pillar;
    CubeBlock cube;
};

TEST_F(BlocksTest, CO01_PillarProfile)
{
    EXPECT_NEAR(1.0 / pillar.body().getInverseMass(), 3.0, 1e-4);
    expectVec(pillar.box().halfSize, 0.5, 1.5, 0.5);
    expectVec(pillar.body().getPosition(), 0, 1.5, 0);
}

TEST_F(BlocksTest, CO02_CubeProfileAndTouchWithoutOverlap)
{
    const double pillarTop = pillar.body().getPosition().y
        + pillar.box().halfSize.y;
    const double cubeBottom = cube.body().getPosition().y
        - cube.box().halfSize.y;

    EXPECT_NEAR(1.0 / cube.body().getInverseMass(), 1.5, 1e-4);
    expectVec(cube.box().halfSize, 0.5, 0.5, 0.5);
    EXPECT_NEAR(pillarTop, cubeBottom, 1e-4);
}

TEST_F(BlocksTest, CO03_StackStaysAtRestFor780Ticks)
{
    LocalWorld world;

    world.add(pillar.body(), pillar.box());
    world.add(cube.body(), cube.box());
    world.run(780, 1.0 / 60.0);
    EXPECT_NEAR(pillar.body().getPosition().y, 1.5, 0.05);
    EXPECT_NEAR(pillar.body().getPosition().x, 0.0, 0.15);
    EXPECT_NEAR(cube.body().getPosition().y, 3.5, 0.05);
    EXPECT_NEAR(cube.body().getPosition().x, 0.0, 0.15);
    EXPECT_NEAR(cube.body().getPosition().z, 0.0, 0.15);
    EXPECT_GT(cube.body().getOrientation().r, 0.99);
}

TEST_F(BlocksTest, GO04_BlocksRegisterTheirOwnBoxes)
{
    RecordingRegistrar registrar;

    pillar.setId(EntityId{0, 0});
    cube.setId(EntityId{1, 0});
    pillar.registerPhysics(registrar);
    cube.registerPhysics(registrar);
    ASSERT_EQ(registrar.boxes.size(), 2u);
    EXPECT_EQ(registrar.boxColliders[0], &pillar.box());
    EXPECT_EQ(registrar.boxColliders[1], &cube.box());
    EXPECT_EQ(pillar.box().body, &pillar.body());
    EXPECT_EQ(cube.box().body, &cube.body());
}
