#pragma once

#include "dependencies.h"

struct EntityId
{
    static constexpr std::uint32_t invalidSlot = 0xFFFFFFFFu;

    std::uint32_t slot = invalidSlot;
    std::uint32_t generation = 0;

    bool isValid() const { return slot != invalidSlot; }
    bool operator==(const EntityId&) const = default;
};
