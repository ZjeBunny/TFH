#pragma once

namespace tfh::physics {

    struct VerticalCollisionResult {
        float allowedDeltaY{0.0f};
        bool hitFloor{false};
        bool hitCeiling{false};
    };

}