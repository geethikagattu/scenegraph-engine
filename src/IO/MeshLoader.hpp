#pragma once

#include "Geometry/Mesh.hpp"
#include <string>

namespace SceneGraph {

class MeshLoader {
public:
    static bool loadOBJ(const std::string& filepath, Mesh& outMesh);
};

} // namespace SceneGraph
