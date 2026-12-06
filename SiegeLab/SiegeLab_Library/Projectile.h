#pragma once

#include "dependencies.h"
#include "GameEntity.h"

class Projectile : public GameEntity
{
public:
    void fire(const cyclone::Vector3& origin,
        const cyclone::Vector3& velocity);
    void registerPhysics(IPhysicsRegistrar& registrar) override;
    void draw() const override;

    cyclone::CollisionSphere& sphere() { return sphere_; }
    const cyclone::CollisionSphere& sphere() const { return sphere_; }

protected:
    void configureSphere(cyclone::real mass, cyclone::real radius,
        std::uint32_t color);

private:
    cyclone::CollisionSphere sphere_{};
    std::uint32_t color_ = 0;
};
