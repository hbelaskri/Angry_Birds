#include "dependencies.h"
#include "StandardProjectile.h"
#include "Palette.h"

void StandardProjectile::configurePhysics()
{
    configureSphere(1.0, 0.28, Palette::standardProjectile);
}
