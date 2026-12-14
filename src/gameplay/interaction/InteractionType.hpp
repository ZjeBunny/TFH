#pragma once

#include <cstdint>

namespace tfh::gameplay::interaction {

    enum class InteractionType : std::uint8_t {
        None,
        Pickup,
        Use,
        Open,
        Talk,
        Inspect
    };
}