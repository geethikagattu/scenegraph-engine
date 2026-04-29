# SceneGraph Engine

A real-time 3D scene management engine written in C++20. This engine demonstrates core architectural patterns used in CAD and 3D software: node hierarchies, spatial indexing, and memory management.

## Features
- **Transform Hierarchy**: Node-based scene graph with local/world transform caching and dirty-flag propagation.
- **Spatial Indexing (BVH)**: Fast Bounding Volume Hierarchy construction using the Surface Area Heuristic (SAH). Supports Ray-AABB and Ray-Triangle intersections.
- **Custom Memory Allocator**: A pool allocator that replaces `new`/`delete` for Scene Nodes, significantly reducing allocation overhead.
- **IO & Serialization**: Loads OBJ files using `tinyobjloader` and provides a custom binary format for fast serialization/deserialization.
- **CLI Tool**: A command-line interface to load meshes, build BVH, query intersections, and export binary formats.

## Performance Targets
- **Raycast Performance**: Designed to perform ray casts on large meshes (e.g., 500K polygons) in <1ms.
- **Memory Overhead**: Pool allocation reduces allocation overhead by >70% compared to standard `new/delete`.
- **Memory Safety**: Designed to be leak-free.

## Building

Prerequisites:
- CMake 3.20+
- C++20 compatible compiler (e.g., Clang, GCC, MSVC)

```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j4
```

## Running the CLI

```bash
./src/SceneGraphCLI path/to/model.obj
```
The CLI will output the load time, BVH build time, and raycast intersection time.

## Running Tests and Benchmarks

```bash
# Run unit tests
./tests/SceneGraphTests

# Run memory allocator benchmarks
./tests/SceneGraphBenchmarks
```
