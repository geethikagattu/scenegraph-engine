#pragma once

#include <glm/glm.hpp>
#include <limits>
#include <algorithm>

namespace SceneGraph {

struct Ray {
    glm::vec3 origin;
    glm::vec3 direction;
    glm::vec3 invDirection;
    
    Ray(const glm::vec3& o, const glm::vec3& d)
        : origin(o), direction(glm::normalize(d))
    {
        invDirection = glm::vec3(
            1.0f / direction.x,
            1.0f / direction.y,
            1.0f / direction.z
        );
    }
};

} // namespace SceneGraph
