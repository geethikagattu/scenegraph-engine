#pragma once

#include <vector>
#include <memory>
#include <cstdint>

namespace SceneGraph {

template <typename T>
class PoolAllocator {
public:
    explicit PoolAllocator(size_t poolSize = 1024) 
        : m_poolSize(poolSize)
        , m_freeList(nullptr) 
    {
        allocateSlab();
    }
    
    ~PoolAllocator() {
        for (void* slab : m_slabs) {
            ::operator delete(slab);
        }
    }
    
    // Disable copy
    PoolAllocator(const PoolAllocator&) = delete;
    PoolAllocator& operator=(const PoolAllocator&) = delete;

    template <typename... Args>
    T* allocate(Args&&... args) {
        if (!m_freeList) {
            allocateSlab();
        }
        
        Node* node = m_freeList;
        m_freeList = m_freeList->next;
        
        return new (node) T(std::forward<Args>(args)...);
    }
    
    void deallocate(T* ptr) {
        if (!ptr) return;
        
        ptr->~T();
        
        Node* node = reinterpret_cast<Node*>(ptr);
        node->next = m_freeList;
        m_freeList = node;
    }

private:
    union Node {
        char data[sizeof(T)];
        Node* next;
    };
    
    void allocateSlab() {
        size_t allocSize = sizeof(Node) * m_poolSize;
        void* rawSlab = ::operator new(allocSize);
        m_slabs.push_back(rawSlab);
        
        Node* slab = static_cast<Node*>(rawSlab);
        
        for (size_t i = 0; i < m_poolSize - 1; ++i) {
            slab[i].next = &slab[i + 1];
        }
        slab[m_poolSize - 1].next = nullptr;
        
        m_freeList = slab;
    }

    size_t m_poolSize;
    Node* m_freeList;
    std::vector<void*> m_slabs;
};

} // namespace SceneGraph
