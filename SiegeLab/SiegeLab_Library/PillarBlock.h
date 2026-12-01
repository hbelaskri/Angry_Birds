#pragma once

#include "dependencies.h"
#include "Block.h"

class PillarBlock : public Block
{
public:
    explicit PillarBlock(
        const cyclone::Vector3& center = cyclone::Vector3(0, 1.5, 0));
    void configurePhysics() override;

private:
    cyclone::Vector3 center_;
};
