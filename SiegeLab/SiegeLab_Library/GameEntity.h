#pragma once

#include "dependencies.h"
#include "EntityId.h"
#include "IPhysicsRegistrar.h"

class GameEntity
{
public:
    GameEntity() = default;
    virtual ~GameEntity() = default;
    GameEntity(const GameEntity&) = delete;
    GameEntity& operator=(const GameEntity&) = delete;
    GameEntity(GameEntity&&) = delete;
    GameEntity& operator=(GameEntity&&) = delete;

    virtual void configurePhysics() = 0;
    virtual void registerPhysics(IPhysicsRegistrar& registrar) = 0;
    virtual void draw() const = 0;

    EntityId id() const { return id_; }
    void setId(EntityId id) { id_ = id; }
    cyclone::RigidBody& body() { return body_; }
    const cyclone::RigidBody& body() const { return body_; }

protected:
    void setupBody(cyclone::real mass, const cyclone::Matrix3& inertia,
        const cyclone::Vector3& position);
    void pushBodyTransform() const;
    void popBodyTransform() const;

private:
    EntityId id_;
    cyclone::RigidBody body_{};
};
