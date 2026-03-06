# ShellRock Data Flow Diagram

```mermaid
graph TD
    A[Minecraft World Data] --> B{Distance Check}

    B -- "< Simulation Distance (e.g. 10 chunks)" --> C[Simulated Chunk]
    B -- "> Simulation Distance" --> D[Distant Chunk]

    C --> E[Dynamic Block Updates]
    E --> F[SurfaceExtractor::extractSurface]

    D --> G[SurfaceExtractor::extractSurface]
    G --> H[ChunkMesher::createStaticMesh]
    H --> I[Unified Memory Buffer]

    F --> J[Vulkan Compute Pipeline]
    I --> J

    J --> K[Visibility Compute Shader]
    K --> L[Visibility Buffer]

    L --> M[RenderDragon Draw Call]
    M --> N[GPU: Fragment Shader]

    subgraph "ShellRock Optimization"
    F
    G
    H
    K
    end

    subgraph "Native RenderDragon"
    M
    N
    end
```

## Explanation
1. **Distance Check**: Chunks are categorized based on their distance from the player.
2. **Simulated Chunks**: Full block data is processed. `SurfaceExtractor` identifies the shell, but keeps proximity-based caves active for gameplay.
3. **Distant Chunks**: Converted into a **Single Static Mesh**. These are treated as read-only objects in Android's Unified Memory, bypassing most of the CPU-intensive block processing.
4. **Visibility Pipeline**: Both types of chunks pass through a Vulkan Compute Shader that performs the final occlusion culling, ensuring only the "Shell" is sent to the Fragment Shader.
