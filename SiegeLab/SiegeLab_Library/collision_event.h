#ifndef SIEGELAB_LIBRARY_COLLISION_EVENT_H_
#define SIEGELAB_LIBRARY_COLLISION_EVENT_H_

#include <cstdint>
#include "EntityId.h"
#include "cyclone/core.h"

namespace physics
{
    enum class CollisionEventType
    {
        kEnter,
        kExit
    };

    struct CollisionEvent
    {
        CollisionEventType type = CollisionEventType::kEnter;
        EntityId first{};
        EntityId second{};
        cyclone::Vector3 point{};
        cyclone::Vector3 normal{};
        cyclone::real impact_speed = 0;
        std::uint64_t step_index = 0;
    };
}

#endif