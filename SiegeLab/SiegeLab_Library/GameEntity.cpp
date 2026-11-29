#include "dependencies.h"
#include "GameEntity.h"
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"

namespace
{
constexpr cyclone::real gravityY = -9.81;
constexpr cyclone::real linearDamping = 0.98;
constexpr cyclone::real angularDamping = 0.85;
}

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

void GameEntity::pushBodyTransform() const
{
    const cyclone::Vector3 p = body_.getPosition();
    const cyclone::Quaternion q = body_.getOrientation();
    const ::Quaternion rotation{static_cast<float>(q.i),
        static_cast<float>(q.j), static_cast<float>(q.k),
        static_cast<float>(q.r)};
    ::Vector3 axis{0.0f, 1.0f, 0.0f};
    float angle = 0.0f;

    QuaternionToAxisAngle(rotation, &axis, &angle);
    rlPushMatrix();
    rlTranslatef(static_cast<float>(p.x), static_cast<float>(p.y),
        static_cast<float>(p.z));
    rlRotatef(angle * RAD2DEG, axis.x, axis.y, axis.z);
}

void GameEntity::popBodyTransform() const
{
    rlPopMatrix();
}
