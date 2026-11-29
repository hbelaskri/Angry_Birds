#include "dependencies.h"
#include "SceneObjects.h"

GameEntity* SceneObjects::get(EntityId id)
{
    std::unique_ptr<GameEntity>* slot = pool_.get(id);
    return slot ? slot->get() : nullptr;
}

const GameEntity* SceneObjects::get(EntityId id) const
{
    const std::unique_ptr<GameEntity>* slot = pool_.get(id);
    return slot ? slot->get() : nullptr;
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
        pool_.destroy(id);
    }
}

void SceneObjects::clear(IPhysicsRegistrar& registrar)
{
    pool_.forEach([&registrar](EntityId id, auto&)
    {
        registrar.unregisterObject(id);
    });
    pending_.clear();
    pool_.clear();
}

void SceneObjects::registerAll(IPhysicsRegistrar& registrar)
{
    pool_.forEach([&registrar](EntityId, auto& entity)
    {
        entity->registerPhysics(registrar);
    });
}

void SceneObjects::drawAll() const
{
    pool_.forEach([](EntityId, const auto& entity)
    {
        entity->draw();
    });
}
