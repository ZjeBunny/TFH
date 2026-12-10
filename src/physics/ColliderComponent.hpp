#pragma once
#include <raylib.h>
#include "core/Transform.hpp"

namespace tfh::physics{

    struct ColliderComponent{
        BoundingBox localBounds{};

        bool enabled{false};
        bool isTrigger{false};

        [[nodiscard]] BoundingBox GetWorldBounds(const tfh::Transform& transform) const noexcept;
        [[nodiscard]] bool IsValid() const noexcept;
    };    
}