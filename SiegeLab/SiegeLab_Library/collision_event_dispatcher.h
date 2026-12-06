#ifndef SIEGELAB_LIBRARY_COLLISION_EVENT_DISPATCHER_H_
#define SIEGELAB_LIBRARY_COLLISION_EVENT_DISPATCHER_H_

#include <vector>
#include "collision_event.h"
#include "i_collision_listener.h"

namespace physics
{
    class CollisionEventDispatcher
    {
    public:
        void Subscribe(ICollisionListener& _listener);
        void Unsubscribe(ICollisionListener& _listener);
        void Dispatch(const std::vector<CollisionEvent>& _events);
        void Clear();

    private:
        std::vector<ICollisionListener*> m_listeners{};
        bool m_dispatching = false;

        bool IsSubscribed(
            const ICollisionListener* _listener) const;

        void DispatchEvent(const CollisionEvent& _event);
    };
}

#endif