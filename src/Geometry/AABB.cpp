#include "AABB.hpp"

namespace SceneGraph {

void AABB::expand(const glm::vec3& point) {
    min = glm::min(min, point);
    max = glm::max(max, point);
}

void AABB::expand(const AABB& other) {
    min = glm::min(min, other.min);
    max = glm::max(max, other.max);
}

float AABB::getSurfaceArea() const {
    glm::vec3 e = getExtent();
    // 2 * (xy + xz + yz)
    return 2.0f * (e.x * e.y + e.x * e.z + e.y * e.z);
}

bool AABB::intersect(const Ray& ray, float& tNear, float& tFar) const {
    glm::vec3 t0 = (min - ray.origin) * ray.invDirection;
    glm::vec3 t1 = (max - ray.origin) * ray.invDirection;

    glm::vec3 tMin = glm::min(t0, t1);
    glm::vec3 tMax = glm::max(t0, t1);

    tNear = glm::max(glm::max(tMin.x, tMin.y), tMin.z);
    tFar = glm::min(glm::min(tMax.x, tMax.y), tMax.z);

    return tNear <= tFar && tFar >= 0.0f;
}

} // namespace SceneGraph
