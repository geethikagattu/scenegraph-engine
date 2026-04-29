#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace SceneGraph {

class Transform {
public:
    Transform();

    const glm::vec3& getPosition() const { return m_position; }
    void setPosition(const glm::vec3& position);

    const glm::quat& getRotation() const { return m_rotation; }
    void setRotation(const glm::quat& rotation);

    const glm::vec3& getScale() const { return m_scale; }
    void setScale(const glm::vec3& scale);

    glm::mat4 getLocalMatrix() const;

private:
    glm::vec3 m_position;
    glm::quat m_rotation;
    glm::vec3 m_scale;
};

} // namespace SceneGraph
