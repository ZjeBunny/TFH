#pragma once 
#include <raylib.h>
#include "../graphics/CameraController.hpp"
#include "../resources/ResourceManager.hpp"
#include "../graphics/Renderer.hpp"
#include "gameplay/Player.hpp"

#include "world/World.hpp"

namespace tfh{

    class Game final{
        public:
            Game();
            ~Game();

            Game(const Game&) = delete;
            Game& operator=(const Game&) = delete;

            void Run();

        private:
            void Update(float deltaTime);
            void Render();
            void DrawDebugHUD() const;  
            graphics::CameraController m_cameraController;
            resources::ResourceManager m_resourceManager;
            graphics::Renderer m_renderer;
            bool m_showDebug{false};

            gameplay::Player m_player{};

            world::World m_world;
            bool m_playerColliding{false};
            std::optional<physics::RaycastHit> m_raycastHit{};
    };
}