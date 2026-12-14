#include "Game.hpp"
#include "Config.hpp"
#include <cassert>
#include <cmath>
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
            m_showDebug = !m_showDebug;
        }
        m_cameraController.Update(deltaTime);

        m_player.Update(deltaTime, m_cameraController.GetHorizontalForward(), m_cameraController.GetRight(), m_world);
        m_playerColliding = m_showDebug && m_world.CheckCollision(m_player.GetBounds());

        m_cameraController.SetPosition(m_player.GetEyePosition());
    }

    void Game::Render() {
        m_renderer.BeginFrame(SKYBLUE);
            m_renderer.BeginScene(m_cameraController.GetCamera());
                m_world.SubmitToRenderer(m_renderer);
                m_renderer.Flush();
                if(m_showDebug){
                    m_world.DrawDebugColliders();

                    DrawBoundingBox(m_player.GetBounds(), m_playerColliding ? RED : BLUE);
                }
            m_renderer.EndScene();
            if(m_showDebug){
                DrawDebugHUD();
            }
        m_renderer.EndFrame();

    }

    void Game::DrawDebugHUD() const {
    const auto& stats = m_renderer.GetStats();

    const Vector3 position = m_player.GetPosition();
    const Vector3 velocity = m_player.GetVelocity();

    const float speed = std::sqrt(
        velocity.x * velocity.x +
        velocity.z * velocity.z
    );

    constexpr int x = 10;
    constexpr int fontSize = 20;
    constexpr int spacing = 25;

    int y = 10;

    DrawFPS(x, y);
    y += spacing;

    DrawText(TextFormat("Objects: %zu", stats.renderedObjects),
        x, y, fontSize, WHITE);
    y += spacing;

    DrawText(TextFormat("Meshes: %zu", stats.renderedMeshes),
        x, y, fontSize, WHITE);
    y += spacing;

    DrawText(TextFormat("Triangles: %zu", stats.renderedTriangles),
        x, y, fontSize, WHITE);
    y += spacing;

    DrawText(TextFormat("Position: %.3f %.3f %.3f",
        position.x, position.y, position.z),
        x, y, fontSize, WHITE);
    y += spacing;

    DrawText(TextFormat("Velocity: %.3f %.3f %.3f",
        velocity.x, velocity.y, velocity.z),
        x, y, fontSize, WHITE);
    y += spacing;

    DrawText(TextFormat("Speed: %.3f m/s", speed),
        x, y, fontSize, WHITE);
    y += spacing;

    DrawText(TextFormat("Grounded: %s",
        m_player.IsGrounded() ? "true" : "false"),
        x, y, fontSize, m_player.IsGrounded() ? GREEN : RED);
    y += spacing;

    DrawText(TextFormat("Collision: %s",
        m_playerColliding ? "true" : "false"),
        x, y, fontSize, m_playerColliding ? RED : GREEN);
    y += spacing;

    DrawText(TextFormat("Frame time: %.2f ms",
        GetFrameTime() * 1000.0f),
        x, y, fontSize, WHITE);
    y += spacing;

    DrawText("F3 - Debug Info", x, y, fontSize, GRAY);
}
}