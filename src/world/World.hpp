#pragma once

#include <unordered_map>
#include <string>
#include <cstddef>
#include <optional>

#include "entities/GameObject.hpp"
#include "graphics/Renderer.hpp"
#include "Terrain.hpp"
#include "core/Transform.hpp"
#include "graphics/RenderComponent.hpp"
#include "physics/VerticalCollisionResult.hpp"
#include "physics/RaycastHit.hpp"

namespace tfh::world{

    class World final {
        public:
            World() = default;

            World(const World&) = delete;
            World& operator=(const World&) = delete;

            entities::GameObject& CreateObject(std::string name);
            [[nodiscard]] entities::GameObject* GetObject(entities::EntityID id);
            [[nodiscard]] const entities::GameObject* GetObject(entities::EntityID id) const;

            [[nodiscard]] bool HasObject(entities::EntityID id) const;
            bool DestroyObject(entities::EntityID id);

            void SubmitToRenderer(graphics::Renderer& renderer) const;

            [[nodiscard]] std::size_t GetObjectCount() const noexcept;
            
            void Clear() noexcept;

            void CreateTerrain(const TerrainConfig& config = {});
            void DestroyTerrain() noexcept;
            [[nodiscard]] bool HasTerrain() const noexcept;
            [[nodiscard]] Terrain* GetTerrain() noexcept;
            [[nodiscard]] const Terrain* GetTerrain() const noexcept;
            void DrawDebugColliders() const;
            [[nodiscard]] bool CheckCollision(const BoundingBox& bounds) const noexcept;

            [[nodiscard]] physics::VerticalCollisionResult ResolveVerticalMovement(const BoundingBox& bounds, float deltaY)const noexcept;
            [[nodiscard]] bool IsWithinBounds(const BoundingBox& bounds) const noexcept;
            [[nodiscard]] std::optional<physics::RaycastHit> Raycast(const Ray& ray, float maxDistance)const noexcept;
        
        private:
            entities::EntityID m_nextID{1};
            std::unordered_map<entities::EntityID, entities::GameObject> m_objects;

            std::optional<Terrain> m_terrain;
            Transform m_terrainTransform{};
            graphics::RenderComponent m_terrainRenderComponent;
    };
}