#include "Node.hpp"
#include <algorithm>

namespace SceneGraph {

Node::Node()
    : m_worldMatrix(1.0f)
    , m_isDirty(true)
    , m_parent(nullptr)
{
}

Node::~Node() {
    // Basic cleanup: Unparent children and orphan them.
    // In a real engine, we might delete children or use unique_ptr.
    for (Node* child : m_children) {
        child->m_parent = nullptr;
        child->markDirty();
    }
}

void Node::markDirty() {
    if (!m_isDirty) {
        m_isDirty = true;
        for (Node* child : m_children) {
            child->markDirty();
        }
    }
}

const glm::mat4& Node::getWorldMatrix() {
    if (m_isDirty) {
        updateWorldMatrix();
    }
    return m_worldMatrix;
}

void Node::updateWorldMatrix() {
    if (m_parent) {
        m_worldMatrix = m_parent->getWorldMatrix() * m_transform.getLocalMatrix();
    } else {
        m_worldMatrix = m_transform.getLocalMatrix();
    }
    m_isDirty = false;
}

void Node::setParent(Node* parent) {
    if (m_parent == parent) {
        return;
    }

    if (m_parent) {
        auto it = std::find(m_parent->m_children.begin(), m_parent->m_children.end(), this);
        if (it != m_parent->m_children.end()) {
            m_parent->m_children.erase(it);
        }
    }

    m_parent = parent;
    
    if (m_parent) {
        m_parent->m_children.push_back(this);
    }
    
    markDirty();
}

void Node::addChild(Node* child) {
    if (child) {
        child->setParent(this);
    }
}

void Node::removeChild(Node* child) {
    if (child && child->getParent() == this) {
        child->setParent(nullptr);
    }
}

} // namespace SceneGraph
