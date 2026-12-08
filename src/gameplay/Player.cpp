#include "Player.hpp"
#include <raymath.h>

namespace tfh::gameplay{
    Player::Player() : Player(config::player::SPAWN_POSITION){}
    Player::Player(Vector3 position) {
        m_transform.SetPosition(position);
    }

    void Player::SetPosition(Vector3 position) noexcept{
        m_transform.SetPosition(position);
    }

    void Player::SetVelocity(Vector3 velocity) noexcept{
        m_velocity = velocity;
    }

    Vector3 Player::GetPosition() const noexcept{
        return m_transform.GetPosition();
    }

    Vector3 Player::GetVelocity() const noexcept{
        return m_velocity;
    }
    
    Vector3 Player::GetEyePosition() const noexcept{
        return Vector3Add(m_transform.GetPosition(), {0.0f, m_eyeHeight, 0.0f});
    }

    float Player::GetHeight() const noexcept{
        return m_height;
    }

    float Player::GetRadius() const noexcept{
        return m_radius;
    }

    bool Player::IsGrounded() const noexcept{
        return m_grounded;
    }

    void Player::Update(float deltaTime, Vector3 forward, Vector3 rifght){
        HandleMovement(deltaTime, forward, rifght);
    }

    void Player::HandleMovement(float deltaTime, Vector3 forward, Vector3 right){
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
            direction.y += 0.1f;
        }
        if(IsKeyDown(KEY_DOWN)){
            direction.y -= 0.1f;
        }
        if(IsKeyDown(KEY_P)){
           direction.y = 1.7f;
        }

        if(Vector3LengthSqr(direction) == 0.0f) return;

        direction = Vector3Normalize(direction);
        float speed = IsKeyDown(KEY_LEFT_SHIFT) ? m_sprintSpeed : m_walkSpeed;
        speed *= deltaTime;

        const Vector3 displacement = Vector3Scale(direction, speed);
        m_velocity = displacement;
        m_velocity.y = 0.0f;

        m_transform.Translate(displacement);

    }
} 
