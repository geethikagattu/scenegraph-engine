#include "BVH.hpp"
#include <iostream>

namespace SceneGraph {

void BVHTree::build(const Mesh* mesh) {
    m_mesh = mesh;
    uint32_t numTriangles = m_mesh->indices.size() / 3;
    
    m_triIndices.resize(numTriangles);
    for (uint32_t i = 0; i < numTriangles; ++i) {
        m_triIndices[i] = i;
    }
    
    // Max nodes is 2N-1
    m_nodes.resize(numTriangles * 2);
    m_nodesUsed = 1; // Root node is index 0
    
    BVHNode& root = m_nodes[0];
    root.leftFirst = 0;
    root.triangleCount = numTriangles;
    
    updateNodeBounds(0);
    subdivide(0);
}

void BVHTree::updateNodeBounds(uint32_t nodeIdx) {
    BVHNode& node = m_nodes[nodeIdx];
    node.bounds.min = glm::vec3(1e30f);
    node.bounds.max = glm::vec3(-1e30f);
    
    for (uint32_t i = 0; i < node.triangleCount; ++i) {
        uint32_t triIdx = m_triIndices[node.leftFirst + i];
        
        for (int j = 0; j < 3; ++j) {
            uint32_t vertIdx = m_mesh->indices[triIdx * 3 + j];
            node.bounds.expand(m_mesh->vertices[vertIdx]);
        }
    }
}

float BVHTree::findBestSplitPlane(const BVHNode& node, int& axis, float& splitPos) {
    float bestCost = 1e30f;
    int bestAxis = -1;
    float bestPos = 0.0f;
    
    for (int a = 0; a < 3; ++a) {
        float boundsMin = 1e30f, boundsMax = -1e30f;
        for (uint32_t i = 0; i < node.triangleCount; ++i) {
            uint32_t triIdx = m_triIndices[node.leftFirst + i];
            glm::vec3 centroid(0.0f);
            for (int j = 0; j < 3; ++j) {
                centroid += m_mesh->vertices[m_mesh->indices[triIdx * 3 + j]];
            }
            centroid *= 1.0f / 3.0f;
            
            boundsMin = std::min(boundsMin, centroid[a]);
            boundsMax = std::max(boundsMax, centroid[a]);
        }
        
        if (boundsMin == boundsMax) continue;
        
        // Use 8 bins
        const int BINS = 8;
        for (int i = 1; i < BINS; ++i) {
            float candidatePos = boundsMin + (boundsMax - boundsMin) * ((float)i / BINS);
            float cost = evaluateSAH(node, a, candidatePos);
            if (cost < bestCost) {
                bestPos = candidatePos;
                bestAxis = a;
                bestCost = cost;
            }
        }
    }
    
    axis = bestAxis;
    splitPos = bestPos;
    return bestCost;
}

float BVHTree::evaluateSAH(const BVHNode& node, int axis, float pos) {
    AABB leftBox, rightBox;
    int leftCount = 0, rightCount = 0;
    
    for (uint32_t i = 0; i < node.triangleCount; ++i) {
        uint32_t triIdx = m_triIndices[node.leftFirst + i];
        glm::vec3 centroid(0.0f);
        AABB triBox;
        for (int j = 0; j < 3; ++j) {
            glm::vec3 v = m_mesh->vertices[m_mesh->indices[triIdx * 3 + j]];
            centroid += v;
            triBox.expand(v);
        }
        centroid *= 1.0f / 3.0f;
        
        if (centroid[axis] < pos) {
            leftCount++;
            leftBox.expand(triBox);
        } else {
            rightCount++;
            rightBox.expand(triBox);
        }
    }
    
    float cost = leftCount * leftBox.getSurfaceArea() + rightCount * rightBox.getSurfaceArea();
    return cost > 0 ? cost : 1e30f;
}

void BVHTree::subdivide(uint32_t nodeIdx) {
    BVHNode& node = m_nodes[nodeIdx];
    
    // Termination condition: <= 2 triangles
    if (node.triangleCount <= 2) return;
    
    // Find best split
    float bestCost = 1e30f;
    int bestAxis = -1;
    float bestPos = 0;
    
    for (int a = 0; a < 3; ++a) {
        float boundsMin = 1e30f, boundsMax = -1e30f;
        for (uint32_t i = 0; i < node.triangleCount; ++i) {
            uint32_t triIdx = m_triIndices[node.leftFirst + i];
            glm::vec3 centroid(0.0f);
            for (int j = 0; j < 3; ++j) {
                centroid += m_mesh->vertices[m_mesh->indices[triIdx * 3 + j]];
            }
            centroid *= 1.0f / 3.0f;
            
            boundsMin = std::min(boundsMin, centroid[a]);
            boundsMax = std::max(boundsMax, centroid[a]);
        }
        
        if (boundsMin == boundsMax) continue;
        
        const int BINS = 8;
        for (int i = 1; i < BINS; ++i) {
            float candidatePos = boundsMin + (boundsMax - boundsMin) * ((float)i / BINS);
            float cost = evaluateSAH(node, a, candidatePos);
            if (cost < bestCost) {
                bestPos = candidatePos;
                bestAxis = a;
                bestCost = cost;
            }
        }
    }
    
    float parentArea = node.bounds.getSurfaceArea();
    float parentCost = node.triangleCount * parentArea;
    if (bestCost >= parentCost) return; // Split doesn't help
    
    // Partition
    int i = node.leftFirst;
    int j = i + node.triangleCount - 1;
    
    while (i <= j) {
        uint32_t triIdx = m_triIndices[i];
        glm::vec3 centroid(0.0f);
        for (int k = 0; k < 3; ++k) {
            centroid += m_mesh->vertices[m_mesh->indices[triIdx * 3 + k]];
        }
        centroid *= 1.0f / 3.0f;
        
        if (centroid[bestAxis] < bestPos) {
            i++;
        } else {
            std::swap(m_triIndices[i], m_triIndices[j]);
            j--;
        }
    }
    
    uint32_t leftCount = i - node.leftFirst;
    if (leftCount == 0 || leftCount == node.triangleCount) return; // Split failed
    
    // Create children
    int leftChildIdx = m_nodesUsed++;
    int rightChildIdx = m_nodesUsed++;
    
    m_nodes[leftChildIdx].leftFirst = node.leftFirst;
    m_nodes[leftChildIdx].triangleCount = leftCount;
    
    m_nodes[rightChildIdx].leftFirst = i;
    m_nodes[rightChildIdx].triangleCount = node.triangleCount - leftCount;
    
    node.leftFirst = leftChildIdx;
    node.triangleCount = 0; // Not a leaf anymore
    
    updateNodeBounds(leftChildIdx);
    updateNodeBounds(rightChildIdx);
    
    subdivide(leftChildIdx);
    subdivide(rightChildIdx);
}

bool BVHTree::intersectTriangle(const Ray& ray, uint32_t triIdx, float& t) const {
    glm::vec3 v0 = m_mesh->vertices[m_mesh->indices[triIdx * 3 + 0]];
    glm::vec3 v1 = m_mesh->vertices[m_mesh->indices[triIdx * 3 + 1]];
    glm::vec3 v2 = m_mesh->vertices[m_mesh->indices[triIdx * 3 + 2]];
    
    glm::vec3 edge1 = v1 - v0;
    glm::vec3 edge2 = v2 - v0;
    glm::vec3 h = glm::cross(ray.direction, edge2);
    float a = glm::dot(edge1, h);
    
    if (a > -1e-5f && a < 1e-5f) return false;
    
    float f = 1.0f / a;
    glm::vec3 s = ray.origin - v0;
    float u = f * glm::dot(s, h);
    if (u < 0.0f || u > 1.0f) return false;
    
    glm::vec3 q = glm::cross(s, edge1);
    float v = f * glm::dot(ray.direction, q);
    if (v < 0.0f || u + v > 1.0f) return false;
    
    float t_calc = f * glm::dot(edge2, q);
    if (t_calc > 1e-5f) {
        t = t_calc;
        return true;
    }
    return false;
}

void BVHTree::intersectNode(uint32_t nodeIdx, const Ray& ray, Intersection& outHit) const {
    const BVHNode& node = m_nodes[nodeIdx];
    float tNear, tFar;
    
    if (!node.bounds.intersect(ray, tNear, tFar)) return;
    if (tNear >= outHit.t) return;
    
    if (node.isLeaf()) {
        for (uint32_t i = 0; i < node.triangleCount; ++i) {
            uint32_t triIdx = m_triIndices[node.leftFirst + i];
            float t;
            if (intersectTriangle(ray, triIdx, t)) {
                if (t < outHit.t) {
                    outHit.t = t;
                    outHit.triangleIndex = triIdx;
                    outHit.hit = true;
                }
            }
        }
    } else {
        uint32_t child1 = node.leftFirst;
        uint32_t child2 = child1 + 1;
        
        float dist1, dist2;
        float far1, far2;
        bool hit1 = m_nodes[child1].bounds.intersect(ray, dist1, far1);
        bool hit2 = m_nodes[child2].bounds.intersect(ray, dist2, far2);
        
        if (hit1 && hit2) {
            if (dist1 > dist2) {
                std::swap(child1, child2);
                std::swap(dist1, dist2);
            }
        }
        
        if (hit1 || hit2) {
            if (dist1 < outHit.t) intersectNode(child1, ray, outHit);
            if (dist2 < outHit.t) intersectNode(child2, ray, outHit);
        }
    }
}

Intersection BVHTree::intersect(const Ray& ray) const {
    Intersection result;
    result.t = 1e30f;
    result.hit = false;
    result.triangleIndex = -1;
    
    if (m_nodesUsed > 0) {
        intersectNode(0, ray, result);
    }
    
    return result;
}

} // namespace SceneGraph
