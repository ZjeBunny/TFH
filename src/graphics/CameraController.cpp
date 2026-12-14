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
        HandleRotation(deltaTime);
        
        if(IsKeyDown(KEY_L)){
            if(IsCursorHidden()){
                EnableCursor();
            }else{
                DisableCursor();
            }
        }
    }

    Vector3 CameraController::GetHorizontalForward() const noexcept{
        Vector3 forward = GetForward();
        forward.y = 0.0f;

        return Vector3Normalize(forward);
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
        forward = Vector3Normalize(forward);
        return forward;
    }

    Vector3 CameraController::GetRight() const noexcept{
        Vector3 right = Vector3CrossProduct(
            GetHorizontalForward(),
            config::world::WORLD_UP
        );
        right = Vector3Normalize(right); 

        return right;
    }

    void CameraController::SetPosition(Vector3 position) noexcept{
        Vector3 forward = GetForward();

        m_camera.position = position;
        m_camera.target = Vector3Add(position, forward);
    }

    Ray CameraController::GetRay() const noexcept{
        return Ray{
            .position = m_camera.position,
            .direction = GetForward()
        };
    }
}