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
} 
