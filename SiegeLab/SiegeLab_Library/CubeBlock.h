#pragma once

#include "dependencies.h"
#include "Block.h"

class CubeBlock : public Block
{
public:
    void configurePhysics() override;
};
