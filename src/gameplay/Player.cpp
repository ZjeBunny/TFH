#include "Player.hpp"
#include <raymath.h>
#include "world/Terrain.hpp"
#include <algorithm>

namespace tfh::gameplay{
    Player::Player() : Player(config::player::SPAWN_POSITION){}
    Player::Player(Vector3 position) noexcept {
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

    void Player::Update(float deltaTime, Vector3 forward, Vector3 rifght, const world::Terrain* terrain){
        HandleMovement(deltaTime, forward, rifght);

        HandleJump();

        ApplyGravity(deltaTime);

        IntegrateVerticalMovement(deltaTime);

        if(terrain != nullptr){
            ResolveGroundCollision(*terrain);
        }else{
            m_grounded = false;
        }
    }

    void Player::ResolveGroundCollision(const world::Terrain& terrain) noexcept{
        Vector3 position = m_transform.GetPosition();
        if(!terrain.IsValid()){
            m_grounded = false;
            return;
        }

        if(!terrain.Contains(position.x, position.z)){
            m_grounded = false;
            return;
        }

        float groundHeight = terrain.GetHeight(position.x, position.z);

        const float distanceToGround = position.y - groundHeight;
        const bool isFalling = m_velocity.y <= 0.0f;
        const bool hasCollision = distanceToGround <= 0.0f;
        const bool canSnap = m_grounded && distanceToGround <= m_groundSnapDistance;

        if(isFalling && (hasCollision || canSnap)){
            position.y = groundHeight;
            SetPosition(position);

            m_velocity.y = 0.0f;
            m_grounded = true;
        }else{
            m_grounded = false;
        }
    }

    void Player::HandleMovement(float deltaTime, Vector3 forward, Vector3 right){
        Vector3 direction{};

        if(IsKeyDown(KEY_W)){
            direction= Vector3Add(direction, forward);
        }
        if(IsKeyDown(KEY_S)){
            direction= Vector3Subtract(direction, forward);
        }
        if(IsKeyDown(KEY_D)){
            direction= Vector3Add(direction, right);
        }
        if(IsKeyDown(KEY_A)){
            direction= Vector3Subtract(direction, right);
        }

        if(Vector3LengthSqr(direction) == 0.0f) {
            m_velocity.x = 0.0f;
            m_velocity.z = 0.0f;
            return;
        }

        const float speed = IsKeyDown(KEY_LEFT_SHIFT) ? m_sprintSpeed : m_walkSpeed;
        m_velocity.x = direction.x * speed;
        m_velocity.z = direction.z * speed;

        const Vector3 displacement{m_velocity.x * deltaTime,0.0f, m_velocity.z * deltaTime};

        m_transform.Translate(displacement);
    }

    void Player::ApplyGravity(float deltaTime) noexcept{
        m_velocity.y -= m_gravity * deltaTime;
        m_velocity.y = std::max(m_velocity.y, -m_terminalVelocity);
    }

    void Player::IntegrateVerticalMovement(float deltaTime) noexcept{
        float displacementY = m_velocity.y * deltaTime;

        Vector3 displacement = {0.0f, displacementY, 0.0f};

        m_transform.Translate(displacement);
    }

    void Player::HandleJump() noexcept{
        if(IsKeyPressed(KEY_SPACE) && m_grounded){
            m_velocity.y = m_jumpSpeed;
            m_grounded = false;
        }
    }
} 
