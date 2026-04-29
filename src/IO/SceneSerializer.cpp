#include "SceneSerializer.hpp"
#include <fstream>
#include <iostream>

namespace SceneGraph {

bool SceneSerializer::saveMeshBinary(const std::string& filepath, const Mesh& mesh) {
    std::ofstream out(filepath, std::ios::binary);
    if (!out) return false;
    
    // Write header/magic number
    uint32_t magic = 0x53474D53; // "SGMS"
    out.write(reinterpret_cast<const char*>(&magic), sizeof(magic));
    
    // Write counts
    uint32_t numVertices = static_cast<uint32_t>(mesh.vertices.size());
    uint32_t numIndices = static_cast<uint32_t>(mesh.indices.size());
    out.write(reinterpret_cast<const char*>(&numVertices), sizeof(numVertices));
    out.write(reinterpret_cast<const char*>(&numIndices), sizeof(numIndices));
    
    // Write data
    out.write(reinterpret_cast<const char*>(mesh.vertices.data()), numVertices * sizeof(glm::vec3));
    out.write(reinterpret_cast<const char*>(mesh.indices.data()), numIndices * sizeof(uint32_t));
    
    return true;
}

bool SceneSerializer::loadMeshBinary(const std::string& filepath, Mesh& outMesh) {
    std::ifstream in(filepath, std::ios::binary);
    if (!in) return false;
    
    uint32_t magic;
    in.read(reinterpret_cast<char*>(&magic), sizeof(magic));
    if (magic != 0x53474D53) return false; // Invalid magic number
    
    uint32_t numVertices, numIndices;
    in.read(reinterpret_cast<char*>(&numVertices), sizeof(numVertices));
    in.read(reinterpret_cast<char*>(&numIndices), sizeof(numIndices));
    
    outMesh.vertices.resize(numVertices);
    outMesh.indices.resize(numIndices);
    
    in.read(reinterpret_cast<char*>(outMesh.vertices.data()), numVertices * sizeof(glm::vec3));
    in.read(reinterpret_cast<char*>(outMesh.indices.data()), numIndices * sizeof(uint32_t));
    
    return true;
}

} // namespace SceneGraph
