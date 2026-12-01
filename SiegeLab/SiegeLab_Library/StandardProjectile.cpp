#include "dependencies.h"
#include "StandardProjectile.h"

void StandardProjectile::configurePhysics()
{
    configureSphere(1.0, 0.28, Tint{210, 70, 60, 255});
}
