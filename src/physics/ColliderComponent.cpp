#include "ColliderComponent.hpp"
#include "AABB.hpp"
#include <cmath>

namespace tfh::physics{

    BoundingBox ColliderComponent::GetWorldBounds(const Transform& transform) const noexcept{
        return aabb::Transform(localBounds, transform.GetMatrix());
    }

    bool ColliderComponent::IsValid() const noexcept{
        return aabb::HasVolume(localBounds);
    }
    
}