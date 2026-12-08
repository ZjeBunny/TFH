#pragma once
#include <raylib.h>
#include "core/Transform.hpp"
#include "core/Config.hpp"

namespace tfh::gameplay{
    
    class Player final{
        public:
            Player();

            explicit Player(Vector3 position) noexcept;

            void SetPosition(Vector3 position) noexcept;
            void SetVelocity(Vector3 velocity) noexcept;

            [[nodiscard]] Vector3 GetPosition() const noexcept;
            [[nodiscard]] Vector3 GetVelocity() const noexcept;
            [[nodiscard]] Vector3 GetEyePosition() const noexcept;
            [[nodiscard]] float GetHeight() const noexcept;
            [[nodiscard]] float GetRadius() const noexcept;
            [[nodiscard]] bool IsGrounded() const noexcept;

            void Update(float deltaTime, Vector3 forward, Vector3 right) ;
            void HandleMovement(float deltaTime, Vector3 forward, Vector3 right);

 
        private:
            Transform m_transform{};
            Vector3 m_velocity{};
            bool m_grounded{false};

            float m_walkSpeed{config::player::WALK_SPEED};
            float m_sprintSpeed{config::player::SPRINT_SPEED};

            float m_eyeHeight{config::player::EYE_HEIGHT};
            float m_height{config::player::HEIGHT};
            float m_radius{config::player::RADIUS};
    };
} 
