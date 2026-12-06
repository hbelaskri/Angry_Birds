#include "dependencies.h"
#include "SceneObjects.h"

SceneObjects::~SceneObjects()
{
    deleteAll();
}

GameEntity* SceneObjects::get(EntityId id)
{
    GameEntity** slot = pool_.get(id);
    return slot ? *slot : nullptr;
}

const GameEntity* SceneObjects::get(EntityId id) const
{
    GameEntity* const* slot = pool_.get(id);
    return slot ? *slot : nullptr;
}

void SceneObjects::requestRemove(EntityId id)
{
    if (!get(id))
        return;
    if (std::find(pending_.begin(), pending_.end(), id) == pending_.end())
        pending_.push_back(id);
}

void SceneObjects::flushRemovals(IPhysicsRegistrar& registrar)
{
    std::vector<EntityId> batch;

    batch.swap(pending_);
    for (const EntityId& id : batch)
    {
        if (!get(id))
            continue;
        registrar.unregisterObject(id);
        destroyEntity(id);
    }
}

void SceneObjects::clear(IPhysicsRegistrar& registrar)
{
    pool_.forEach([&registrar](EntityId id, GameEntity*)
    {
        registrar.unregisterObject(id);
    });
    pending_.clear();
    deleteAll();
}

void SceneObjects::registerAll(IPhysicsRegistrar& registrar)
{
    pool_.forEach([&registrar](EntityId, GameEntity* entity)
    {
        entity->registerPhysics(registrar);
    });
}

void SceneObjects::drawAll() const
{
    pool_.forEach([](EntityId, const GameEntity* entity)
    {
        entity->draw();
    });
}

void SceneObjects::destroyEntity(EntityId id)
{
    GameEntity** slot = pool_.get(id);

    if (!slot)
        return;
    GameEntity* entity = *slot;
    pool_.destroy(id);
    delete entity;
}

void SceneObjects::deleteAll()
{
    pool_.forEach([](EntityId, GameEntity* entity)
    {
        delete entity;
    });
    pool_.clear();
}
