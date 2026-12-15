# Technical decisions

The repository began as a README-only starter. The current implementation uses dependency-free C++17 and CMake metadata; CMake itself is not installed in the development environment, so local compilation/testing has used GCC directly. SDL2, Dear ImGui, libpng, JPEG libraries and FFmpeg were not detected, so the core CLI remains free of those dependencies. The GUI and video pipeline are not implemented rather than substituted with a browser mockup.

Scene/project files are JSON v1 in `.kce` files, parsed by a small in-tree parser. Validation checks required version/format, camera bounds, supported primitives/assets and selected numeric limits, but this is not a standards-complete parser/schema. OBJ meshes are loaded into indexed-at-import but expanded triangle records; the renderer builds a median-split AABB BVH, leaf size six, over scene triangles. CPU rays support perspective/orthographic cameras, primitive intersections, hard shadow queries, interpolated OBJ normals, MTL Kd/map_Kd and bilinear wrapped PPM sampling.

PPM output is streamed directly. PNG output uses a small original encoder with DEFLATE stored blocks to avoid a zlib dependency; a temporary scanline file keeps working memory bounded at the cost of scratch disk and larger output. This is valid PNG but not compression-efficient. Camera-only keyframe sequences write PPM frames one at a time and support size-checked resume.

The deterministic terrain CLI emits OBJ/MTL and a tiny PPM tile so it flows through the same tested asset/import path. It is a heightfield tool, not a full environment authoring system. Low-memory resource caps exist for OBJ positions/triangles and texture pixels, but there is no user memory preset, streaming geometry cache, worker pool, or measured 4 GB stress certification.

The versioned CMake test target is checked into the repository, but CMake/CTest could not be run in this environment. Direct GCC builds and headless smoke scenarios were executed; see README and performance documentation. Unreal source-reference observations are recorded separately; no proprietary code was copied.
