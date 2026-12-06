#include "pch.h"
#include "physics_world.h"
#include "collision_event_generator.h"
#include "collision_event_dispatcher.h"
#include <vector>
#include <cstdint>
#include "EntityId.h"
#include "contact_snapshot.h"
#include "collision_event.h"
#include "i_collision_listener.h"
#include "cyclone/collide_fine.h"

namespace collision_event_tests
{
    using physics::CollisionEvent;
    using physics::CollisionEventType;
    using physics::CollisionEventGenerator;
    using physics::ContactSnapshot;
    using physics::kWorldGround;

    constexpr EntityId kA{ 1, 1 };
    constexpr EntityId kB{ 2, 1 };
    constexpr EntityId kC{ 3, 1 };
    constexpr cyclone::real kDt = 1.0 / 60.0;

    class CountingListener : public physics::ICollisionListener
    {
    public:
        void OnCollision(const CollisionEvent& _event) override
        {
            m_events.push_back(_event);
        }

        const std::vector<CollisionEvent>& GetEvents() const
        {
            return m_events;
        }

    private:
        std::vector<CollisionEvent> m_events{};
    };

    ContactSnapshot MakeContact(
        EntityId _first,
        EntityId _second,
        cyclone::real _speed)
    {
        return {
            .first = _first,
            .second = _second,
            .point = { 1, 1, 0 },
            .normal = { -1, 0, 0 },
            .closing_speed = _speed
        };
    }

    void CheckEvent(
        const std::vector<CollisionEvent>& _events,
        CollisionEventType _type,
        std::uint64_t _step)
    {
        ASSERT_EQ(_events.size(), 1u);
        EXPECT_EQ(_events[0].type, _type);
        EXPECT_EQ(_events[0].step_index, _step);
    }

    void ConfigureBody(
        cyclone::RigidBody& _body,
        cyclone::real _mass,
        const cyclone::Matrix3& _inertia,
        const cyclone::Vector3& _position)
    {
        _body.setMass(_mass);
        _body.setInertiaTensor(_inertia);
        _body.setPosition(_position);
        _body.setOrientation(1, 0, 0, 0);
        _body.setVelocity(0, 0, 0);
        _body.setRotation(0, 0, 0);
        _body.setAcceleration(0, 0, 0);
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
        const cyclone::Vector3& _velocity)
    {
        cyclone::Matrix3 inertia{};
        inertia.setDiagonal(0.1, 0.1, 0.1);
        ConfigureBody(_body, 1.0, inertia, _position);
        _body.setVelocity(_velocity);
        _sphere.body = &_body;
        _sphere.radius = 0.5;
        _sphere.calculateInternals();
    }

    void ConfigureBox(
        cyclone::RigidBody& _body,
        cyclone::CollisionBox& _box,
        cyclone::real _mass,
        const cyclone::Vector3& _position,
        const cyclone::Vector3& _half_size)
    {
        cyclone::Matrix3 inertia{};
        inertia.setBlockInertiaTensor(_half_size, _mass);
        ConfigureBody(_body, _mass, inertia, _position);
        _body.setAcceleration(0, -9.81, 0);
        _body.setDamping(0.98, 0.85);
        _box.body = &_body;
        _box.halfSize = _half_size;
        _box.calculateInternals();
    }

    void ConfigureGround(cyclone::CollisionPlane& _ground)
    {
        _ground.direction = cyclone::Vector3(0, 1, 0);
        _ground.offset = 0;
    }

    void Simulate(
        physics::PhysicsWorld& _world,
        int _steps)
    {
        for (int i = 0; i < _steps; ++i)
        {
            _world.Step(kDt);
        }
    }

    TEST(CollisionEvent, ContactProducesEnter)
    {
        CollisionEventGenerator generator;
        const auto contact = MakeContact(kA, kB, 4.0);
        const auto events = generator.ProcessStep(
            { contact }, 12, true);

        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first, kA);
        EXPECT_EQ(events[0].second, kB);
        EXPECT_NEAR(events[0].impact_speed, 4.0, 0.001);
        EXPECT_EQ(events[0].step_index, 12u);
        EXPECT_EQ(events[0].point.x, 1);
        EXPECT_EQ(events[0].point.y, 1);
        EXPECT_EQ(events[0].point.z, 0);
        EXPECT_EQ(events[0].normal.x, -1);
        EXPECT_EQ(events[0].normal.y, 0);
        EXPECT_EQ(events[0].normal.z, 0);
    }

    TEST(CollisionEvent, NoContactProducesNoEvent)
    {
        CollisionEventGenerator generator;

        for (std::uint64_t step = 1; step <= 10; ++step)
        {
            EXPECT_TRUE(
                generator.ProcessStep({}, step, true).empty());
        }
    }

    TEST(CollisionEvent, FourContactsGiveOnePair)
    {
        CollisionEventGenerator generator;
        std::vector<ContactSnapshot> contacts{
            MakeContact(kA, kWorldGround, 1.0),
            MakeContact(kA, kWorldGround, 2.0),
            MakeContact(kA, kWorldGround, 4.0),
            MakeContact(kA, kWorldGround, 3.0)
        };

        contacts[2].point = cyclone::Vector3(2, 1, 0);
        const auto events = generator.ProcessStep(
            contacts, 8, true);

        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first, kA);
        EXPECT_EQ(events[0].second, kWorldGround);
        EXPECT_EQ(events[0].impact_speed, 4.0);
        EXPECT_EQ(events[0].point.x, 2);
        EXPECT_EQ(events[0].point.y, 1);
        EXPECT_EQ(events[0].point.z, 0);
    }

    TEST(CollisionEvent, EnterThenExitOnly)
    {
        CollisionEventGenerator generator;
        const auto impact = MakeContact(kA, kB, 4.0);
        const auto quiet = MakeContact(kA, kB, 0.05);

        CheckEvent(generator.ProcessStep({ impact }, 1, true),
            CollisionEventType::kEnter, 1);

        EXPECT_TRUE(generator.ProcessStep(
            { quiet }, 2, true).empty());
        EXPECT_TRUE(generator.ProcessStep(
            { quiet }, 3, true).empty());

        CheckEvent(generator.ProcessStep({ quiet }, 4, true),
            CollisionEventType::kExit, 4);

        EXPECT_TRUE(generator.ProcessStep({}, 5, true).empty());
        EXPECT_TRUE(generator.ProcessStep({}, 6, true).empty());
    }

    TEST(CollisionEvent, PairOrderingIsStable)
    {
        CollisionEventGenerator generator;
        const auto first = MakeContact(kA, kB, 4.0);
        auto second = MakeContact(kB, kA, 4.0);
        second.normal = cyclone::Vector3(1, 0, 0);

        const auto events = generator.ProcessStep(
            { first }, 1, true);

        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first, kA);
        EXPECT_EQ(events[0].second, kB);
        EXPECT_EQ(events[0].normal.x, -1);

        EXPECT_TRUE(generator.ProcessStep(
            { second }, 2, true).empty());
    }

    TEST(CollisionEvent, GroundHasNoBodyPointer)
    {
        const EntityId id{ 4, 2 };
        cyclone::RigidBody body{};
        cyclone::CollisionSphere sphere{};
        cyclone::CollisionPlane ground{};
        CountingListener listener;
        physics::PhysicsWorld world;
        ConfigureSphere(body, sphere, { 0, 0.45, 0 }, { 0, -3, 0 });
        ConfigureGround(ground);
        world.registerSphere(id, body, sphere);
        world.RegisterPlane(ground);
        world.Subscribe(listener);
        world.Step(kDt);
        const auto& events = listener.GetEvents();
        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first, id);
        EXPECT_EQ(events[0].second, kWorldGround);
        EXPECT_NEAR(events[0].impact_speed, 3.0, 0.001);
    }

    TEST(CollisionEvent, ResetInvalidatesPreviousPairs)
    {
        CollisionEventGenerator generator;
        const EntityId new_a{ 1, 2 };
        const EntityId new_b{ 2, 2 };

        CheckEvent(generator.ProcessStep(
            { MakeContact(kA, kB, 4.0) }, 1, true),
            CollisionEventType::kEnter, 1);

        generator.Reset();

        const auto events = generator.ProcessStep(
            { MakeContact(new_a, new_b, 4.0) }, 1, true);

        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first, new_a);
        EXPECT_EQ(events[0].second, new_b);
        EXPECT_TRUE(generator.ProcessStep(
            { MakeContact(new_a, new_b, 4.0) }, 2, true).empty());
    }

    TEST(CollisionEvent, RealCycloneContactIsPublished)
    {
        cyclone::RigidBody first_body{}, second_body{};
        cyclone::CollisionSphere first_sphere{}, second_sphere{};
        CountingListener listener;
        physics::PhysicsWorld world;
        ConfigureSphere(first_body, first_sphere, { 0, 1, 0 }, { 0, 0, 2 });
        ConfigureSphere(second_body, second_sphere,
            { 0, 1, 0.8 }, { 0, 0, -1 });
        world.registerSphere(kA, first_body, first_sphere);
        world.registerSphere(kB, second_body, second_sphere);
        world.Subscribe(listener);
        world.Step(kDt);
        EXPECT_GE(world.GetContactCount(), 1);
        const auto& events = listener.GetEvents();
        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first, kA);
        EXPECT_EQ(events[0].second, kB);
        EXPECT_NEAR(events[0].impact_speed, 3.0, 0.01);
    }

    TEST(CollisionEvent, DispatcherNotifiesSubscribers)
    {
        CountingListener first, second;
        physics::CollisionEventDispatcher dispatcher;
        dispatcher.Subscribe(first);
        dispatcher.Subscribe(second);

        CollisionEvent event{};
        event.type = CollisionEventType::kEnter;
        dispatcher.Dispatch({ event });

        EXPECT_EQ(first.GetEvents().size(), 1u);
        EXPECT_EQ(second.GetEvents().size(), 1u);

        dispatcher.Unsubscribe(second);
        event.type = CollisionEventType::kExit;
        dispatcher.Dispatch({ event });

        ASSERT_EQ(first.GetEvents().size(), 2u);
        EXPECT_EQ(second.GetEvents().size(), 1u);
        EXPECT_EQ(first.GetEvents()[1].type,
            CollisionEventType::kExit);
    }

    TEST(CollisionEvent, RestingStackIsSilent)
    {
        CollisionEventGenerator generator;
        const EntityId fourth{ 4, 1 };

        const std::vector<ContactSnapshot> contacts{
            MakeContact(kA, kWorldGround, 0.05),
            MakeContact(kA, kB, 0.05),
            MakeContact(kB, kC, 0.05),
            MakeContact(kC, fourth, 0.05)
        };

        for (std::uint64_t step = 1; step <= 600; ++step)
        {
            EXPECT_TRUE(generator.ProcessStep(
                contacts, step, true).empty());
        }
    }

    TEST(CollisionEvent, SubthresholdContactNeverExits)
    {
        CollisionEventGenerator generator;
        const auto contact = MakeContact(kA, kB, 0.99);

        for (std::uint64_t step = 1; step <= 3; ++step)
        {
            EXPECT_TRUE(generator.ProcessStep(
                { contact }, step, true).empty());
        }

        EXPECT_TRUE(generator.ProcessStep({}, 4, true).empty());
        EXPECT_TRUE(generator.ProcessStep({}, 5, true).empty());
    }

    TEST(CollisionEvent, ReimpactWhileStillTouching)
    {
        CollisionEventGenerator generator;
        const auto impact = MakeContact(kA, kB, 4.0);
        const auto quiet = MakeContact(kA, kB, 0.05);
        const auto reimpact = MakeContact(kA, kB, 5.0);
        CheckEvent(generator.ProcessStep({ impact }, 1, true),
            CollisionEventType::kEnter, 1);
        EXPECT_TRUE(generator.ProcessStep(
            { quiet }, 2, true).empty());
        EXPECT_TRUE(generator.ProcessStep(
            { quiet }, 3, true).empty());
        CheckEvent(generator.ProcessStep({ quiet }, 4, true),
            CollisionEventType::kExit, 4);
        EXPECT_TRUE(generator.ProcessStep(
            { quiet }, 5, true).empty());
        CheckEvent(generator.ProcessStep({ reimpact }, 6, true),
            CollisionEventType::kEnter, 6);
        EXPECT_TRUE(generator.ProcessStep({}, 7, true).empty());
        CheckEvent(generator.ProcessStep({}, 8, true),
            CollisionEventType::kExit, 8);
    }

    TEST(CollisionEvent, OneMissingStepDoesNotExit)
    {
        CollisionEventGenerator generator;
        const auto impact = MakeContact(kA, kB, 4.0);
        const auto quiet = MakeContact(kA, kB, 0.05);

        CheckEvent(generator.ProcessStep({ impact }, 1, true),
            CollisionEventType::kEnter, 1);

        EXPECT_TRUE(generator.ProcessStep({}, 2, true).empty());
        EXPECT_TRUE(generator.ProcessStep(
            { quiet }, 3, true).empty());
        EXPECT_TRUE(generator.ProcessStep({}, 4, true).empty());

        CheckEvent(generator.ProcessStep({}, 5, true),
            CollisionEventType::kExit, 5);
    }

    TEST(CollisionEvent, IndependentPairs)
    {
        CollisionEventGenerator generator;
        physics::CollisionEventDispatcher dispatcher;
        CountingListener listener;
        dispatcher.Subscribe(listener);

        const std::vector<ContactSnapshot> contacts{
            MakeContact(kA, kB, 4.0),
            MakeContact(kB, kWorldGround, 0.1),
            MakeContact(kA, kC, 2.0)
        };

        dispatcher.Dispatch(
            generator.ProcessStep(contacts, 1, true));

        const auto& events = listener.GetEvents();
        ASSERT_EQ(events.size(), 2u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[1].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first, kA);
        EXPECT_EQ(events[0].second, kB);
        EXPECT_EQ(events[1].first, kA);
        EXPECT_EQ(events[1].second, kC);
    }

    void CheckRestingContacts(
        physics::PhysicsWorld& _world,
        const cyclone::CollisionBox& _pillar,
        const cyclone::CollisionBox& _cube,
        const cyclone::CollisionPlane& _ground)
    {
        cyclone::Contact contacts[8]{};
        cyclone::CollisionData data{};
        data.contactArray = contacts;
        bool ground_seen = false;
        bool cube_seen = false;
        for (int i = 0; i < 600; ++i)
        {
            _world.Step(kDt);
            data.reset(8);
            ground_seen |= cyclone::CollisionDetector::boxAndHalfSpace(
                _pillar, _ground, &data) > 0;
            data.reset(8);
            cube_seen |= cyclone::CollisionDetector::boxAndBox(
                _pillar, _cube, &data) > 0;
        }
        EXPECT_TRUE(ground_seen);
        EXPECT_TRUE(cube_seen);
    }

    TEST(CollisionEvent, RealRestingTowerDoesNotSpam)
    {
        cyclone::RigidBody pillar_body{}, cube_body{};
        cyclone::CollisionBox pillar{}, cube{};
        cyclone::CollisionPlane ground{};
        CountingListener listener;
        physics::PhysicsWorld world;
        ConfigureBox(pillar_body, pillar, 3.0,
            { 0, 1.5, 0 }, { 0.5, 1.5, 0.5 });
        ConfigureBox(cube_body, cube, 1.5,
            { 0, 3.5, 0 }, { 0.5, 0.5, 0.5 });
        ConfigureGround(ground);
        world.registerBox(kA, pillar_body, pillar);
        world.registerBox(kB, cube_body, cube);
        world.RegisterPlane(ground);
        Simulate(world, 180);
        world.ResetCollisionHistory();
        world.Subscribe(listener);
        CheckRestingContacts(world, pillar, cube, ground);
        EXPECT_TRUE(listener.GetEvents().empty());
    }

    TEST(CollisionEvent, IncompleteStepDoesNotCauseFalseExit)
    {
        CollisionEventGenerator generator;
        const auto impact = MakeContact(kA, kB, 4.0);
        const auto quiet = MakeContact(kA, kB, 0.05);

        CheckEvent(generator.ProcessStep({ impact }, 1, true),
            CollisionEventType::kEnter, 1);

        EXPECT_TRUE(generator.ProcessStep({}, 2, false).empty());
        EXPECT_TRUE(generator.ProcessStep({}, 3, false).empty());
        EXPECT_TRUE(generator.ProcessStep(
            { quiet }, 4, true).empty());
    }
}