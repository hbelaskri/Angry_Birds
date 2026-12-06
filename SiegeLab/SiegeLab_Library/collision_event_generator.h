#ifndef SIEGELAB_LIBRARY_COLLISION_EVENT_GENERATOR_H_
#define SIEGELAB_LIBRARY_COLLISION_EVENT_GENERATOR_H_

#include <cstdint>
#include <vector>
#include "EntityId.h"
#include "cyclone/core.h"
#include "contact_snapshot.h"
#include "collision_event.h"
#include "collision_pair_state.h"

namespace physics
{
    class CollisionEventGenerator
    {
    public:
        std::vector<CollisionEvent> ProcessStep(
            const std::vector<ContactSnapshot>& _contacts,
            std::uint64_t _step_index,
            bool _coverage_complete);

        void Reset();
        void RemoveEntity(EntityId _id);

    private:
        static constexpr cyclone::real kEnterSpeed = 1.0;
        static constexpr cyclone::real kQuietSpeed = 0.2;
        static constexpr int kQuietSteps = 3;
        static constexpr int kMissingSteps = 2;

        std::vector<CollisionPairState> m_pairs{};

        ContactSnapshot Canonicalize(
            ContactSnapshot _contact) const;

        bool SamePair(
            const ContactSnapshot& _first,
            const ContactSnapshot& _second) const;

        std::vector<ContactSnapshot> AggregateContacts(
            const std::vector<ContactSnapshot>& _contacts) const;

        void MergeContact(
            const ContactSnapshot& _contact,
            std::vector<ContactSnapshot>& _contacts) const;

        CollisionPairState& GetPair(
            const ContactSnapshot& _contact);

        void ProcessContact(
            const ContactSnapshot& _contact,
            std::uint64_t _step_index,
            std::vector<CollisionEvent>& _events);

        void ProcessMissing(
            const std::vector<ContactSnapshot>& _contacts,
            std::uint64_t _step_index,
            bool _coverage_complete,
            std::vector<CollisionEvent>& _events);

        bool ContainsPair(
            const std::vector<ContactSnapshot>& _contacts,
            const ContactSnapshot& _contact) const;

        void UpdateMissingPair(
            CollisionPairState& _pair,
            std::uint64_t _step_index,
            bool _coverage_complete,
            std::vector<CollisionEvent>& _events);

        CollisionEvent CreateEvent(
            CollisionEventType _type,
            const ContactSnapshot& _contact,
            std::uint64_t _step_index) const;
    };
}

#endif