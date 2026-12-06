#include "CameraController.hpp"
#include "core/Config.hpp"


namespace tfh::graphics{

    CameraController::CameraController()
    : m_camera{
        .position = config::camera::POSITION,
        .target = config::camera::TARGET,
        .up = config::camera::UP,
        .fovy = config::camera::FOVY,
        .projection = config::camera::PROJECTION
    }
    {}

    void CameraController::Update(float deltaTime){
        HandleMovement(deltaTime);
        HandleRotation(deltaTime);
    }

    void CameraController::HandleMovement(float deltaTime){
        Vector3 forward = GetForward();
        Vector3 right = GetRight(forward);
        Vector3 direction{};

        if(IsKeyDown(KEY_W)){
            direction= Vector3Add(
                direction,
                forward
            );
        }
        if(IsKeyDown(KEY_S)){
            direction= Vector3Subtract(
                direction,
                forward
            );
        }
        if(IsKeyDown(KEY_D)){
            direction= Vector3Add(
                direction,
                right
            );
        }
        if(IsKeyDown(KEY_A)){
            direction= Vector3Subtract(
                direction,
                right
            );
        }
        if (IsKeyPressed(KEY_L)) {
            if (IsCursorHidden()) {
                EnableCursor();
            } else {
                DisableCursor();
            }
        }
        if(IsKeyDown(KEY_UP)){
            m_camera.position.y += 0.1f;
        }
        if(IsKeyDown(KEY_DOWN)){
            m_camera.position.y -= 0.1f;
        }
        if(IsKeyDown(KEY_P)){
            m_camera.position.y = 1.7f;
        }
        

        if (Vector3LengthSqr(direction) == 0.0f)
        return;

        direction = Vector3Normalize(direction);
        const float walkSpeed = IsKeyDown(KEY_LEFT_SHIFT) ? config::player::SPRINT_SPEED : config::player::WALK_SPEED;

        const float speed = walkSpeed * deltaTime;
        
        
        const Vector3 displacement = Vector3Scale(direction, speed);

        m_camera.position = Vector3Add(
            m_camera.position,
            displacement
        );

        m_camera.target = Vector3Add(
            m_camera.target,
            displacement
        );
        
    }

    void CameraController::HandleRotation(float deltaTime){
            Vector2 mouseDelta = GetMouseDelta();    
            m_yaw += mouseDelta.x * config::camera::MOUSE_SENSIVITY;
            m_pitch -= mouseDelta.y * config::camera::MOUSE_SENSIVITY;
            float rYaw = m_yaw * DEG2RAD;
            float rPitch = m_pitch * DEG2RAD;

            m_pitch = Clamp(
                m_pitch,
                config::camera::MIN_PITCH,
                config::camera::MAX_PITCH
            );

            Vector3 forward{
                .x = (std::sin(rYaw) * std::cos(rPitch)),
                .y = (std::sin(rPitch)),
                .z = ((-std::cos(rYaw)) * std::cos(rPitch))
            };

            m_camera.target = Vector3Add(
                m_camera.position,
                forward
            );
    }


    const Camera3D& CameraController::GetCamera() const noexcept {
        return m_camera;
    }

    Vector3 CameraController::GetForward() const noexcept {
         Vector3 forward = Vector3Subtract(
            m_camera.target,
            m_camera.position
        );
        forward.y = 0.0f;
        forward = Vector3Normalize(forward);
        return forward;
    }

    Vector3 CameraController::GetRight(Vector3 forward) const noexcept{
        Vector3 right = Vector3CrossProduct(
            forward,
            m_camera.up
        );
        right = Vector3Normalize(right); 

        return right;
    }
}