#pragma once
#include <raylib.h>
#include <raymath.h>

namespace tfh::graphics{

    class CameraController final{
        public:
            CameraController();

            void Update(float deltaTime);

            void SetTarget(Vector3 target) noexcept;
            void SetPosition(Vector3 position) noexcept;

            [[nodiscard]] const Camera3D& GetCamera() const noexcept;
            [[nodiscard]] Vector3 GetForward() const noexcept;
            [[nodiscard]] Vector3 GetRight() const noexcept;
            [[nodiscard]] Vector3 GetHorizontalForward() const noexcept;
            [[nodiscard]] Ray GetRay() const noexcept;

        private:
            Camera3D m_camera{};
            float m_moveSpeed{};

            void HandleRotation(float deltaTime);

            float m_yaw = 0.0f;
            float m_pitch = 0.0f;

    };
}