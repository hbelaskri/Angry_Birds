#pragma once

#include "dependencies.h"
#include "Block.h"

class PillarBlock : public Block
{
public:
    void configurePhysics() override;
};
