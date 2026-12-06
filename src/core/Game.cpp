#include "Game.hpp"
#include "Config.hpp"
#include <cassert>

namespace tfh {

    Game::Game() {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);

        InitWindow(
            tfh::config::window::WIDTH,
            tfh::config::window::HEIGHT,
            tfh::config::GAME_TITLE
        );

        SetTargetFPS(tfh::config::window::TARGET_FPS);
        const Model* chicken = &m_resourceManager.LoadModel("assets/models/chicken.glb");
        auto& chicken1 = m_world.CreateObject("Chicken1");
        chicken1.GetTransform().SetPosition({0.0f, 0.5f, 0.0f});
        chicken1.GetRenderComponent() = {
            .model = chicken,
            .tint = WHITE,
            .visible = true
        };

        m_terrain.emplace(world::TerrainConfig{});
    }

    Game::~Game(){
        m_world.Clear();
        m_terrain.reset();
        m_resourceManager.Clear();
        CloseWindow();
    }

    void Game::Run(){
        while (!WindowShouldClose()){
            Update(GetFrameTime());
            Render();
        }
        
    }

    void Game::Update(float deltaTime){
        m_cameraController.Update(deltaTime);
    }

    void Game::Render() {
        m_renderer.BeginFrame(SKYBLUE);
            m_renderer.BeginScene(m_cameraController.GetCamera());
                if(m_terrain && m_terrain->IsValid()){
                    DrawModel(m_terrain->GetModel(), {0.0f, 0.0f, 0.0f}, 1.0f, DARKGREEN);
                }
                m_world.SubmitToRenderer(m_renderer);
                m_renderer.Flush();
            m_renderer.EndScene();

            const auto& stats = m_renderer.GetStats();
            DrawFPS(10, 10);
            DrawText(TextFormat("Objects: %zu", stats.renderedObjects), 10, 35, 20, WHITE);
            DrawText(TextFormat("Meshes: %zu", stats.renderedMeshes), 10, 60, 20, WHITE);
            DrawText(TextFormat("Triangles: %zu", stats.renderedTriangles), 10, 85, 20, WHITE);
        
        m_renderer.EndFrame();

    }
}