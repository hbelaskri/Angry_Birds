#ifndef SIEGELAB_LIBRARY_PHYSICS_WORLD_H_
#define SIEGELAB_LIBRARY_PHYSICS_WORLD_H_

#include <array>
#include <cstdint>
#include <vector>
#include "EntityId.h"
#include "IPhysicsRegistrar.h"
#include "physics_registration.h"
#include "contact_snapshot.h"
#include "collision_event_generator.h"
#include "collision_event_dispatcher.h"
#include "i_collision_listener.h"
#include "cyclone/contacts.h"
#include "cyclone/collide_fine.h"

namespace physics
{
    class PhysicsWorld : public IPhysicsRegistrar
    {
    public:
        PhysicsWorld();

        PhysicsWorld(const PhysicsWorld&) = delete;
        PhysicsWorld& operator=(const PhysicsWorld&) = delete;
        PhysicsWorld(PhysicsWorld&&) = delete;
        PhysicsWorld& operator=(PhysicsWorld&&) = delete;

        void registerSphere(
            EntityId _id,
            cyclone::RigidBody& _body,
            cyclone::CollisionSphere& _sphere) override;

        void registerBox(
            EntityId _id,
            cyclone::RigidBody& _body,
            cyclone::CollisionBox& _box) override;

        void unregisterObject(EntityId _id) override;

        void RegisterPlane(cyclone::CollisionPlane& _plane);
        void Step(cyclone::real _dt);
        void Clear();

        int GetRegistrationCount() const;
        int GetContactCount() const;
        bool IsCoverageComplete() const;

        void Subscribe(ICollisionListener& _listener);
        void Unsubscribe(ICollisionListener& _listener);
        void ResetCollisionHistory();

    private:
        static constexpr int kMaxContacts = 300;
        static constexpr int kSolverIterations = 100;

        std::vector<PhysicsRegistration> m_registrations{};
        std::vector<cyclone::CollisionPlane*> m_planes{};

        std::array<cyclone::Contact, kMaxContacts> m_contacts{};
        cyclone::CollisionData m_collision_data{};
        cyclone::ContactResolver m_resolver;

        bool m_coverage_complete = true;

        std::vector<ContactSnapshot> m_snapshots{};
        CollisionEventGenerator m_event_generator{};
        CollisionEventDispatcher m_event_dispatcher{};
        std::uint64_t m_step_index = 0;

        void IntegrateBodies(cyclone::real _dt);
        void RefreshTransforms();
        void DetectContacts();
        void DetectObjectPairs();
        void DetectPlaneContacts();

        void DetectPair(
            const PhysicsRegistration& _first,
            const PhysicsRegistration& _second);

        void DetectPlane(
            const PhysicsRegistration& _object,
            const cyclone::CollisionPlane& _plane);

        bool HasContactCapacity();

        static void ObservePreparedContacts(
            const cyclone::Contact* _contacts,
            unsigned _count,
            void* _context);

        void CaptureContacts(
            const cyclone::Contact* _contacts,
            unsigned _count);

        EntityId FindEntityId(
            const cyclone::RigidBody* _body) const;

        ContactSnapshot CreateSnapshot(
            const cyclone::Contact& _contact) const;

        void PublishCollisionEvents();
    };
}

#endif