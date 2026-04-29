#pragma once

#include "AABB.hpp"
#include "Mesh.hpp"
#include <vector>

namespace SceneGraph {

struct BVHNode {
    AABB bounds;
    uint32_t leftFirst; // index to left child if not leaf, else first triangle index
    uint32_t triangleCount; // > 0 means leaf

    bool isLeaf() const { return triangleCount > 0; }
};

struct Intersection {
    float t;
    uint32_t triangleIndex;
    bool hit;
};

class BVHTree {
public:
    void build(const Mesh* mesh);
    Intersection intersect(const Ray& ray) const;

private:
    void updateNodeBounds(uint32_t nodeIdx);
    void subdivide(uint32_t nodeIdx);
    float evaluateSAH(const BVHNode& node, int axis, float pos);
    float findBestSplitPlane(const BVHNode& node, int& axis, float& splitPos);
    
    bool intersectTriangle(const Ray& ray, uint32_t triIdx, float& t) const;
    void intersectNode(uint32_t nodeIdx, const Ray& ray, Intersection& outHit) const;

    const Mesh* m_mesh;
    std::vector<BVHNode> m_nodes;
    std::vector<uint32_t> m_triIndices; // Indirection array for triangles
    uint32_t m_nodesUsed;
};

} // namespace SceneGraph
