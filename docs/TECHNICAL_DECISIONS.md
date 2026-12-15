# Technical decisions

The repository was a README-only starter. For the first executable milestone we chose dependency-free C++17 rather than C++20/SDL2/ImGui: CMake and SDL2 were absent in the detected environment, and outbound access is restricted. This keeps the headless CLI buildable with an available compiler and avoids external libraries/licenses. CMake is the intended build system, but isn't installed here. Scene files use a documented JSON-like starter format, but current validation is deliberately only a format/version signature check and not a full JSON implementation. The renderer draws a fixed small scene to PPM and does not yet consume scene data.

Next engineering priorities: install/use CMake in a capable build environment; replace signature checks with a robust parser/schema; add unit tests and scene-driven geometry; then accelerate with BVH and bounded threaded tiles before pursuing GUI/import/animation.
