#include <gtest/gtest.h>

#include "Expect.h"
#include "HeavyProjectile.h"
#include "LocalWorld.h"
#include "RecordingRegistrar.h"
#include "StandardProjectile.h"

TEST(Projectile, PR01_StandardProfile)
{
    StandardProjectile shot;

    shot.configurePhysics();
    EXPECT_NEAR(1.0 / shot.body().getInverseMass(), 1.0, 1e-4);
    EXPECT_NEAR(shot.sphere().radius, 0.28, 1e-4);
}

TEST(Projectile, PR02_HeavyProfile)
{
    HeavyProjectile shot;

    shot.configurePhysics();
    EXPECT_NEAR(1.0 / shot.body().getInverseMass(), 2.0, 1e-4);
    EXPECT_NEAR(shot.sphere().radius, 0.36, 1e-4);
}

TEST(Projectile, PR03_FireSetsPositionAndVelocity)
{
    StandardProjectile shot;

    shot.configurePhysics();
    shot.fire(cyclone::Vector3(-8, 1, 0), cyclone::Vector3(16, 3, 0));
    expectVec(shot.body().getPosition(), -8, 1, 0);
    expectVec(shot.body().getVelocity(), 16, 3, 0);
}

TEST(Projectile, PR04_ColliderIsBoundToItsBodyAndRegistered)
{
    StandardProjectile shot;
    RecordingRegistrar registrar;

    shot.setId(EntityId{3, 1});
    shot.configurePhysics();
    shot.registerPhysics(registrar);
    EXPECT_EQ(shot.sphere().body, &shot.body());
    ASSERT_EQ(registrar.spheres.size(), 1u);
    EXPECT_EQ(registrar.spheres[0], shot.id());
    EXPECT_EQ(registrar.sphereColliders[0], &shot.sphere());
}

TEST(Projectile, PR05_FallsAndRestsOnGround)
{
    StandardProjectile shot;
    LocalWorld world;

    shot.configurePhysics();
    shot.fire(cyclone::Vector3(0, 2, 0), cyclone::Vector3(0, 0, 0));
    world.add(shot.body(), shot.sphere());
    world.run(300, 1.0 / 60.0);
    EXPECT_NEAR(shot.body().getPosition().y, 0.28, 0.05);
    EXPECT_LT(shot.body().getVelocity().magnitude(), 0.2);
}

TEST(Projectile, PR06_TransformComesFromCyclone)
{
    StandardProjectile shot;
    float m[16];

    shot.configurePhysics();
    shot.fire(cyclone::Vector3(1, 2, 3), cyclone::Vector3(0, 0, 0));
    shot.body().setOrientation(
        cyclone::Quaternion(0.70710678, 0, 0, 0.70710678));
    shot.body().calculateDerivedData();
    shot.glTransform(m);
    EXPECT_NEAR(m[12], 1, 1e-4);
    EXPECT_NEAR(m[13], 2, 1e-4);
    EXPECT_NEAR(m[14], 3, 1e-4);
    EXPECT_NEAR(m[0], 0, 1e-4);
    EXPECT_NEAR(m[1], 1, 1e-4);
    EXPECT_NEAR(m[4], -1, 1e-4);
    EXPECT_NEAR(m[15], 1, 1e-4);
}
