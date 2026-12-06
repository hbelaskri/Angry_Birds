#include "pch.h"
#include "cyclone/contacts.h"

namespace cyclone_patch_tests
{
    struct ObserverData
    {
        int calls = 0;
        cyclone::real closing_speed = 0;
    };

    void ObserveContacts(
        const cyclone::Contact* _contacts,
        unsigned _count,
        void* _context)
    {
        ObserverData* data =
            static_cast<ObserverData*>(_context);

        ++data->calls;

        if (_count > 0)
        {
            data->closing_speed = _contacts[0].getClosingSpeed();
        }
    }

    void ConfigureBody(cyclone::RigidBody& _body)
    {
        cyclone::Matrix3 inertia{};
        inertia.setDiagonal(1, 1, 1);

        _body.setMass(1);
        _body.setInertiaTensor(inertia);
        _body.setPosition(0, 0, 0);
        _body.setOrientation(1, 0, 0, 0);
        _body.setVelocity(0, 0, 0);
        _body.setRotation(0, 0, 0);
        _body.setAcceleration(0, 0, 0);
        _body.setCanSleep(false);
        _body.setAwake(true);
        _body.clearAccumulators();
        _body.calculateDerivedData();
    }

    void ConfigureFixedBody(cyclone::RigidBody& _body)
    {
        ConfigureBody(_body);

        cyclone::Matrix3 inertia{};
        inertia.setDiagonal(0, 0, 0);

        _body.setInverseMass(0);
        _body.setInverseInertiaTensor(inertia);
        _body.calculateDerivedData();
    }

    void ConfigureContact(
        cyclone::Contact& _contact,
        cyclone::RigidBody& _first,
        cyclone::RigidBody& _second)
    {
        _contact.setBodyData(&_first, &_second, 0, 0);
        _contact.contactNormal = cyclone::Vector3(1, 0, 0);
        _contact.contactPoint = cyclone::Vector3(0, 0, 0);
        _contact.penetration = 0.1;
    }

    void ConfigureResolver(
        cyclone::ContactResolver& _resolver,
        ObserverData& _data)
    {
        _resolver.setIterations(100, 100);
        _resolver.setPreparedContactObserver(
            ObserveContacts, &_data);
    }

    TEST(CyclonePatch, ClosingSpeedIsExposed)
    {
        cyclone::RigidBody first{}, second{};
        cyclone::Contact contact{};
        cyclone::ContactResolver resolver(100);
        ObserverData data{};

        ConfigureBody(first);
        ConfigureBody(second);
        first.setVelocity(-4, 0, 0);
        ConfigureContact(contact, first, second);

        ConfigureResolver(resolver, data);
        resolver.resolveContacts(&contact, 1, 1.0 / 60.0);

        EXPECT_EQ(data.calls, 1);
        EXPECT_NEAR(data.closing_speed, 4.0, 0.001);
    }

    TEST(CyclonePatch, ContactPointRotationIsIncluded)
    {
        cyclone::RigidBody first{}, second{};
        cyclone::Contact contact{};
        cyclone::ContactResolver resolver(100);
        ObserverData data{};

        ConfigureBody(first);
        ConfigureFixedBody(second);
        first.setRotation(0, 0, 2);
        ConfigureContact(contact, first, second);
        contact.contactPoint = cyclone::Vector3(0, 1, 0);

        ConfigureResolver(resolver, data);
        resolver.resolveContacts(&contact, 1, 1.0 / 60.0);

        EXPECT_EQ(data.calls, 1);
        EXPECT_NEAR(data.closing_speed, 2.0, 0.01);
    }

    TEST(CyclonePatch, ObserverRunsBeforeResolution)
    {
        cyclone::RigidBody first{}, second{};
        cyclone::Contact contact{};
        cyclone::ContactResolver resolver(100);
        ObserverData data{};

        ConfigureBody(first);
        ConfigureBody(second);
        first.setVelocity(-4, 0, 0);
        ConfigureContact(contact, first, second);

        ConfigureResolver(resolver, data);
        resolver.resolveContacts(&contact, 1, 1.0 / 60.0);
        EXPECT_EQ(data.calls, 1);
        EXPECT_NEAR(data.closing_speed, 4.0, 0.001);
        EXPECT_NEAR(contact.getClosingSpeed(), 0.0, 0.01);

        data.calls = 0;
        resolver.resolveContacts(&contact, 0, 1.0 / 60.0);
        EXPECT_EQ(data.calls, 0);
    }
}