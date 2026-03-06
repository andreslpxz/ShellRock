#!/bin/bash

echo "Checking files..."
files=(
    "include/SurfaceExtractor.hpp"
    "src/SurfaceExtractor.cpp"
    "include/ChunkMesher.hpp"
    "src/ChunkMesher.cpp"
    "shaders/visibility_compute.glsl"
    "docs/HookingStrategy.md"
    "docs/DataFlow.md"
)

for file in "${files[@]}"; do
    if [ -f "$file" ]; then
        echo "[OK] $file exists."
    else
        echo "[ERROR] $file is missing!"
        exit 1
    fi
done

echo "Checking C++ syntax..."
g++ -std=c++17 -Iinclude -c src/SurfaceExtractor.cpp -o /dev/null
if [ $? -eq 0 ]; then
    echo "[OK] SurfaceExtractor.cpp syntax is correct."
else
    echo "[ERROR] SurfaceExtractor.cpp has syntax errors."
    exit 1
fi

g++ -std=c++17 -Iinclude -c src/ChunkMesher.cpp -o /dev/null
if [ $? -eq 0 ]; then
    echo "[OK] ChunkMesher.cpp syntax is correct."
else
    echo "[ERROR] ChunkMesher.cpp has syntax errors."
    exit 1
fi

echo "Running bounds test..."
mkdir -p tests
g++ -std=c++17 -Iinclude tests/test_bounds.cpp -o tests/test_bounds
./tests/test_bounds
if [ $? -eq 0 ]; then
    echo "[OK] Bounds test passed."
else
    echo "[ERROR] Bounds test failed."
    exit 1
fi

echo "All checks passed!"
