#include "World.hpp"
#include <utility>
#include "physics/AABB.hpp"
#include "physics/ColliderComponent.hpp"
#include <cmath>
#include <raymath.h>
namespace tfh::world{

    entities::GameObject& World::CreateObject(std::string name){
        const entities::EntityID id = m_nextID++;

        auto [it, inserted] = m_objects.try_emplace(id, id, std::move(name));

        return it->second;
    }

    entities::GameObject* World::GetObject(entities::EntityID id) {
        auto it = m_objects.find(id);

        if(it == m_objects.end()){
            return nullptr;
        }

        return &it->second;
    }

    const entities::GameObject* World::GetObject(entities::EntityID id) const {
        auto it = m_objects.find(id);

        if(it == m_objects.end()){
            return nullptr;
        }

        return &it->second;
    }

    bool World::HasObject(entities::EntityID id) const {
        return m_objects.contains(id);
    }

    bool World::DestroyObject(entities::EntityID id) {
        return m_objects.erase(id) > 0;
    }

    void World::SubmitToRenderer(graphics::Renderer& renderer) const {
        if(HasTerrain()){
            renderer.Submit(m_terrainTransform, m_terrainRenderComponent);
        }

        for(const auto& [id, object] : m_objects){
            if(!object.IsActive()){
                continue;
            }

            renderer.Submit(object.GetTransform(), object.GetRenderComponent());
        }
    }

    void World::Clear() noexcept {
        m_objects.clear();
        DestroyTerrain();
    }

    std::size_t World::GetObjectCount() const noexcept {
        return m_objects.size();
    }

    void World::DestroyTerrain() noexcept{
        m_terrainRenderComponent = {};
        m_terrain.reset();
    }

    void World::CreateTerrain(const TerrainConfig& config){
        DestroyTerrain();
        m_terrain.emplace(config);

        m_terrainRenderComponent = {
            .model = &m_terrain->GetModel(),
            .tint = DARKGREEN,
            .visible = true
        };
    }

    bool World::HasTerrain() const noexcept {
        return m_terrain.has_value() && m_terrain->IsValid();
    }

    Terrain* World::GetTerrain() noexcept{
        if(!m_terrain.has_value()){
            return nullptr;
        }

        return &(*m_terrain);
    }

    const Terrain* World::GetTerrain() const noexcept{
        if(!m_terrain.has_value()){
            return nullptr;
        }

        return &(*m_terrain);
    }

    void World::DrawDebugColliders() const{
        for(auto& [id, object] : m_objects){
            if(!object.IsActive()) continue;
            if(!object.HasCollider()) continue;

            const BoundingBox bounds = object.GetWorldBounds();

            if(!physics::aabb::HasVolume(bounds)) continue;
            
            const auto& colliderComponent = object.GetColliderComponent();
            const Color color = colliderComponent.isTrigger ? YELLOW : GREEN;

            DrawBoundingBox(bounds, color);
        }   
    }

    bool World::CheckCollision(const BoundingBox& bounds) const noexcept {
       if(!physics::aabb::HasVolume(bounds)) return false;

       for(const auto& [id, object] : m_objects){
            if(!object.IsActive()) continue;
            if(!object.HasCollider()) continue;
            if(object.GetColliderComponent().isTrigger) continue;

            const BoundingBox objectBounds = object.GetWorldBounds();

            if(!physics::aabb::HasVolume(objectBounds)) continue;

            if(physics::aabb::Intersects(bounds, objectBounds)) 
                return true;

       }
        return false;

    }

    physics::VerticalCollisionResult World::ResolveVerticalMovement(const BoundingBox& bounds, float deltaY) const noexcept{
        if(!physics::aabb::HasVolume(bounds) || !std::isfinite(deltaY)){
            return {};
        }
        
        physics::VerticalCollisionResult result{
            .allowedDeltaY = deltaY,
            .hitFloor = false,
            .hitCeiling = false
        };

        for(const auto& [id, object] : m_objects){
            if(!object.IsActive()) continue;
            if(!object.HasCollider()) continue;
            if(object.GetColliderComponent().isTrigger) continue;

            const BoundingBox objectBounds = object.GetWorldBounds();

            if(!physics::aabb::HasVolume(objectBounds)) continue;
            if(!physics::aabb::IntersectsXZ(objectBounds, bounds)) continue; 
            if(deltaY < 0.0f){ // Going down
                const float distance = objectBounds.max.y - bounds.min.y;
                if(distance <= 0.0f && distance >= result.allowedDeltaY){
                    result.allowedDeltaY = distance;
                    result.hitFloor = true;
                }
            }else if(deltaY > 0.0f){ // Going up
                const float distance = objectBounds.min.y - bounds.max.y;
                if (distance >= 0.0f && distance <= result.allowedDeltaY){
                    result.allowedDeltaY = distance;
                    result.hitCeiling = true;
                }
            }
        }

        return result;
    }

    bool World::IsWithinBounds(const BoundingBox& bounds) const noexcept {
        if(!physics::aabb::HasVolume(bounds))
            return false;
        

        const auto* terrain = GetTerrain();

        if(terrain == nullptr || !terrain->IsValid())
            return true;
        

        const float halfWidth = terrain->GetWidth() * 0.5f;
        const float halfDepth = terrain->GetDepth() * 0.5f;

        return bounds.min.x >= -halfWidth
            && bounds.max.x <= halfWidth
            && bounds.min.z >= -halfDepth
            && bounds.max.z <= halfDepth;
    }

    std::optional<physics::RaycastHit> World::Raycast(const Ray& ray, float maxDistance)const noexcept{
        const float directionLengthSqr = Vector3LengthSqr(ray.direction);
        if(!std::isfinite(maxDistance) || maxDistance <= 0.0f
            || !std::isfinite(ray.position.x)
            || !std::isfinite(ray.position.y)
            || !std::isfinite(ray.position.z)
            || !std::isfinite(ray.direction.x)
            || !std::isfinite(ray.direction.y)
            || !std::isfinite(ray.direction.z)
            || !std::isfinite(directionLengthSqr)
            || directionLengthSqr <= 0.0f)
            return std::nullopt;
                
        std::optional<physics::RaycastHit> closestHit;
        float closestDistance = maxDistance;
        Ray normalizeRay = {
                .position = ray.position,
                .direction = Vector3Normalize(ray.direction)
        };
        for(const auto& [id, object] : m_objects){
            if(!object.IsActive()) continue;
            if(!object.HasCollider()) continue;
            if(object.GetColliderComponent().isTrigger) continue;

            const BoundingBox objectBounds = object.GetWorldBounds();

            if(!physics::aabb::HasVolume(objectBounds)) continue;

            RayCollision collision = GetRayCollisionBox(normalizeRay, objectBounds);
            
            if(!collision.hit || !std::isfinite(collision.distance) || collision.distance < 0.0f 
            || collision.distance > closestDistance)
                continue;

            closestDistance = collision.distance;
            closestHit = {
                .entityID = object.GetID(),
                .distance = collision.distance,
                .point = collision.point,
                .normal = collision.normal
            };
        }
        return closestHit;
    }
}