#include "dependencies.h"
#include "HeavyProjectile.h"
#include "Palette.h"

void HeavyProjectile::configurePhysics()
{
    configureSphere(2.0, 0.36, Palette::heavyProjectile);
}
