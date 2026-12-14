#include "GameObject.hpp"
#include <utility>

namespace tfh::entities{

    GameObject::GameObject(EntityID id, std::string name) : m_id{id}, m_name{std::move(name)}{

    }

    Transform& GameObject::GetTransform() noexcept{
        return m_transform;
    }

    const Transform& GameObject::GetTransform() const noexcept{
        return m_transform;
    }

    graphics::RenderComponent& GameObject::GetRenderComponent() noexcept{
        return m_renderComponent;
    }

    const graphics::RenderComponent& GameObject::GetRenderComponent() const noexcept{
        return m_renderComponent;
    }

    EntityID GameObject::GetID() const noexcept {
        return m_id;
    }

    const std::string& GameObject::GetName() const noexcept {
        return m_name;
    }

    void GameObject::SetName(std::string name) {
        m_name = std::move(name);
    }

    void GameObject::SetActive(bool active) noexcept {
        m_active = active;
    }

    bool GameObject::IsActive() const noexcept {
        return m_active;
    }

    physics::ColliderComponent& GameObject::GetColliderComponent() noexcept {
        return m_colliderComponent;
    }

    const physics::ColliderComponent& GameObject::GetColliderComponent() const noexcept{
        return m_colliderComponent;
    }

    bool GameObject::HasCollider() const noexcept{
        return m_colliderComponent.enabled
        && m_colliderComponent.IsValid();
    }

    BoundingBox GameObject::GetWorldBounds() const noexcept{
        return m_colliderComponent.GetWorldBounds(m_transform);
    }

    gameplay::interaction::InteractionComponent& GameObject::GetInteractionComponent() noexcept{
        return m_interactionComponent;
    }
    
    const gameplay::interaction::InteractionComponent& GameObject::GetInteractionComponent()const noexcept{
        return m_interactionComponent;
    }

    bool GameObject::HasInteraction() const noexcept{
        return m_interactionComponent.IsValid() && m_interactionComponent.enabled;
    }
}