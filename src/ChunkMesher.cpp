#include "ChunkMesher.hpp"

namespace ShellRock {

Mesh ChunkMesher::createStaticMesh(const std::vector<BlockPos>& blocks) {
    Mesh mesh;
    uint32_t vertexCount = 0;

    for (const auto& pos : blocks) {
        // For each block, generate a simple cube (or relevant faces)
        // In a real implementation, we would only generate exposed faces.
        // Here we implement a simplified version for the 'Single Mesh' concept.

        // Example: Adding one quad for the top face
        float x = (float)pos.x;
        float y = (float)pos.y;
        float z = (float)pos.z;

        // Top face vertices
        mesh.vertices.push_back({x,     y + 1, z,     0, 0, 0xFFFFFFFF});
        mesh.vertices.push_back({x + 1, y + 1, z,     1, 0, 0xFFFFFFFF});
        mesh.vertices.push_back({x + 1, y + 1, z + 1, 1, 1, 0xFFFFFFFF});
        mesh.vertices.push_back({x,     y + 1, z + 1, 0, 1, 0xFFFFFFFF});

        // Indices for two triangles
        mesh.indices.push_back(vertexCount + 0);
        mesh.indices.push_back(vertexCount + 1);
        mesh.indices.push_back(vertexCount + 2);
        mesh.indices.push_back(vertexCount + 0);
        mesh.indices.push_back(vertexCount + 2);
        mesh.indices.push_back(vertexCount + 3);

        vertexCount += 4;
    }

    return mesh;
}

void* ChunkMesher::optimizeForUnifiedMemory(Mesh& mesh) {
    // In a real Android/Vulkan environment, we would use VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
    // | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT to map memory directly.

    // For ShellRock, we mark this mesh as static and read-only to the GPU
    // after the initial upload, reducing CPU overhead during render calls.

    size_t totalSize = mesh.vertices.size() * sizeof(Vertex) + mesh.indices.size() * sizeof(uint32_t);

    // Placeholder for actual Vulkan memory mapping:
    // void* data;
    // vkMapMemory(device, bufferMemory, 0, totalSize, 0, &data);
    // memcpy(data, mesh.vertices.data(), mesh.vertices.size() * sizeof(Vertex));
    // ...

    return nullptr; // Returns pointer to unified memory buffer
}

} // namespace ShellRock
