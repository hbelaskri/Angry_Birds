#ifndef SIEGELAB_LIBRARY_COLLISION_PAIR_STATE_H_
#define SIEGELAB_LIBRARY_COLLISION_PAIR_STATE_H_

#include "contact_snapshot.h"

namespace physics
{
    struct CollisionPairState
    {
        ContactSnapshot last_contact{};
        bool active = false;
        int quiet_steps = 0;
        int missing_steps = 0;
    };
}

#endif