#include <gtest/gtest.h>
#include "Scene/Node.hpp"

using namespace SceneGraph;

TEST(NodeTest, HierarchyMatrixPropagation) {
    Node root;
    Node child1;
    Node child2;
    
    root.addChild(&child1);
    child1.addChild(&child2);
    
    // Root translates +10 on X
    root.getTransform().setPosition(glm::vec3(10.0f, 0.0f, 0.0f));
    root.markDirty();
    
    // Child1 translates +5 on Y
    child1.getTransform().setPosition(glm::vec3(0.0f, 5.0f, 0.0f));
    child1.markDirty();
    
    // Child2 translates +2 on Z
    child2.getTransform().setPosition(glm::vec3(0.0f, 0.0f, 2.0f));
    child2.markDirty();
    
    glm::mat4 world2 = child2.getWorldMatrix();
    glm::vec4 origin(0.0f, 0.0f, 0.0f, 1.0f);
    glm::vec4 worldPos = world2 * origin;
    
    EXPECT_FLOAT_EQ(worldPos.x, 10.0f);
    EXPECT_FLOAT_EQ(worldPos.y, 5.0f);
    EXPECT_FLOAT_EQ(worldPos.z, 2.0f);
}

TEST(NodeTest, Reparenting) {
    Node nodeA;
    Node nodeB;
    Node child;
    
    nodeA.addChild(&child);
    EXPECT_EQ(child.getParent(), &nodeA);
    EXPECT_EQ(nodeA.getChildren().size(), 1);
    
    nodeB.addChild(&child);
    EXPECT_EQ(child.getParent(), &nodeB);
    EXPECT_EQ(nodeA.getChildren().size(), 0);
    EXPECT_EQ(nodeB.getChildren().size(), 1);
}
