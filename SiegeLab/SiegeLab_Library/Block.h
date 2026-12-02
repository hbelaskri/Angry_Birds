#pragma once

#include "dependencies.h"
#include "GameEntity.h"

struct BlockSpec
{
    cyclone::Vector3 halfSize;
    cyclone::Vector3 center;
    cyclone::real mass;
    std::uint32_t color;
};

class Block : public GameEntity
{
public:
    void registerPhysics(IPhysicsRegistrar& registrar) override;
    void draw() const override;

    cyclone::CollisionBox& box() { return box_; }
    const cyclone::CollisionBox& box() const { return box_; }

protected:
    void configureBox(const BlockSpec& spec);

private:
    cyclone::CollisionBox box_{};
    std::uint32_t color_ = 0;
};
