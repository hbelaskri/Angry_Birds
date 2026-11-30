#include "cage_block.h"

void CageBlock::configurePhysics()
{
    configureBox
    ({
      cyclone::Vector3(0.35, 0.65, 0.5),
      cyclone::Vector3(3.6, 0.65, 0),
      1.0,
      Tint{ 150, 150, 150, 255 }
        });

    body().setInverseMass(0);
    body().setInverseInertiaTensor
    (
        cyclone::Matrix3(0, 0, 0, 0, 0, 0, 0, 0, 0)
    );
    body().setAcceleration(0, 0, 0);
    body().calculateDerivedData();
    box().calculateInternals();
}