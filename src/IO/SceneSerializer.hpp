#pragma once

#include "Geometry/Mesh.hpp"
#include <string>

namespace SceneGraph {

class SceneSerializer {
public:
    static bool saveMeshBinary(const std::string& filepath, const Mesh& mesh);
    static bool loadMeshBinary(const std::string& filepath, Mesh& outMesh);
};

} // namespace SceneGraph
