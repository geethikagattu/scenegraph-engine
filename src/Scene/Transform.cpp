#include "Transform.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace SceneGraph {

Transform::Transform()
    : m_position(0.0f, 0.0f, 0.0f)
    , m_rotation(1.0f, 0.0f, 0.0f, 0.0f) // Identity quaternion
    , m_scale(1.0f, 1.0f, 1.0f)
{
}

void Transform::setPosition(const glm::vec3& position) {
    m_position = position;
}

void Transform::setRotation(const glm::quat& rotation) {
    m_rotation = rotation;
}

void Transform::setScale(const glm::vec3& scale) {
    m_scale = scale;
}

glm::mat4 Transform::getLocalMatrix() const {
    glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), m_position);
    glm::mat4 rotationMatrix = glm::mat4_cast(m_rotation);
    glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), m_scale);
    
    return translationMatrix * rotationMatrix * scaleMatrix;
}

} // namespace SceneGraph
