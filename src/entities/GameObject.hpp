#pragma once
#include <string>

#include "EntityID.hpp"
#include "core/Transform.hpp"
#include "graphics/RenderComponent.hpp"
#include "physics/ColliderComponent.hpp"

namespace tfh::entities{

    class GameObject final {
        public:
            GameObject(EntityID id, std::string name);

            [[nodiscard]] EntityID GetID() const noexcept;
            [[nodiscard]] const std::string& GetName() const noexcept;
            void SetName(std::string name);
            [[nodiscard]] Transform& GetTransform() noexcept;
            [[nodiscard]] const Transform& GetTransform() const noexcept;
            [[nodiscard]] graphics::RenderComponent& GetRenderComponent() noexcept;
            [[nodiscard]] const graphics::RenderComponent& GetRenderComponent() const noexcept;
            void SetActive(bool active) noexcept;
            [[nodiscard]] bool IsActive() const noexcept;
            [[nodiscard]] physics::ColliderComponent& GetColliderComponent() noexcept;
            [[nodiscard]] const physics::ColliderComponent& GetColliderComponent() const noexcept;
            [[nodiscard]] bool HasCollider() const noexcept;
            [[nodiscard]] BoundingBox GetWorldBounds() const noexcept;

        private:
            EntityID m_id;
            std::string m_name;

            Transform m_transform{};
            graphics::RenderComponent m_renderComponent{};
            bool m_active{true};
            physics::ColliderComponent m_colliderComponent{};
    };
}