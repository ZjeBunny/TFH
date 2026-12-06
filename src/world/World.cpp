#include "World.hpp"
#include <utility>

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
        for(const auto& [id, object] : m_objects){
            if(!object.IsActive()){
                continue;
            }

            renderer.Submit(object.GetTransform(), object.GetRenderComponent());
        }
    }

    void World::Clear() noexcept {
        m_objects.clear();
    }

    std::size_t World::GetObjectCount() const noexcept {
        return m_objects.size();
    }
}