#ifndef SIEGELAB_LIBRARY_I_COLLISION_LISTENER_H_
#define SIEGELAB_LIBRARY_I_COLLISION_LISTENER_H_

#include "collision_event.h"

namespace physics
{
    class ICollisionListener
    {
    public:
        virtual ~ICollisionListener() = default;

        virtual void OnCollision(
            const CollisionEvent& _event) = 0;
    };
}

#endif