#include "Player.hpp"
#include <raymath.h>
#include "world/World.hpp"
#include "world/Terrain.hpp"
#include <algorithm>
#include "physics/AABB.hpp"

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

    void Player::Update(float deltaTime, Vector3 forward, Vector3 rifght, const world::World& world){
        HandleMovement(forward, rifght);

        IntegrateHorizontalMovement(deltaTime, world);

        HandleJump();

        ApplyGravity(deltaTime);

        IntegrateVerticalMovement(deltaTime);

        const auto* terrain = world.GetTerrain();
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

    void Player::HandleMovement(Vector3 forward, Vector3 right){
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

    void Player::IntegrateHorizontalMovement(float deltaTime, const world::World& world) noexcept{
        Vector3 displacement {
            .x = m_velocity.x * deltaTime,
            .y = 0,
            .z = m_velocity.z * deltaTime
        };

        Vector3 playerPosition = m_transform.GetPosition();

        Vector3 potentialPosition = Vector3Add(playerPosition, displacement);
        BoundingBox potenitialBounds = GetBoundsAt(potentialPosition);

        if(world.CheckCollision(potenitialBounds)){
            m_velocity.x = 0;
            m_velocity.z = 0;
            return;
        }

        m_transform.SetPosition(potentialPosition);
    }

    void Player::HandleJump() noexcept{
        if(IsKeyPressed(KEY_SPACE) && m_grounded){
            m_velocity.y = m_jumpSpeed;
            m_grounded = false;
        }
    }

    BoundingBox Player::GetBoundsAt(Vector3 position) const noexcept{
        float radius{m_radius}, height{m_height};

        Vector3 min {
            .x = position.x - radius,
            .y = position.y,
            .z = position.z - radius
        };

        Vector3 max {
            .x = position.x + radius,
            .y = position.y + height,
            .z = position.z + radius
        };

        return BoundingBox{min, max};
    }

    BoundingBox Player::GetBounds() const noexcept{
        return GetBoundsAt(m_transform.GetPosition());
    }
} 
