#include "dependencies.h"
#include "HeavyProjectile.h"

void HeavyProjectile::configurePhysics()
{
    configureSphere(2.0, 0.36, Tint{70, 70, 80, 255});
}
