#ifndef SIEGELAB_LIBRARY_PHYSICS_REGISTRATION_H_
#define SIEGELAB_LIBRARY_PHYSICS_REGISTRATION_H_

#include "EntityId.h"
#include "cyclone/collide_fine.h"

namespace physics
{
    struct PhysicsRegistration
    {
        EntityId id{};
        cyclone::RigidBody* body = nullptr;
        cyclone::CollisionSphere* sphere = nullptr;
        cyclone::CollisionBox* box = nullptr;
    };
}

#endif