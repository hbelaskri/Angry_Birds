#include "pch.h"
#include "physics_world.h"

TEST(PhysicsWorld, RegisterBorrowsObject)
{
	cyclone::RigidBody body{};
	cyclone::CollisionSphere sphere{};

	sphere.body = &body;
	sphere.radius = 0.5;

	physics::PhysicsWorld world;

	EXPECT_EQ(world.GetRegistrationCount(), 0);

	world.RegisterSphere(body, sphere);

	EXPECT_EQ(world.GetRegistrationCount(), 1);

	world.UnregisterObject(body);

	EXPECT_EQ(world.GetRegistrationCount(), 0);

	body.setMass(2.0);

	EXPECT_EQ(sphere.body, &body);
	EXPECT_DOUBLE_EQ(body.getMass(), 2.0);
}