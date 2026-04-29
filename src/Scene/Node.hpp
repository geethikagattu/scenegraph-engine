#pragma once

#include "Transform.hpp"
#include <vector>

namespace SceneGraph {

class Node {
public:
    Node();
    virtual ~Node();

    // Disable copying for nodes to maintain unique tree ownership
    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;

    Transform& getTransform() { return m_transform; }
    const Transform& getTransform() const { return m_transform; }

    void markDirty();
    
    const glm::mat4& getWorldMatrix();

    Node* getParent() const { return m_parent; }
    void setParent(Node* parent);

    void addChild(Node* child);
    void removeChild(Node* child);
    const std::vector<Node*>& getChildren() const { return m_children; }

protected:
    void updateWorldMatrix();

private:
    Transform m_transform;
    glm::mat4 m_worldMatrix;
    bool m_isDirty;

    Node* m_parent;
    std::vector<Node*> m_children;
};

} // namespace SceneGraph
