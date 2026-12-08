#include "Transform.hpp"

namespace tfh {

    Vector3 Transform::GetPosition(){
        return m_position;
    }

    Quaternion Transform::GetRotation(){
        return m_rotation;
    }

    Vector3 Transform::GetScale(){
        return m_scale;
    }

    void Transform::SetPosition(Vector3 position){
        m_position = position;
    }

    void Transform::SetRotation(Quaternion rotation){
        
    }

    void Transform::Reset(){
        m_position = Vector3(0.0f, 0.0f, 0.0f);
        m_rotation = Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
        m_scale    = Vector3(1.0f, 1.0f, 1.0f);
    }
}