#pragma once

#include "dependencies.h"
#include "EntityId.h"

template <typename T, std::size_t Capacity>
class ObjectPool
{
    static_assert(Capacity > 0, "ObjectPool needs a positive capacity");

public:
    template <typename... Args>
    std::optional<EntityId> create(Args&&... args)
    {
        const std::optional<std::uint32_t> slot = findFreeSlot();
        if (!slot)
            return std::nullopt;
        items_[*slot].emplace(std::forward<Args>(args)...);
        ++count_;
        return EntityId{*slot, generations_[*slot]};
    }

    T* get(EntityId id)
    {
        return isLive(id) ? &*items_[id.slot] : nullptr;
    }

    const T* get(EntityId id) const
    {
        return isLive(id) ? &*items_[id.slot] : nullptr;
    }

    bool destroy(EntityId id)
    {
        if (!isLive(id))
            return false;
        release(id.slot);
        return true;
    }

    template <typename Fn>
    void forEach(Fn&& fn)
    {
        for (std::uint32_t i = 0; i < Capacity; ++i)
            if (items_[i])
                fn(EntityId{i, generations_[i]}, *items_[i]);
    }

    template <typename Fn>
    void forEach(Fn&& fn) const
    {
        for (std::uint32_t i = 0; i < Capacity; ++i)
            if (items_[i])
                fn(EntityId{i, generations_[i]}, *items_[i]);
    }

    void clear()
    {
        for (std::uint32_t i = 0; i < Capacity; ++i)
            if (items_[i])
                release(i);
    }

    std::size_t size() const { return count_; }
    static constexpr std::size_t capacity() { return Capacity; }

private:
    bool isLive(EntityId id) const
    {
        return id.slot < Capacity
            && items_[id.slot].has_value()
            && generations_[id.slot] == id.generation;
    }

    std::optional<std::uint32_t> findFreeSlot() const
    {
        for (std::uint32_t i = 0; i < Capacity; ++i)
            if (!items_[i])
                return i;
        return std::nullopt;
    }

    void release(std::uint32_t slot)
    {
        items_[slot].reset();
        ++generations_[slot];
        --count_;
    }

    std::array<std::optional<T>, Capacity> items_;
    std::array<std::uint32_t, Capacity> generations_{};
    std::size_t count_ = 0;
};
