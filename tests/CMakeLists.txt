add_executable(SceneGraphTests
    Scene/TransformTests.cpp
    Scene/NodeTests.cpp
    Geometry/BVHTests.cpp
)

target_link_libraries(SceneGraphTests
    PRIVATE
    SceneGraphCore
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(SceneGraphTests)

add_executable(SceneGraphBenchmarks
    Memory/AllocatorBenchmarks.cpp
)

target_link_libraries(SceneGraphBenchmarks
    PRIVATE
    SceneGraphCore
    benchmark::benchmark
    benchmark::benchmark_main
)
