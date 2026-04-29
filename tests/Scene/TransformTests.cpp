#include <gtest/gtest.h>
#include "Scene/Transform.hpp"

using namespace SceneGraph;

TEST(TransformTest, DefaultValues) {
    Transform t;
    EXPECT_EQ(t.getPosition(), glm::vec3(0.0f, 0.0f, 0.0f));
    EXPECT_EQ(t.getScale(), glm::vec3(1.0f, 1.0f, 1.0f));
    
    glm::mat4 local = t.getLocalMatrix();
    EXPECT_EQ(local, glm::mat4(1.0f));
}

TEST(TransformTest, TranslationMatrix) {
    Transform t;
    t.setPosition(glm::vec3(1.0f, 2.0f, 3.0f));
    
    glm::mat4 expected = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 2.0f, 3.0f));
    EXPECT_EQ(t.getLocalMatrix(), expected);
}
