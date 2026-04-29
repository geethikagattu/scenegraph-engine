#include <iostream>
#include <chrono>
#include "IO/MeshLoader.hpp"
#include "IO/SceneSerializer.hpp"
#include "Geometry/BVH.hpp"

using namespace SceneGraph;

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <model.obj>\n";
        return 1;
    }

    std::string filepath = argv[1];
    Mesh mesh;

    std::cout << "Loading mesh from " << filepath << "...\n";
    auto start = std::chrono::high_resolution_clock::now();
    
    if (!MeshLoader::loadOBJ(filepath, mesh)) {
        std::cerr << "Failed to load mesh.\n";
        return 1;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "Loaded " << mesh.indices.size() / 3 << " triangles in " 
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << " ms.\n";

    std::cout << "Building BVH...\n";
    start = std::chrono::high_resolution_clock::now();
    
    BVHTree bvh;
    bvh.build(&mesh);
    
    end = std::chrono::high_resolution_clock::now();
    std::cout << "BVH built in " 
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << " ms.\n";

    std::cout << "Testing Raycast...\n";
    Ray ray(glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3(0.0f, 0.0f, -1.0f));
    
    start = std::chrono::high_resolution_clock::now();
    Intersection hit = bvh.intersect(ray);
    end = std::chrono::high_resolution_clock::now();
    
    double ms = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count() / 1e6;
    std::cout << "Raycast took " << ms << " ms.\n";
    if (hit.hit) {
        std::cout << "Hit triangle " << hit.triangleIndex << " at t=" << hit.t << "\n";
    } else {
        std::cout << "No hit.\n";
    }

    std::string binPath = filepath + ".bin";
    std::cout << "Saving to binary format " << binPath << "...\n";
    SceneSerializer::saveMeshBinary(binPath, mesh);
    
    return 0;
}
