#include "dependencies.h"
#include "CubeBlock.h"
#include "Palette.h"

void CubeBlock::configurePhysics()
{
    configureBox({cyclone::Vector3(0.5, 0.5, 0.5),
        cyclone::Vector3(0, 3.5, 0), 1.5, Palette::cube});
}
