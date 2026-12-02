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

    SceneObjects() = default;
    ~SceneObjects();
    SceneObjects(const SceneObjects&) = delete;
    SceneObjects& operator=(const SceneObjects&) = delete;

    template <typename T, typename... Args>
        requires ConcreteEntity<T, Args...>
    EntityId createEntity(Args&&... args)
    {
        GameEntity* entity = new T(std::forward<Args>(args)...);
        const std::optional<EntityId> id = pool_.create(entity);

        if (!id)
        {
            delete entity;
            return EntityId{};
        }
        entity->setId(*id);
        entity->configurePhysics();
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
    void destroyEntity(EntityId id);
    void deleteAll();

    ObjectPool<GameEntity*, capacity> pool_;
    std::vector<EntityId> pending_;
};
