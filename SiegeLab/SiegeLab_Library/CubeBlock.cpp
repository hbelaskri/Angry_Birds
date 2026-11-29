#include "dependencies.h"
#include "CubeBlock.h"

CubeBlock::CubeBlock(const cyclone::Vector3& center)
    : center_(center)
{
}

void CubeBlock::configurePhysics()
{
    configureBox({cyclone::Vector3(0.5, 0.5, 0.5), center_, 1.5,
        Tint{230, 180, 70, 255}});
}
