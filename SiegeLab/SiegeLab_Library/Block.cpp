#include "dependencies.h"
#include "Block.h"
#include "raylib.h"

void Block::configureBox(const BlockSpec& spec)
{
    cyclone::Matrix3 inertia;

    inertia.setBlockInertiaTensor(spec.halfSize, spec.mass);
    setupBody(spec.mass, inertia, spec.center);
    box_.halfSize = spec.halfSize;
    box_.body = &body();
    box_.calculateInternals();
    tint_ = spec.tint;
}

void Block::registerPhysics(IPhysicsRegistrar& registrar)
{
    registrar.registerBox(id(), body(), box_);
}

void Block::draw() const
{
    const ::Vector3 origin{0.0f, 0.0f, 0.0f};
    const float width = static_cast<float>(box_.halfSize.x * 2);
    const float height = static_cast<float>(box_.halfSize.y * 2);
    const float depth = static_cast<float>(box_.halfSize.z * 2);
    const Color color{tint_.r, tint_.g, tint_.b, tint_.a};

    pushBodyTransform();
    DrawCube(origin, width, height, depth, color);
    DrawCubeWires(origin, width, height, depth, BLACK);
    popBodyTransform();
}
