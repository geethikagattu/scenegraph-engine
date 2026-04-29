#include <gtest/gtest.h>
#include "Geometry/BVH.hpp"

using namespace SceneGraph;

TEST(BVHTest, SingleTriangleIntersection) {
    Mesh mesh;
    mesh.vertices.push_back(glm::vec3(0.0f, 0.0f, 0.0f));
    mesh.vertices.push_back(glm::vec3(1.0f, 0.0f, 0.0f));
    mesh.vertices.push_back(glm::vec3(0.0f, 1.0f, 0.0f));
    
    mesh.indices.push_back(0);
    mesh.indices.push_back(1);
    mesh.indices.push_back(2);
    
    BVHTree bvh;
    bvh.build(&mesh);
    
    Ray ray(glm::vec3(0.2f, 0.2f, 1.0f), glm::vec3(0.0f, 0.0f, -1.0f));
    Intersection hit = bvh.intersect(ray);
    
    EXPECT_TRUE(hit.hit);
    EXPECT_EQ(hit.triangleIndex, 0);
    EXPECT_FLOAT_EQ(hit.t, 1.0f);
    
    Ray missRay(glm::vec3(2.0f, 2.0f, 1.0f), glm::vec3(0.0f, 0.0f, -1.0f));
    Intersection miss = bvh.intersect(missRay);
    
    EXPECT_FALSE(miss.hit);
}
