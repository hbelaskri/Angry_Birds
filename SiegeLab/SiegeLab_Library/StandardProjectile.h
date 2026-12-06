#pragma once

#include "dependencies.h"
#include "Projectile.h"

class StandardProjectile : public Projectile
{
public:
    void configurePhysics() override;
};
