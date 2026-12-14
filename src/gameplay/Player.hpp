#pragma once
#include <raylib.h>
#include "core/Transform.hpp"
#include "core/Config.hpp"

namespace tfh::world{
    class Terrain;
    class World;
}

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
            [[nodiscard]] BoundingBox GetBounds() const noexcept;
            [[nodiscard]] BoundingBox GetBoundsAt(Vector3 position) const noexcept;

            void Update(float deltaTime, Vector3 forward, Vector3 right, const world::World& world) ;
            void HandleMovement(Vector3 forward, Vector3 right);
            void ApplyGravity(float deltaTime) noexcept;
            bool IntegrateVerticalMovement(float deltaTime, const world::World& world) noexcept;
            void IntegrateHorizontalMovement(float deltaTime, const world::World& world) noexcept;
            void ResolveGroundCollision(const world::Terrain& terrain) noexcept;
            void Respawn() noexcept;

        private:
            void HandleJump() noexcept;

            Transform m_transform{};
            Vector3 m_velocity{};
            bool m_grounded{false};

            float m_walkSpeed{config::player::WALK_SPEED};
            float m_sprintSpeed{config::player::SPRINT_SPEED};
            float m_jumpSpeed{config::player::JUMP_SPEED};

            float m_eyeHeight{config::player::EYE_HEIGHT};
            float m_height{config::player::HEIGHT};
            float m_radius{config::player::RADIUS};

            float m_gravity{config::player::GRAVITY};
            float m_terminalVelocity{config::player::TERMINAL_VELOCITY};
            float m_groundSnapDistance{config::player::GROUND_SNAP_DISTANCE};
    };
} 
