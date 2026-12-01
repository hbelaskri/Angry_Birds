#pragma once

#include "dependencies.h"
#include "GameEntity.h"
#include "Tint.h"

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
        const Tint& tint);

private:
    cyclone::CollisionSphere sphere_{};
    Tint tint_{};
};
