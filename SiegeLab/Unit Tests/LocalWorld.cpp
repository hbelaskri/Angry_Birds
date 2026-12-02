#include "dependencies.h"
#include "LocalWorld.h"

namespace
{
using Detector = cyclone::CollisionDetector;
constexpr unsigned maxContacts = 4096;
}

LocalWorld::LocalWorld()
    : contacts_(maxContacts), resolver_(100)
{
    ground_.direction = cyclone::Vector3(0, 1, 0);
    ground_.offset = 0;
    resolver_.setIterations(100, 100);
}

void LocalWorld::add(cyclone::RigidBody& body,
    cyclone::CollisionSphere& sphere)
{
    bodies_.push_back(&body);
    spheres_.push_back(&sphere);
}

void LocalWorld::add(cyclone::RigidBody& body, cyclone::CollisionBox& box)
{
    bodies_.push_back(&body);
    boxes_.push_back(&box);
}

void LocalWorld::step(cyclone::real dt)
{
    integrate(dt);
    prepareData();
    detectAll();
    resolver_.resolveContacts(data_.contactArray, data_.contactCount, dt);
}

void LocalWorld::run(int ticks, cyclone::real dt)
{
    for (int i = 0; i < ticks; ++i)
        step(dt);
}

void LocalWorld::integrate(cyclone::real dt)
{
    for (cyclone::RigidBody* body : bodies_)
        if (body->getInverseMass() > 0)
            body->integrate(dt);
    for (cyclone::CollisionSphere* sphere : spheres_)
        sphere->calculateInternals();
    for (cyclone::CollisionBox* box : boxes_)
        box->calculateInternals();
}

void LocalWorld::prepareData()
{
    data_.contactArray = contacts_.data();
    data_.reset(maxContacts);
    data_.friction = 0.5;
    data_.restitution = 0;
    data_.tolerance = 0.1;
}

void LocalWorld::detectAll()
{
    for (cyclone::CollisionBox* box : boxes_)
        Detector::boxAndHalfSpace(*box, ground_, &data_);
    for (cyclone::CollisionSphere* sphere : spheres_)
        Detector::sphereAndHalfSpace(*sphere, ground_, &data_);
    detectBoxPairs();
    detectMixedPairs();
    detectSpherePairs();
}

void LocalWorld::detectBoxPairs()
{
    for (std::size_t i = 0; i < boxes_.size(); ++i)
        for (std::size_t j = i + 1; j < boxes_.size(); ++j)
            Detector::boxAndBox(*boxes_[i], *boxes_[j], &data_);
}

void LocalWorld::detectMixedPairs()
{
    for (cyclone::CollisionBox* box : boxes_)
        for (cyclone::CollisionSphere* sphere : spheres_)
            Detector::boxAndSphere(*box, *sphere, &data_);
}

void LocalWorld::detectSpherePairs()
{
    for (std::size_t i = 0; i < spheres_.size(); ++i)
        for (std::size_t j = i + 1; j < spheres_.size(); ++j)
            Detector::sphereAndSphere(*spheres_[i], *spheres_[j], &data_);
}
