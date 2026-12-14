#include "Game.hpp"
#include "Config.hpp"
#include <cassert>
#include <raymath.h>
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

        auto& interaction = chicken1.GetInteractionComponent();
        interaction.enabled = true;
        interaction.prompt = "Inspect Chicken";
        interaction.type = gameplay::interaction::InteractionType::Inspect;

        const Model* henHouse = &m_resourceManager.LoadModel("assets/models/hen_house.glb");
        auto& henHouse1 = m_world.CreateObject("HenHouse1");

        henHouse1.GetRenderComponent() = {
            .model = henHouse,
            .tint = WHITE,
            .visible = true
        };
        henHouse1.GetTransform().SetPosition(Vector3{40.0f, terrain->GetHeight(20.0f, 20.0f), 40.0f});
        auto& henHouseCollider = henHouse1.GetColliderComponent();
        henHouseCollider.enabled = true;
        henHouseCollider.localBounds = GetModelBoundingBox(*henHouse);
        henHouseCollider.isTrigger = false;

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

        m_raycastHit = m_world.Raycast(m_cameraController.GetRay(), config::interaction::MAX_DISTANCE);
    }

    void Game::Render() {
        m_renderer.BeginFrame(SKYBLUE);
            m_renderer.BeginScene(m_cameraController.GetCamera());
                m_world.SubmitToRenderer(m_renderer);
                m_renderer.Flush();
                if(m_showDebug){
                    m_world.DrawDebugColliders();
                    const Ray ray = m_cameraController.GetRay();
                    const Vector3 end = Vector3Add(ray.position, Vector3Scale(ray.direction, config::interaction::MAX_DISTANCE));
                    DrawBoundingBox(m_player.GetBounds(), m_playerColliding ? RED : BLUE);
                    DrawLine3D(ray.position, end, RED);
                    DrawSphere(end, 0.03f, RED);
                    if(m_raycastHit.has_value()){
                        const auto& hit = *m_raycastHit;

                        DrawSphere(hit.point, 0.03f, YELLOW);

                        const Vector3 normalEnd = Vector3Add(
                            hit.point,
                            Vector3Scale(hit.normal, 0.3f)
                        );

                        DrawLine3D(hit.point, normalEnd, YELLOW);

                        const auto* object = m_world.GetObject(hit.entityID);

                        if(object != nullptr){
                            DrawBoundingBox(
                                object->GetWorldBounds(),
                                ORANGE
                            );
                        }
                    }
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
        if(m_raycastHit.has_value()){
            const auto& hit = *m_raycastHit;

            const auto* object = m_world.GetObject(hit.entityID);

            if(object != nullptr){
                DrawText(
                    TextFormat("Target: %s", object->GetName().c_str()),
                    x, y, fontSize, ORANGE
                );
                y += spacing;

                DrawText(
                    TextFormat("Hit distance: %.3f m", hit.distance),
                    x, y, fontSize, WHITE
                );
                y += spacing;
            }
            if(object->HasInteraction()){
                const auto& interaction =
                    object->GetInteractionComponent();

                DrawText(
                    interaction.prompt.c_str(),
                    x, y, fontSize, GREEN
                );

                y += spacing;
            }
        }else{
            DrawText("Target: None", x, y, fontSize, GRAY);
            y += spacing;
        }
        
    }
}