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
        const Model* chicken = &m_resourceManager.LoadModel("assets/models/hen.glb");
        auto& chicken1 = m_world.CreateObject("Chicken1");
        chicken1.GetRenderComponent() = {
            .model = chicken,
            .tint = WHITE,
            .visible = true
        };
        m_world.CreateTerrain(world::TerrainConfig{});
        const auto* terrain = m_world.GetTerrain();

        const float x = 10.0f;
        const float z = 5.0f;
        const float y = terrain->GetHeight(x, z);
        chicken1.GetTransform().SetPosition({x, y, z});
        chicken1.GetTransform().SetScale(Vector3{0.3f, 0.3f, 0.3f});
        auto& collider = chicken1.GetColliderComponent();

        collider.localBounds = GetModelBoundingBox(*chicken);
        collider.enabled = true;
        collider.isTrigger = false;
    }

    Game::~Game(){
        m_world.Clear();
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
        if(IsKeyPressed(KEY_F3)){
            m_showDebugColliders = !m_showDebugColliders;
        }
        m_cameraController.Update(deltaTime);

        m_player.Update(deltaTime, m_cameraController.GetHorizontalForward(), m_cameraController.GetRight(), m_world);
        m_playerColliding = m_world.CheckCollision(m_player.GetBounds());

        m_cameraController.SetPosition(m_player.GetEyePosition());
    }

    void Game::Render() {
        m_renderer.BeginFrame(SKYBLUE);
            m_renderer.BeginScene(m_cameraController.GetCamera());
                m_world.SubmitToRenderer(m_renderer);
                m_renderer.Flush();
                if(m_showDebugColliders){
                    m_world.DrawDebugColliders();

                    DrawBoundingBox(m_player.GetBounds(), m_playerColliding ? RED : BLUE);
                }
            m_renderer.EndScene();

            const auto& stats = m_renderer.GetStats();
            DrawFPS(10, 10);
            DrawText(TextFormat("Objects: %zu", stats.renderedObjects), 10, 35, 20, WHITE);
            DrawText(TextFormat("Meshes: %zu", stats.renderedMeshes), 10, 60, 20, WHITE);
            DrawText(TextFormat("Triangles: %zu", stats.renderedTriangles), 10, 85, 20, WHITE);
            DrawText(TextFormat("Position Y: %.3f", m_player.GetPosition().y),10, 110, 20, WHITE);
            DrawText(TextFormat("Velocity Y: %.3f", m_player.GetVelocity().y),10, 135, 20, WHITE);
            DrawText(TextFormat("Grounded: %s", m_player.IsGrounded() ? "true" : "false"),10, 160, 20, WHITE);
            DrawText(TextFormat("Collision: %s", m_playerColliding ? "true" : "false"), 10, 185, 20, m_playerColliding ? RED : BLUE);
        
        m_renderer.EndFrame();

    }
}