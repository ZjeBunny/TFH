#pragma once

#include <string>
#include "InteractionType.hpp"

namespace tfh::gameplay::interaction{

    struct InteractionComponent{
        InteractionType type{ InteractionType::None};
        std::string prompt{};
        bool enabled{false};

        [[nodiscard]] bool IsValid() const noexcept{
            return type != InteractionType::None;
        }
    };
}