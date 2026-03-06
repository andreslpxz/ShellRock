#ifndef CHUNK_MESHER_HPP
#define CHUNK_MESHER_HPP

#include "SurfaceExtractor.hpp"
#include <vector>

namespace ShellRock {

struct Vertex {
    float x, y, z;
    float u, v;
    uint32_t color;
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
};

class ChunkMesher {
public:
    ChunkMesher() = default;

    /**
     * @brief Converts surface block data into a single static mesh.
     *
     * @param blocks The list of blocks to include in the mesh.
     * @return Mesh The generated static mesh.
     */
    Mesh createStaticMesh(const std::vector<BlockPos>& blocks);

    /**
     * @brief Optimizes mesh for Android Unified Memory (Zero-copy).
     *
     * @param mesh The mesh to optimize.
     * @return void* A pointer to the mapped memory.
     */
    void* optimizeForUnifiedMemory(Mesh& mesh);
};

} // namespace ShellRock

#endif // CHUNK_MESHER_HPP
