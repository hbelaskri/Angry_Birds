#include "dependencies.h"
#include "GameEntity.h"

void GameEntity::setupBody(cyclone::real mass,
    const cyclone::Matrix3& inertia, const cyclone::Vector3& position)
{
    body_.setMass(mass);
    body_.setInertiaTensor(inertia);
    body_.setPosition(position);
    body_.setOrientation(cyclone::Quaternion(1, 0, 0, 0));
    body_.setVelocity(cyclone::Vector3(0, 0, 0));
    body_.setRotation(cyclone::Vector3(0, 0, 0));
    body_.setAcceleration(cyclone::Vector3(0, gravityY, 0));
    body_.setDamping(linearDamping, angularDamping);
    body_.setCanSleep(false);
    body_.setAwake(true);
    body_.clearAccumulators();
    body_.calculateDerivedData();
}

void GameEntity::glTransform(float matrix[16]) const
{
    body_.getGLTransform(matrix);
}
