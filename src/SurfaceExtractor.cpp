#include "SurfaceExtractor.hpp"
#include <algorithm>
#include <cmath>

namespace ShellRock {

void SurfaceExtractor::extractSurface(const Chunk& chunk, std::vector<BlockPos>& outVisibleBlocks, int playerY) {
    for (int x = 0; x < Chunk::CHUNK_SIZE; ++x) {
        for (int z = 0; z < Chunk::CHUNK_SIZE; ++z) {
            bool foundSurface = false;
            // Scan from top (319) down to bottom (-64)
            for (int y = 319; y >= -64; --y) {
                const Block& block = chunk.getBlock(x, y, z);

                if (block.id == 0) continue; // Air

                // 1. Top-Down Extraction logic: Identify the 'Shell'
                if (!foundSurface) {
                    // The first non-air block encountered is part of the shell
                    if (!isOccluded(chunk, x, y, z)) {
                        outVisibleBlocks.push_back({x, y, z});
                    }

                    if (block.isOpaque) {
                        foundSurface = true;
                        // After the first opaque block, we are 'underground'
                    }
                } else {
                    // 2. Proximity-based Cave/Subterranean Rendering
                    // Discard underground blocks unless the player is at a similar Y level
                    if (std::abs(y - playerY) < 12) {
                         // Only blocks with at least one face exposed to air/water generate geometry
                         if (isExposedToSky(chunk, x, y, z) && !isOccluded(chunk, x, y, z)) {
                             outVisibleBlocks.push_back({x, y, z});
                         }
                    }
                }
            }
        }
    }
}

bool SurfaceExtractor::isExposedToSky(const Chunk& chunk, int x, int y, int z) {
    // Check neighbors: if any is air or a liquid that connects to the sky
    // For simplicity, we check if any neighbor is air (ID 0)
    int dx[] = {1, -1, 0, 0, 0, 0};
    int dy[] = {0, 0, 1, -1, 0, 0};
    int dz[] = {0, 0, 0, 0, 1, -1};

    for (int i = 0; i < 6; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        int nz = z + dz[i];

        if (nx < 0 || nx >= Chunk::CHUNK_SIZE || nz < 0 || nz >= Chunk::CHUNK_SIZE || ny < -64 || ny > 319) {
            continue; // Boundary - assume exposed for safety or ignore
        }

        const Block& neighbor = chunk.getBlock(nx, ny, nz);
        if (neighbor.id == 0 || (!neighbor.isOpaque && neighbor.isLiquid)) {
            return true;
        }
    }
    return false;
}

bool SurfaceExtractor::isOccluded(const Chunk& chunk, int x, int y, int z) {
    int dx[] = {1, -1, 0, 0, 0, 0};
    int dy[] = {0, 0, 1, -1, 0, 0};
    int dz[] = {0, 0, 0, 0, 1, -1};

    int opaqueNeighbors = 0;
    for (int i = 0; i < 6; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        int nz = z + dz[i];

        if (nx < 0 || nx >= Chunk::CHUNK_SIZE || nz < 0 || nz >= Chunk::CHUNK_SIZE || ny < -64 || ny > 319) {
            opaqueNeighbors++; // Edge of chunk - treat as occluded for shell purposes
            continue;
        }

        if (chunk.getBlock(nx, ny, nz).isOpaque) {
            opaqueNeighbors++;
        }
    }
    return opaqueNeighbors == 6;
}

void SurfaceExtractor::updateOnBlockBreak(const Chunk& chunk, BlockPos brokenPos, std::vector<BlockPos>& outNewVisibleBlocks) {
    // When a block is broken, we need to reveal blocks below it or around it
    // that were previously occluded.

    int dx[] = {1, -1, 0, 0, 0, 0, 0};
    int dy[] = {0, 0, 1, -1, 0, 0, -1}; // Added -1 specifically for top-down reveal
    int dz[] = {0, 0, 0, 0, 1, -1, 0};

    // Check immediate neighbors of the broken block
    for (int i = 0; i < 7; ++i) {
        int nx = brokenPos.x + dx[i];
        int ny = brokenPos.y + dy[i];
        int nz = brokenPos.z + dz[i];

        if (nx < 0 || nx >= Chunk::CHUNK_SIZE || nz < 0 || nz >= Chunk::CHUNK_SIZE || ny < -64 || ny > 319) {
            continue;
        }

        const Block& neighbor = chunk.getBlock(nx, ny, nz);
        if (neighbor.id != 0) {
            // If the neighbor is now exposed and not fully occluded, it should be visible
            if (!isOccluded(chunk, nx, ny, nz)) {
                outNewVisibleBlocks.push_back({nx, ny, nz});
            }
        }

        // Specifically for Top-Down Extraction: if we broke a surface block,
        // we might need to ray-cast down to find the next surface block.
        if (i == 3) { // dy = -1
             int curY = ny;
             while (curY >= -64) {
                 const Block& b = chunk.getBlock(nx, curY, nz);
                 if (b.id != 0) {
                     if (!isOccluded(chunk, nx, curY, nz)) {
                         outNewVisibleBlocks.push_back({nx, curY, nz});
                     }
                     if (b.isOpaque) break; // Found new "shell" surface
                 }
                 curY--;
             }
        }
    }
}

} // namespace ShellRock
