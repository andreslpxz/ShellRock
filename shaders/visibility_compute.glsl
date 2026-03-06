#version 450

layout(local_size_x = 8, local_size_y = 8, local_size_z = 8) in;

struct Block {
    uint id;
    uint properties; // bit 0: isOpaque, bit 1: isLiquid
};

layout(std430, binding = 0) buffer ChunkData {
    Block blocks[];
};

layout(std430, binding = 1) buffer VisibilityBuffer {
    uint visible[]; // 0: hidden, 1: visible
};

void main() {
    ivec3 pos = ivec3(gl_GlobalInvocationID.xyz);
    // Indexing matches C++: x + y*16 + z*16*384
    uint index = pos.x + (pos.y * 16) + (pos.z * 16 * 384);

    if (pos.x >= 16 || pos.y >= 384 || pos.z >= 16) return;

    Block currentBlock = blocks[index];

    if (currentBlock.id == 0) {
        visible[index] = 0;
        return;
    }

    // Flood-fill visibility logic (simplified)
    // A block is visible if it's the first opaque block from the top
    // or if it has a neighbor that is air and connected to the sky.

    bool isOccluded = true;

    // Check 6 neighbors
    ivec3 dirs[6] = {
        ivec3(1, 0, 0), ivec3(-1, 0, 0),
        ivec3(0, 1, 0), ivec3(0, -1, 0),
        ivec3(0, 0, 1), ivec3(0, 0, -1)
    };

    for (int i = 0; i < 6; ++i) {
        ivec3 nPos = pos + dirs[i];
        if (nPos.x < 0 || nPos.x >= 16 || nPos.y < 0 || nPos.y >= 384 || nPos.z < 0 || nPos.z >= 16) {
            isOccluded = false; // Exposed to chunk boundary
            break;
        }

        uint nIndex = uint(nPos.x) + (uint(nPos.y) * 16) + (uint(nPos.z) * 16 * 384);
        if (blocks[nIndex].id == 0) {
            isOccluded = false;
            break;
        }
    }

    if (isOccluded) {
        visible[index] = 0; // Discard: mark as not visible
    } else {
        visible[index] = 1;
    }
}
