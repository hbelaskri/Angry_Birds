#pragma once

#include "GameEntity.h"

class ProbeEntity : public GameEntity
{
public:
    explicit ProbeEntity(int& destroyed) : destroyed_(destroyed) {}
    ~ProbeEntity() override { ++destroyed_; }

    void configurePhysics() override {}
    void registerPhysics(IPhysicsRegistrar&) override {}
    void draw() const override {}

private:
    int& destroyed_;
};
