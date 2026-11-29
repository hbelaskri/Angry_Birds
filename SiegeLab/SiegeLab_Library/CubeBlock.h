#pragma once

#include "dependencies.h"
#include "Block.h"

class CubeBlock : public Block
{
public:
    explicit CubeBlock(
        const cyclone::Vector3& center = cyclone::Vector3(0, 3.5, 0));
    void configurePhysics() override;

private:
    cyclone::Vector3 center_;
};
