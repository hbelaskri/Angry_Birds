#include "pch.h"
#include "physics_world.h"
#include <algorithm>

namespace physics
{
    PhysicsWorld::PhysicsWorld()
        : m_resolver(kSolverIterations)
    {
        m_resolver.setIterations(
            kSolverIterations, kSolverIterations);

        m_collision_data.contactArray = m_contacts.data();
        m_collision_data.friction = 0.5;
        m_collision_data.restitution = 0.0;
        m_collision_data.tolerance = 0.0;
        m_collision_data.reset(kMaxContacts);
    }

    void PhysicsWorld::RegisterSphere(
        cyclone::RigidBody& _body,
        cyclone::CollisionSphere& _sphere)
    {
        UnregisterObject(_body);

        _sphere.body = &_body;

        m_registrations.push_back({
            .body = &_body,
            .sphere = &_sphere
            });
    }

    void PhysicsWorld::RegisterBox(
        cyclone::RigidBody& _body,
        cyclone::CollisionBox& _box)
    {
        UnregisterObject(_body);

        _box.body = &_body;

        m_registrations.push_back({
            .body = &_body,
            .box = &_box
            });
    }

    void PhysicsWorld::RegisterPlane(
        cyclone::CollisionPlane& _plane)
    {
        if (std::find(m_planes.begin(), m_planes.end(),
            &_plane) == m_planes.end())
        {
            m_planes.push_back(&_plane);
        }
    }

    void PhysicsWorld::UnregisterObject(
        const cyclone::RigidBody& _body)
    {
        std::erase_if(m_registrations,
            [&_body](const PhysicsRegistration& _registration)
            {
                return _registration.body == &_body;
            });

        m_collision_data.reset(kMaxContacts);
    }

    void PhysicsWorld::Step(cyclone::real _dt)
    {
        IntegrateBodies(_dt);
        RefreshTransforms();

        m_collision_data.reset(kMaxContacts);
        m_coverage_complete = true;

        DetectContacts();

        m_resolver.resolveContacts(
            m_contacts.data(),
            m_collision_data.contactCount,
            _dt);

        RefreshTransforms();
    }

    void PhysicsWorld::Clear()
    {
        m_registrations.clear();
        m_planes.clear();
        m_collision_data.reset(kMaxContacts);
        m_coverage_complete = true;
    }

    int PhysicsWorld::GetRegistrationCount() const
    {
        return static_cast<int>(m_registrations.size());
    }

    int PhysicsWorld::GetContactCount() const
    {
        return static_cast<int>(
            m_collision_data.contactCount);
    }

    bool PhysicsWorld::IsCoverageComplete() const
    {
        return m_coverage_complete;
    }

    void PhysicsWorld::IntegrateBodies(cyclone::real _dt)
    {
        for (const PhysicsRegistration& registration :
            m_registrations)
        {
            if (registration.body->getInverseMass() > 0)
            {
                registration.body->integrate(_dt);
            }
        }
    }

    void PhysicsWorld::RefreshTransforms()
    {
        for (const PhysicsRegistration& registration :
            m_registrations)
        {
            registration.body->calculateDerivedData();

            if (registration.sphere != nullptr)
            {
                registration.sphere->calculateInternals();
            }

            if (registration.box != nullptr)
            {
                registration.box->calculateInternals();
            }
        }
    }

    void PhysicsWorld::DetectContacts()
    {
        DetectObjectPairs();
        DetectPlaneContacts();
    }

    void PhysicsWorld::DetectObjectPairs()
    {
        const int count = GetRegistrationCount();

        for (int i = 0; i < count; ++i)
        {
            for (int j = i + 1; j < count; ++j)
            {
                DetectPair(
                    m_registrations[i],
                    m_registrations[j]);
            }
        }
    }

    void PhysicsWorld::DetectPlaneContacts()
    {
        for (const PhysicsRegistration& registration :
            m_registrations)
        {
            for (const cyclone::CollisionPlane* plane :
                m_planes)
            {
                DetectPlane(registration, *plane);
            }
        }
    }

    void PhysicsWorld::DetectPair(
        const PhysicsRegistration& _first,
        const PhysicsRegistration& _second)
    {
        if (_first.body->getInverseMass() == 0 &&
            _second.body->getInverseMass() == 0)
            return;

        if (!HasContactCapacity())
            return;

        if (_first.sphere && _second.sphere)
            cyclone::CollisionDetector::sphereAndSphere(
                *_first.sphere, *_second.sphere, &m_collision_data);
        else if (_first.box && _second.sphere)
            cyclone::CollisionDetector::boxAndSphere(
                *_first.box, *_second.sphere, &m_collision_data);
        else if (_first.sphere && _second.box)
            cyclone::CollisionDetector::boxAndSphere(
                *_second.box, *_first.sphere, &m_collision_data);
        else if (_first.box && _second.box)
            cyclone::CollisionDetector::boxAndBox(
                *_first.box, *_second.box, &m_collision_data);
    }

    void PhysicsWorld::DetectPlane(
        const PhysicsRegistration& _object,
        const cyclone::CollisionPlane& _plane)
    {
        if (_object.body->getInverseMass() == 0)
            return;

        if (!HasContactCapacity())
            return;

        if (_object.sphere != nullptr)
        {
            cyclone::CollisionDetector::sphereAndHalfSpace(
                *_object.sphere, _plane, &m_collision_data);
        }
        else if (_object.box != nullptr)
        {
            if (m_collision_data.contactsLeft < 8)
            {
                m_coverage_complete = false;
                return;
            }

            cyclone::CollisionDetector::boxAndHalfSpace(
                *_object.box, _plane, &m_collision_data);
        }
    }

    bool PhysicsWorld::HasContactCapacity()
    {
        if (m_collision_data.contactsLeft > 0)
        {
            return true;
        }

        m_coverage_complete = false;
        return false;
    }
}