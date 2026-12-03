#ifndef SIEGELAB_LIBRARY_PHYSICS_WORLD_H_
#define SIEGELAB_LIBRARY_PHYSICS_WORLD_H_

#include <array>
#include <vector>
#include "physics_registration.h"
#include "cyclone/contacts.h"

namespace physics
{
    class PhysicsWorld
    {
    public:
        PhysicsWorld();

        void RegisterSphere(cyclone::RigidBody& _body,
            cyclone::CollisionSphere& _sphere);

        void RegisterBox(cyclone::RigidBody& _body,
            cyclone::CollisionBox& _box);

        void RegisterPlane(cyclone::CollisionPlane& _plane);
        void UnregisterObject(const cyclone::RigidBody& _body);
        void Step(cyclone::real _dt);
        void Clear();

        int GetRegistrationCount() const;
        int GetContactCount() const;
        bool IsCoverageComplete() const;

    private:
        static constexpr int kMaxContacts = 300;
        static constexpr int kSolverIterations = 100;

        std::vector<PhysicsRegistration> m_registrations;
        std::vector<cyclone::CollisionPlane*> m_planes;

        std::array<cyclone::Contact, kMaxContacts> m_contacts{};
        cyclone::CollisionData m_collision_data{};
        cyclone::ContactResolver m_resolver;

        bool m_coverage_complete = true;

        void IntegrateBodies(cyclone::real _dt);
        void RefreshTransforms();
        void DetectContacts();
        void DetectObjectPairs();
        void DetectPlaneContacts();

        void DetectPair(const PhysicsRegistration& _first,
            const PhysicsRegistration& _second);

        void DetectPlane(const PhysicsRegistration& _object,
            const cyclone::CollisionPlane& _plane);

        bool HasContactCapacity();
    };
}

#endif