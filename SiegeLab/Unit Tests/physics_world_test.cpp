#include "pch.h"
#include <array>
#include <cstdint>
#include <optional>
#include "physics_world.h"
#include "EntityId.h"
#include "ObjectPool.h"
#include "SceneObjects.h"
#include "StandardProjectile.h"

namespace physics_world_tests
{
    void ConfigureBody(
        cyclone::RigidBody& _body,
        const cyclone::Vector3& _position,
        const cyclone::Vector3& _velocity,
        const cyclone::Vector3& _acceleration)
    {
        cyclone::Matrix3 inertia{};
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
    }

    void ConfigureSphere(
        cyclone::RigidBody& _body,
        cyclone::CollisionSphere& _sphere,
        const cyclone::Vector3& _position,
        const cyclone::Vector3& _velocity,
        const cyclone::Vector3& _acceleration)
    {
        ConfigureBody(_body, _position, _velocity, _acceleration);
        _sphere.body = &_body;
        _sphere.radius = 0.5;
        _sphere.calculateInternals();
    }

    void ConfigureGround(cyclone::CollisionPlane& _ground)
    {
        _ground.direction = cyclone::Vector3(0, 1, 0);
        _ground.offset = 0;
    }

    void CompareIntegration(
        physics::PhysicsWorld& _world,
        cyclone::RigidBody& _body,
        cyclone::CollisionSphere& _sphere)
    {
        for (int i = 0; i < 60; ++i)
        {
            _world.Step(1.0 / 60.0);
            _body.integrate(1.0 / 60.0);
            _sphere.calculateInternals();
        }
    }

    TEST(PhysicsWorld, RegisterBorrowsObject)
    {
        ObjectPool<StandardProjectile, 1> pool{};
        physics::PhysicsWorld world;
        const std::optional<EntityId> id = pool.create();
        ASSERT_TRUE(id.has_value());

        StandardProjectile* projectile = pool.get(*id);
        ASSERT_NE(projectile, nullptr);
        projectile->setId(*id);
        projectile->configurePhysics();
        const cyclone::RigidBody* address = &projectile->body();

        EXPECT_EQ(world.GetRegistrationCount(), 0);
        projectile->registerPhysics(world);
        EXPECT_EQ(world.GetRegistrationCount(), 1);
        world.unregisterObject(*id);
        EXPECT_EQ(world.GetRegistrationCount(), 0);

        ASSERT_NE(pool.get(*id), nullptr);
        EXPECT_EQ(pool.get(*id), projectile);
        EXPECT_EQ(&pool.get(*id)->body(), address);
    }

    TEST(PhysicsWorld, StepUsesCyclone)
    {
        const EntityId id{ 1, 1 };
        cyclone::RigidBody first_body{}, second_body{};
        cyclone::CollisionSphere first_sphere{}, second_sphere{};
        physics::PhysicsWorld world;

        ConfigureSphere(first_body, first_sphere,
            { 0, 20, 0 }, { 0, 0, 0 }, { 0, -9.81, 0 });
        ConfigureSphere(second_body, second_sphere,
            { 0, 20, 0 }, { 0, 0, 0 }, { 0, -9.81, 0 });

        world.registerSphere(id, first_body, first_sphere);
        CompareIntegration(world, second_body, second_sphere);

        EXPECT_LT((first_body.getPosition() -
            second_body.getPosition()).magnitude(), 0.0001);
        EXPECT_LT((first_body.getVelocity() -
            second_body.getVelocity()).magnitude(), 0.0001);
        EXPECT_NEAR(first_body.getVelocity().y, -9.81, 0.0001);
    }

    TEST(PhysicsWorld, RegisteredColliderIsUsed)
    {
        const EntityId id{ 1, 1 };
        cyclone::RigidBody body{};
        cyclone::CollisionSphere sphere{};
        cyclone::CollisionPlane ground{};
        physics::PhysicsWorld world;

        ConfigureSphere(body, sphere,
            { 0, 0.45, 0 }, { 0, 0, 0 }, { 0, 0, 0 });
        ConfigureGround(ground);
        world.registerSphere(id, body, sphere);
        world.RegisterPlane(ground);
        world.Step(1.0 / 60.0);
        EXPECT_GE(world.GetContactCount(), 1);

        world.unregisterObject(id);
        ConfigureSphere(body, sphere,
            { 0, 0.45, 0 }, { 0, 0, 0 }, { 0, 0, 0 });
        world.Step(1.0 / 60.0);
        EXPECT_EQ(world.GetContactCount(), 0);
    }

    TEST(PhysicsWorld, NoDoubleIntegrationAfterMerge)
    {
        const EntityId id{ 1, 1 };
        cyclone::RigidBody body{};
        cyclone::CollisionSphere sphere{};
        physics::PhysicsWorld world;

        ConfigureSphere(body, sphere,
            { 0, 10, 0 }, { 1, 0, 0 }, { 0, 0, 0 });
        world.registerSphere(id, body, sphere);

        for (int i = 0; i < 60; ++i)
        {
            world.Step(1.0 / 60.0);
        }

        EXPECT_NEAR(body.getPosition().x, 1.0, 0.001);
    }

    TEST(PhysicsWorld, UnregisterBeforeDeletion)
    {
        SceneObjects objects{};
        cyclone::CollisionPlane ground{};
        physics::PhysicsWorld world;
        const EntityId id = objects.createEntity<StandardProjectile>();
        ASSERT_TRUE(id.isValid());
        GameEntity* entity = objects.get(id);
        ASSERT_NE(entity, nullptr);
        entity->body().setPosition(0, 0.25, 0);
        entity->body().setAcceleration(0, 0, 0);
        ConfigureGround(ground);
        world.RegisterPlane(ground);
        objects.registerAll(world);
        world.Step(1.0 / 60.0);
        EXPECT_GE(world.GetContactCount(), 1);
        objects.requestRemove(id);
        EXPECT_NE(objects.get(id), nullptr);
        objects.flushRemovals(world);
        EXPECT_EQ(objects.get(id), nullptr);
        EXPECT_EQ(world.GetRegistrationCount(), 0);
        world.Step(1.0 / 60.0);
        EXPECT_EQ(world.GetContactCount(), 0);
    }

    void ConfigureBox(
        cyclone::RigidBody& _body,
        cyclone::CollisionBox& _box)
    {
        ConfigureBody(_body,
            { 0, -2, 0 }, { 0, 0, 0 }, { 0, 0, 0 });

        _box.body = &_body;
        _box.halfSize = cyclone::Vector3(0.5, 0.5, 0.5);
        _box.calculateInternals();
    }

    void CheckDetectorCapacity()
    {
        cyclone::RigidBody body{};
        cyclone::CollisionBox box{};
        cyclone::CollisionPlane ground{};
        cyclone::Contact contacts[6]{};
        cyclone::CollisionData data{};
        ConfigureBox(body, box);
        ConfigureGround(ground);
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

    void CheckWorldCapacity()
    {
        constexpr std::uint32_t kBodyCount = 26;
        std::array<cyclone::RigidBody, kBodyCount> bodies{};
        std::array<cyclone::CollisionSphere, kBodyCount> spheres{};
        physics::PhysicsWorld world;

        for (std::uint32_t i = 0; i < kBodyCount; ++i)
        {
            ConfigureSphere(bodies[i], spheres[i],
                { i * 0.01, 10, 0 }, { 0, 0, 0 }, { 0, 0, 0 });
            world.registerSphere({ i, 1 }, bodies[i], spheres[i]);
        }

        world.Step(1.0 / 60.0);
        EXPECT_EQ(world.GetContactCount(), 300);
        EXPECT_FALSE(world.IsCoverageComplete());
    }

    TEST(PhysicsWorld, ContactBufferNeverOverflows)
    {
        CheckDetectorCapacity();
        CheckWorldCapacity();
    }
}