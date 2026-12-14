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

    void Player::Update(float deltaTime, Vector3 forward, Vector3 right, const world::World& world){
        if(!std::isfinite(deltaTime) || deltaTime <= 0.0f){
            return;
        }
        HandleMovement(forward, right);

        IntegrateHorizontalMovement(deltaTime, world);

        HandleJump();

        ApplyGravity(deltaTime);

        const bool wasGrounded = m_grounded;

        const bool groundedOnObject = IntegrateVerticalMovement(deltaTime, world);

        m_grounded = wasGrounded;

        const auto* terrain = world.GetTerrain();
        if(terrain != nullptr){
            ResolveGroundCollision(*terrain);
        }else{
            m_grounded = false;
        }

        m_grounded = m_grounded || groundedOnObject;

        const Vector3 position = GetPosition();

        if(!std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z) 
        || position.y < config::world::KILL_PLANE_Y){
            Respawn();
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
        direction.y = 0.0f;
        direction = Vector3Normalize(direction);
        const float speed = IsKeyDown(KEY_LEFT_SHIFT) ? m_sprintSpeed : m_walkSpeed;
        m_velocity.x = direction.x * speed;
        m_velocity.z = direction.z * speed;
    }

    void Player::ApplyGravity(float deltaTime) noexcept{
        m_velocity.y -= m_gravity * deltaTime;
        m_velocity.y = std::max(m_velocity.y, -m_terminalVelocity);
    }

    bool Player::IntegrateVerticalMovement(float deltaTime, const world::World& world) noexcept{
        float deltaY = m_velocity.y * deltaTime;

        physics::VerticalCollisionResult result = world.ResolveVerticalMovement(GetBounds(), deltaY);

        m_transform.Translate({0.0f, result.allowedDeltaY, 0.0f});

        if(result.hitFloor || result.hitCeiling){
            m_velocity.y = 0.0f;
        }

        return result.hitFloor;
    }

    void Player::IntegrateHorizontalMovement(float deltaTime, const world::World& world) noexcept{
        Vector3 playerPosition = m_transform.GetPosition();

        const float deltaX = m_velocity.x * deltaTime;
        const float deltaZ = m_velocity.z * deltaTime;

        if(deltaX != 0.0f){
            Vector3 candidate = playerPosition;
            candidate.x += deltaX;

            BoundingBox candidateBounds = GetBoundsAt(candidate);

            if(!world.IsWithinBounds(candidateBounds) || world.CheckCollision(candidateBounds)){
                m_velocity.x = 0;
            }else{
                playerPosition = candidate;
            }
        }

        if(deltaZ != 0.0f){
            Vector3 candidate = playerPosition;
            candidate.z += deltaZ;

            BoundingBox candidateBounds = GetBoundsAt(candidate);

            if(!world.IsWithinBounds(candidateBounds) || world.CheckCollision(candidateBounds)){
                m_velocity.z = 0;
            }else{
                playerPosition = candidate;
            }
        }

        m_transform.SetPosition(playerPosition);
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

    void Player::Respawn() noexcept{
        m_transform.SetPosition(config::player::SPAWN_POSITION);
        m_velocity = {0.0f, 0.0f, 0.0f};
        m_grounded = false;
    }
} 
