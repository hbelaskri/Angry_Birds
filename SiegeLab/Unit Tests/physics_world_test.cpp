#include "pch.h"
#include "physics_world.h"

namespace physics_world_tests
{
    void ConfigureSphere(
        cyclone::RigidBody& _body,
        cyclone::CollisionSphere& _sphere,
        const cyclone::Vector3& _position,
        const cyclone::Vector3& _velocity,
        const cyclone::Vector3& _acceleration)
    {
        cyclone::Matrix3 inertia;
        inertia.setDiagonal(0.1, 0.1, 0.1);

        _body.setMass(1.0);
        _body.setInertiaTensor(inertia);
        _body.setPosition(_position);
        _body.setOrientation(1, 0, 0, 0);
        _body.setVelocity(_velocity);
        _body.setRotation(0, 0, 0);
        _body.setAcceleration(_acceleration);
        _body.setDamping(1.0, 1.0);
        _body.setCanSleep(false);
        _body.setAwake(true);
        _body.clearAccumulators();
        _body.calculateDerivedData();

        _sphere.body = &_body;
        _sphere.radius = 0.5;
        _sphere.calculateInternals();
    }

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

    TEST(PhysicsWorld, StepUsesCyclone)
    {
        cyclone::RigidBody first_body{}, second_body{};
        cyclone::CollisionSphere first_sphere{}, second_sphere{};
        physics::PhysicsWorld world;

        ConfigureSphere(first_body, first_sphere,
            { 0, 20, 0 }, { 0, 0, 0 }, { 0, -9.81, 0 });
        ConfigureSphere(second_body, second_sphere,
            { 0, 20, 0 }, { 0, 0, 0 }, { 0, -9.81, 0 });

        world.RegisterSphere(first_body, first_sphere);

        for (int i = 0; i < 60; ++i)
        {
            world.Step(1.0 / 60.0);
            second_body.integrate(1.0 / 60.0);
            second_sphere.calculateInternals();
        }

        EXPECT_LT((first_body.getPosition() -
            second_body.getPosition()).magnitude(), 0.0001);
        EXPECT_LT((first_body.getVelocity() -
            second_body.getVelocity()).magnitude(), 0.0001);
        EXPECT_NEAR(first_body.getVelocity().y, -9.81, 0.0001);
    }

    TEST(PhysicsWorld, RegisteredColliderIsUsed)
    {
        cyclone::RigidBody body{};
        cyclone::CollisionSphere sphere{};
        cyclone::CollisionPlane ground{};
        physics::PhysicsWorld world;

        ConfigureSphere(body, sphere,
            { 0, 0.45, 0 }, { 0, 0, 0 }, { 0, 0, 0 });

        ground.direction = cyclone::Vector3(0, 1, 0);
        ground.offset = 0;

        world.RegisterSphere(body, sphere);
        world.RegisterPlane(ground);

        world.Step(1.0 / 60.0);

        EXPECT_GE(world.GetContactCount(), 1);

        world.UnregisterObject(body);

        ConfigureSphere(body, sphere,
            { 0, 0.45, 0 }, { 0, 0, 0 }, { 0, 0, 0 });

        world.Step(1.0 / 60.0);

        EXPECT_EQ(world.GetContactCount(), 0);
    }

    TEST(PhysicsWorld, NoDoubleIntegrationAfterMerge)
    {
        cyclone::RigidBody body{};
        cyclone::CollisionSphere sphere{};
        physics::PhysicsWorld world;

        ConfigureSphere(body, sphere,
            { 0, 10, 0 }, { 1, 0, 0 }, { 0, 0, 0 });

        world.RegisterSphere(body, sphere);

        for (int i = 0; i < 60; ++i)
        {
            world.Step(1.0 / 60.0);
        }

        EXPECT_NEAR(body.getPosition().x, 1.0, 0.001);
    }

    TEST(PhysicsWorld, UnregisterBeforeDeletion)
    {
        physics::PhysicsWorld world;
        cyclone::CollisionPlane ground{};

        ground.direction = cyclone::Vector3(0, 1, 0);
        ground.offset = 0;
        world.RegisterPlane(ground);

        {
            cyclone::RigidBody body{};
            cyclone::CollisionSphere sphere{};

            ConfigureSphere(body, sphere,
                { 0, 0.45, 0 }, { 0, 0, 0 }, { 0, 0, 0 });

            world.RegisterSphere(body, sphere);
            world.Step(1.0 / 60.0);

            ASSERT_GE(world.GetContactCount(), 1);
            world.UnregisterObject(body);
        }

        EXPECT_EQ(world.GetRegistrationCount(), 0);

        world.Step(1.0 / 60.0);

        EXPECT_EQ(world.GetContactCount(), 0);
    }

    void ConfigureBox(
        cyclone::RigidBody& _body,
        cyclone::CollisionBox& _box)
    {
        _body.setPosition(0, -2, 0);
        _body.setOrientation(1, 0, 0, 0);
        _body.calculateDerivedData();

        _box.body = &_body;
        _box.halfSize = cyclone::Vector3(0.5, 0.5, 0.5);
        _box.calculateInternals();
    }

    TEST(PhysicsWorld, ContactBufferNeverOverflows)
    {
        cyclone::RigidBody body{};
        cyclone::CollisionBox box{};
        cyclone::CollisionPlane ground{};
        cyclone::Contact contacts[6]{};
        cyclone::CollisionData data{};

        ConfigureBox(body, box);
        ground.direction = cyclone::Vector3(0, 1, 0);
        ground.offset = 0;
        contacts[4].penetration = 12345;
        contacts[5].penetration = 67890;
        data.contactArray = contacts;
        data.reset(4);

        EXPECT_EQ(cyclone::CollisionDetector::boxAndHalfSpace(
            box, ground, &data), 4u);
        EXPECT_EQ(data.contactCount, 4u);
        EXPECT_EQ(data.contactsLeft, 0);
        EXPECT_EQ(cyclone::CollisionDetector::boxAndHalfSpace(
            box, ground, &data), 0u);
        EXPECT_EQ(contacts[4].penetration, 12345);
        EXPECT_EQ(contacts[5].penetration, 67890);
    }
}