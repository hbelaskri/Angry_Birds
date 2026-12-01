#pragma once

#include "dependencies.h"
#include "EntityId.h"

class IPhysicsRegistrar
{
public:
    virtual ~IPhysicsRegistrar() = default;

    virtual void registerSphere(EntityId id, cyclone::RigidBody& body,
        cyclone::CollisionSphere& sphere) = 0;
    virtual void registerBox(EntityId id, cyclone::RigidBody& body,
        cyclone::CollisionBox& box) = 0;
    virtual void unregisterObject(EntityId id) = 0;
};
