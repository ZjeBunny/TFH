#pragma once

#include <raylib.h>
#include "entities/EntityID.hpp"

namespace tfh::physics {

    struct RaycastHit {
        entities::EntityID entityID{};
        float distance{0.0f};
        Vector3 point{};
        Vector3 normal{};
    };

}