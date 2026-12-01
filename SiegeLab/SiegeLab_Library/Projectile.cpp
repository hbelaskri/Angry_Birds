#include "dependencies.h"
#include "Projectile.h"
#include "raylib.h"

void Projectile::configureSphere(cyclone::real mass, cyclone::real radius,
    const Tint& tint)
{
    const cyclone::real moment = 0.4 * mass * radius * radius;
    cyclone::Matrix3 inertia;

    inertia.setDiagonal(moment, moment, moment);
    setupBody(mass, inertia, cyclone::Vector3(-8, 1, 0));
    sphere_.radius = radius;
    sphere_.body = &body();
    sphere_.calculateInternals();
    tint_ = tint;
}

void Projectile::fire(const cyclone::Vector3& origin,
    const cyclone::Vector3& velocity)
{
    body().setPosition(origin);
    body().setVelocity(velocity);
    body().setAwake(true);
    body().calculateDerivedData();
    sphere_.calculateInternals();
}

void Projectile::registerPhysics(IPhysicsRegistrar& registrar)
{
    registrar.registerSphere(id(), body(), sphere_);
}

void Projectile::draw() const
{
    const ::Vector3 origin{0.0f, 0.0f, 0.0f};
    const float radius = static_cast<float>(sphere_.radius);
    const Color color{tint_.r, tint_.g, tint_.b, tint_.a};

    pushBodyTransform();
    DrawSphere(origin, radius, color);
    DrawSphereWires(origin, radius, 8, 8, BLACK);
    popBodyTransform();
}
