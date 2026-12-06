#pragma once

#include "dependencies.h"
#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:
    void configurePhysics() override;
};
