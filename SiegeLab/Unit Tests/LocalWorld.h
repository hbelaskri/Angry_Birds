#pragma once

#include "dependencies.h"

class LocalWorld
{
public:
    LocalWorld();

    void add(cyclone::RigidBody& body, cyclone::CollisionSphere& sphere);
    void add(cyclone::RigidBody& body, cyclone::CollisionBox& box);
    void step(cyclone::real dt);
    void run(int ticks, cyclone::real dt);

private:
    void integrate(cyclone::real dt);
    void prepareData();
    void detectAll();
    void detectBoxPairs();
    void detectMixedPairs();
    void detectSpherePairs();

    std::vector<cyclone::RigidBody*> bodies_;
    std::vector<cyclone::CollisionSphere*> spheres_;
    std::vector<cyclone::CollisionBox*> boxes_;
    std::vector<cyclone::Contact> contacts_;
    cyclone::CollisionPlane ground_;
    cyclone::CollisionData data_;
    cyclone::ContactResolver resolver_;
};
