#pragma once 
#include <raylib.h>
#include <optional>
#include "Config.hpp"
#include "physics/RaycastHit.hpp"

namespace tfh::world{
    class World;
}

namespace tfh::entities{
    class GameObject;
}

namespace tfh::gameplay::interaction{

    class InteractionController final{
        public:
            InteractionController() = default;
            void Upadate(const Ray& ray, world::World& world);

            [[nodiscard]] std::optional<physics::RaycastHit>& GetHit() const noexcept;
            [[nodiscard]] bool HasHit() const noexcept;
    };
}