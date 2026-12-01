#include "dependencies.h"
#include "PillarBlock.h"

PillarBlock::PillarBlock(const cyclone::Vector3& center)
    : center_(center)
{
}

void PillarBlock::configurePhysics()
{
    configureBox({cyclone::Vector3(0.5, 1.5, 0.5), center_, 3.0,
        Tint{90, 130, 200, 255}});
}
