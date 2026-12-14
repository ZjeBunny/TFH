#pragma once 
#include <raylib.h>

namespace tfh::config {

    inline constexpr char GAME_TITLE[] = "The Final Harvest";

    namespace window {
        inline constexpr int WIDTH = 1280;
        inline constexpr int HEIGHT = 720;
        inline constexpr int TARGET_FPS = 60;
    }

    namespace camera {
        inline constexpr float MOUSE_SENSIVITY = 0.1f;

        inline constexpr Vector3 POSITION = Vector3{10.0f, 1.7f, 10.0f};
        inline constexpr Vector3 TARGET = Vector3{0.0f, 1.7f, 0.0f};
        inline constexpr Vector3 UP = Vector3{0.0f, 1.0f, 0.0f};
        inline constexpr float FOVY = 75.0f;
        inline constexpr int PROJECTION = CAMERA_PERSPECTIVE;

        inline constexpr float MIN_PITCH = -85.0f;
        inline constexpr float MAX_PITCH = 85.0f;
    }

    namespace graphics {

    }
    

    namespace player {
        inline constexpr float WALK_SPEED = 5.0f;
        inline constexpr float SPRINT_SPEED = 8.0f;

        inline constexpr float EYE_HEIGHT = 1.7f;
        inline constexpr float HEIGHT = 1.8f;
        inline constexpr float RADIUS = 0.3f;

        inline constexpr float GRAVITY = 9.81f;
        inline constexpr float JUMP_SPEED = 5.0f;
        inline constexpr float TERMINAL_VELOCITY = 50.0f;
        inline constexpr float GROUND_SNAP_DISTANCE = 0.2f;

        inline constexpr Vector3 SPAWN_POSITION{
            0.0f, 5.0f, 0.0f
        };
    }

    namespace world {
        inline constexpr Vector3 WORLD_UP = Vector3{0.0f, 1.0f, 0.0f};
        inline constexpr float KILL_PLANE_Y = -50.0f;
        namespace terrain {
            inline constexpr int RESOLUTION = 64;

            inline constexpr float WIDTH = 100.0f;
            inline constexpr float DEPTH = 100.0f;

            inline constexpr float AMPLITUDE = 0.0f;
            inline constexpr float FREQUENCY = 0.1f;

            struct TerrainConfig {
                int resolution{RESOLUTION};

                float width{WIDTH};
                float depth{DEPTH};

                float amplitude{AMPLITUDE};
                float frequency{FREQUENCY};

                float textureTiling{16.0f};
            };
        }
    }
    

    namespace farming {

    }

    namespace animals {

    }

    namespace audio {

    }

    namespace gameplay{
        
    }

    namespace interaction {
        inline constexpr float MAX_DISTANCE = 3.0f;
        inline constexpr int INTERACT_KEY = KEY_E;
    }
}