#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>
#include "MeshLoader.hpp"
#include <iostream>

namespace SceneGraph {

bool MeshLoader::loadOBJ(const std::string& filepath, Mesh& outMesh) {
    tinyobj::ObjReaderConfig reader_config;
    tinyobj::ObjReader reader;

    if (!reader.ParseFromFile(filepath, reader_config)) {
        if (!reader.Error().empty()) {
            std::cerr << "TinyObjReader: " << reader.Error();
        }
        return false;
    }

    if (!reader.Warning().empty()) {
        std::cout << "TinyObjReader: " << reader.Warning();
    }

    auto& attrib = reader.GetAttrib();
    auto& shapes = reader.GetShapes();

    // Loop over shapes
    uint32_t indexOffset = 0;
    for (size_t s = 0; s < shapes.size(); s++) {
        // Loop over faces(polygon)
        size_t index_offset = 0;
        for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {
            size_t fv = size_t(shapes[s].mesh.num_face_vertices[f]);
            
            if (fv != 3) {
                // Non-triangle faces are not supported by our simple engine
                index_offset += fv;
                continue;
            }

            // Loop over vertices in the face.
            for (size_t v = 0; v < fv; v++) {
                // access to vertex
                tinyobj::index_t idx = shapes[s].mesh.indices[index_offset + v];
                
                glm::vec3 vertex;
                vertex.x = attrib.vertices[3 * size_t(idx.vertex_index) + 0];
                vertex.y = attrib.vertices[3 * size_t(idx.vertex_index) + 1];
                vertex.z = attrib.vertices[3 * size_t(idx.vertex_index) + 2];
                
                outMesh.vertices.push_back(vertex);
                outMesh.indices.push_back(indexOffset++);
            }
            index_offset += fv;
        }
    }
    
    return true;
}

} // namespace SceneGraph
