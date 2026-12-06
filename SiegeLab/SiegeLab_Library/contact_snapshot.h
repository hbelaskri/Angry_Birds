#ifndef SIEGELAB_LIBRARY_CONTACT_SNAPSHOT_H_
#define SIEGELAB_LIBRARY_CONTACT_SNAPSHOT_H_

#include "EntityId.h"
#include "cyclone/core.h"

namespace physics
{
    inline constexpr EntityId kWorldGround{
        EntityId::invalidSlot, 1 };

    struct ContactSnapshot
    {
        EntityId first{};
        EntityId second{};
        cyclone::Vector3 point{};
        cyclone::Vector3 normal{};
        cyclone::real closing_speed = 0;
    };
}

#endif