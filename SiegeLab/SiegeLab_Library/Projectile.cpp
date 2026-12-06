#include "dependencies.h"
#include "Projectile.h"
#include "raylib.h"
#include "rlgl.h"

void Projectile::configureSphere(cyclone::real mass, cyclone::real radius,
    std::uint32_t color)
{
    const cyclone::real moment = 0.4 * mass * radius * radius;
    cyclone::Matrix3 inertia;

    inertia.setDiagonal(moment, moment, moment);
    setupBody(mass, inertia, cyclone::Vector3(-8, 1, 0));
    sphere_.radius = radius;
    sphere_.body = &body();
    sphere_.calculateInternals();
    color_ = color;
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
    float matrix[16];

    glTransform(matrix);
    rlPushMatrix();
    rlMultMatrixf(matrix);
    DrawSphere(origin, radius, GetColor(color_));
    DrawSphereWires(origin, radius, 8, 8, BLACK);
    rlPopMatrix();
}
