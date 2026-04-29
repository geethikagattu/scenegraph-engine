#pragma once

#include <vector>
#include <glm/glm.hpp>

namespace SceneGraph {

struct Mesh {
    std::vector<glm::vec3> vertices;
    std::vector<uint32_t> indices;
};

} // namespace SceneGraph
