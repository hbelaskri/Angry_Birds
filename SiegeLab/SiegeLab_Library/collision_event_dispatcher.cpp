#include "pch.h"
#include "collision_event_dispatcher.h"
#include <algorithm>

namespace physics
{
    void CollisionEventDispatcher::Subscribe(
        ICollisionListener& _listener)
    {
        if (!IsSubscribed(&_listener))
        {
            m_listeners.push_back(&_listener);
        }
    }

    void CollisionEventDispatcher::Unsubscribe(
        ICollisionListener& _listener)
    {
        std::erase(m_listeners, &_listener);
    }

    bool CollisionEventDispatcher::IsSubscribed(
        const ICollisionListener* _listener) const
    {
        return std::find(
            m_listeners.begin(),
            m_listeners.end(),
            _listener) != m_listeners.end();
    }

    void CollisionEventDispatcher::Dispatch(
        const std::vector<CollisionEvent>& _events)
    {
        if (m_dispatching)
        {
            return;
        }

        m_dispatching = true;
        const std::vector<CollisionEvent> events = _events;

        for (const CollisionEvent& event : events)
        {
            DispatchEvent(event);
        }

        m_dispatching = false;
    }

    void CollisionEventDispatcher::DispatchEvent(
        const CollisionEvent& _event)
    {
        const std::vector<ICollisionListener*> listeners =
            m_listeners;

        for (ICollisionListener* listener : listeners)
        {
            if (IsSubscribed(listener))
            {
                listener->OnCollision(_event);
            }
        }
    }

    void CollisionEventDispatcher::Clear()
    {
        m_listeners.clear();
    }
}