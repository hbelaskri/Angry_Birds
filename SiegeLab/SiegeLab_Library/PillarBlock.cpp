#include "dependencies.h"
#include "PillarBlock.h"
#include "Palette.h"

void PillarBlock::configurePhysics()
{
    configureBox({cyclone::Vector3(0.5, 1.5, 0.5),
        cyclone::Vector3(0, 1.5, 0), 3.0, Palette::pillar});
}
