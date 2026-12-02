#pragma once

#include "dependencies.h"
#include "IPhysicsRegistrar.h"

class RecordingRegistrar : public IPhysicsRegistrar
{
public:
    void registerSphere(EntityId id, cyclone::RigidBody&,
        cyclone::CollisionSphere& sphere) override
    {
        spheres.push_back(id);
        sphereColliders.push_back(&sphere);
    }

    void registerBox(EntityId id, cyclone::RigidBody&,
        cyclone::CollisionBox& box) override
    {
        boxes.push_back(id);
        boxColliders.push_back(&box);
    }

    void unregisterObject(EntityId id) override
    {
        removed.push_back(id);
    }

    std::vector<EntityId> spheres;
    std::vector<EntityId> boxes;
    std::vector<EntityId> removed;
    std::vector<cyclone::CollisionSphere*> sphereColliders;
    std::vector<cyclone::CollisionBox*> boxColliders;
};
