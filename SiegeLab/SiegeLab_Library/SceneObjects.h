#pragma once

#include "dependencies.h"
#include "GameEntity.h"
#include "ObjectPool.h"

template <typename T, typename... Args>
concept ConcreteEntity = std::derived_from<T, GameEntity>
    && !std::is_abstract_v<T>
    && std::constructible_from<T, Args...>;

class SceneObjects
{
public:
    static constexpr std::size_t capacity = 64;

    template <typename T, typename... Args>
        requires ConcreteEntity<T, Args...>
    EntityId createEntity(Args&&... args)
    {
        std::unique_ptr<T> entity =
            std::make_unique<T>(std::forward<Args>(args)...);
        GameEntity* raw = entity.get();
        const std::optional<EntityId> id = pool_.create(std::move(entity));

        if (!id)
            return EntityId{};
        raw->setId(*id);
        raw->configurePhysics();
        return *id;
    }

    GameEntity* get(EntityId id);
    const GameEntity* get(EntityId id) const;
    void requestRemove(EntityId id);
    void flushRemovals(IPhysicsRegistrar& registrar);
    void clear(IPhysicsRegistrar& registrar);
    void registerAll(IPhysicsRegistrar& registrar);
    void drawAll() const;

    std::size_t size() const { return pool_.size(); }
    std::size_t pendingRemovals() const { return pending_.size(); }

private:
    ObjectPool<std::unique_ptr<GameEntity>, capacity> pool_;
    std::vector<EntityId> pending_;
};
