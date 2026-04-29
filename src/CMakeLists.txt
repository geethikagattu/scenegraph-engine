add_library(SceneGraphCore
    Scene/Transform.cpp
    Scene/Node.cpp
    Geometry/AABB.cpp
    Geometry/BVH.cpp
    IO/MeshLoader.cpp
    IO/SceneSerializer.cpp
)

target_include_directories(SceneGraphCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(SceneGraphCore PUBLIC glm::glm tinyobjloader::tinyobjloader)

add_executable(SceneGraphCLI
    main.cpp
)

target_link_libraries(SceneGraphCLI PRIVATE SceneGraphCore)
