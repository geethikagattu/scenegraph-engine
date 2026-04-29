#pragma once

#include <glm/glm.hpp>
#include "Ray.hpp"

namespace SceneGraph {

class AABB {
public:
    glm::vec3 min;
    glm::vec3 max;

    AABB() 
        : min(std::numeric_limits<float>::max()), 
          max(std::numeric_limits<float>::lowest()) {}
          
    AABB(const glm::vec3& min_, const glm::vec3& max_)
        : min(min_), max(max_) {}

    void expand(const glm::vec3& point);
    void expand(const AABB& other);
    
    glm::vec3 getCenter() const { return (min + max) * 0.5f; }
    glm::vec3 getExtent() const { return max - min; }
    float getSurfaceArea() const;

    bool intersect(const Ray& ray, float& tNear, float& tFar) const;
};

} // namespace SceneGraph
