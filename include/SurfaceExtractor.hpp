#ifndef SURFACE_EXTRACTOR_HPP
#define SURFACE_EXTRACTOR_HPP

#include <vector>
#include <cstdint>

namespace ShellRock {

struct BlockPos {
    int32_t x, y, z;
};

struct Block {
    uint16_t id;
    bool isOpaque;
    bool isLiquid;
};

struct Chunk {
    static constexpr int CHUNK_SIZE = 16;
    static constexpr int CHUNK_HEIGHT = 384; // Total height (e.g., -64 to 319)
    static constexpr int OFFSET_Y = 64;      // To map -64 to index 0

    Block blocks[CHUNK_SIZE * CHUNK_HEIGHT * CHUNK_SIZE];
    int32_t chunkX, chunkZ;

    const Block& getBlock(int x, int y, int z) const {
        // Flattened indexing to match shader: x + (y+OFFSET_Y)*16 + z*16*384
        return blocks[x + (y + OFFSET_Y) * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_HEIGHT];
    }
};

class SurfaceExtractor {
public:
    SurfaceExtractor() = default;

    /**
     * @brief Extracts the "shell" of the world.
     *
     * @param chunk The chunk data to process.
     * @param outVisibleBlocks Vector to store positions of visible surface blocks.
     * @param playerY Current Y position of the player for proximity-based cave rendering.
     */
    void extractSurface(const Chunk& chunk, std::vector<BlockPos>& outVisibleBlocks, int playerY);

    /**
     * @brief Performs a local ray-cast to update the surface when a block is broken.
     *
     * @param chunk The chunk data.
     * @param brokenPos The position of the broken block.
     * @param outNewVisibleBlocks Vector to store newly revealed blocks.
     */
    void updateOnBlockBreak(const Chunk& chunk, BlockPos brokenPos, std::vector<BlockPos>& outNewVisibleBlocks);

private:
    bool isExposedToSky(const Chunk& chunk, int x, int y, int z);
    bool isOccluded(const Chunk& chunk, int x, int y, int z);
};

} // namespace ShellRock

#endif // SURFACE_EXTRACTOR_HPP
