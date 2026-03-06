#include <iostream>
#include <cassert>
#include "SurfaceExtractor.hpp"

using namespace ShellRock;

void test_indexing() {
    std::cout << "Testing indexing..." << std::endl;
    // x + (y + OFFSET_Y) * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_HEIGHT
    // Max x=15, y=319, z=15
    // OFFSET_Y = 64
    // 15 + (319 + 64) * 16 + 15 * 16 * 384
    // 15 + 383 * 16 + 15 * 6144
    // 15 + 6128 + 92160 = 98303

    // Total size: 16 * 384 * 16 = 98304
    // Index 98303 is the last valid index.

    int max_x = 15;
    int max_y = 319;
    int max_z = 15;
    int offset_y = 64;
    int chunk_size = 16;
    int chunk_height = 384;

    size_t index = max_x + (max_y + offset_y) * chunk_size + max_z * chunk_size * chunk_height;
    std::cout << "Max index: " << index << " (Total size: " << (chunk_size * chunk_height * chunk_size) << ")" << std::endl;
    assert(index < (chunk_size * chunk_height * chunk_size));

    int min_x = 0;
    int min_y = -64;
    int min_z = 0;
    size_t min_index = min_x + (min_y + offset_y) * chunk_size + min_z * chunk_size * chunk_height;
    std::cout << "Min index: " << min_index << std::endl;
    assert(min_index == 0);

    std::cout << "Indexing test passed!" << std::endl;
}

int main() {
    test_indexing();
    return 0;
}
