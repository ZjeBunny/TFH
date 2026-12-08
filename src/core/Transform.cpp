#include "Transform.hpp"
#include <raymath.h>

namespace tfh {

    Vector3 Transform::GetPosition() const noexcept{
        return m_position;
    }

    Quaternion Transform::GetRotation() const noexcept{
        return m_rotation;
    }

    Vector3 Transform::GetScale() const noexcept{
        return m_scale;
    }

    void Transform::SetPosition(Vector3 position) noexcept{
        m_position = position;
    }

    void Transform::SetRotation(Quaternion rotation) noexcept{
        if(QuaternionLength(rotation) == 0.0f) return;
        m_rotation = QuaternionNormalize(rotation);
    }

    void Transform::SetScale(Vector3 scale) noexcept{
        m_scale = scale;
    }

    void Transform::Translate(Vector3 offset) noexcept{
        m_position = Vector3Add(
            m_position,
            offset
        );
    }

    void Transform::SetEulerAngles(Vector3 degrees) noexcept{
        m_rotation = QuaternionFromEuler(
            degrees.x * DEG2RAD,
            degrees.y * DEG2RAD,
            degrees.z * DEG2RAD
        );
    }

    void Transform::Rotate(Quaternion rotation) noexcept{
        SetRotation(
            QuaternionMultiply(rotation, m_rotation)
        );
    }
    
    Vector3 Transform::GetForward() const noexcept{
        Vector3 forward = Vector3RotateByQuaternion(
            {0.0f, 0.0f, -1.0f},
            m_rotation
        );
        return forward;
    }

    Vector3 Transform::GetRight() const noexcept{
        Vector3 right = Vector3RotateByQuaternion(
            {1.0f, 0.0f, 0.0f},
            m_rotation
        );
        return right;
    }

    Vector3 Transform::GetUp() const noexcept{
        Vector3 up = Vector3RotateByQuaternion(
            {0.0f, 1.0f, 0.0f},
            m_rotation
        );
        return up;
    }

    Matrix Transform::GetMatrix() const noexcept{
        Matrix scale = MatrixScale(
            m_scale.x, 
            m_scale.y,
            m_scale.z
        );
        
        Matrix rotation = QuaternionToMatrix(m_rotation);

        Matrix translate = MatrixTranslate(
            m_position.x,
            m_position.y,
            m_position.z
        );

        Matrix scaleRotation = MatrixMultiply(
            scale,
            rotation
        );

        Matrix matrix = MatrixMultiply(
            scaleRotation,
            translate
        );

        return matrix;
    }

    void Transform::Reset() noexcept{
        m_position = Vector3(0.0f, 0.0f, 0.0f);
        m_rotation = Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
        m_scale    = Vector3(1.0f, 1.0f, 1.0f);
    }
}