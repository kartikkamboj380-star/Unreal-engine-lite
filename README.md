# Kartik Cinema Engine

An original, experimental CPU-first cinematic tool—not Unreal Engine and not affiliated with Epic Games. It currently provides a small native headless CLI, versioned scene-file starter, and CPU ray-rendered PPM preview. It has no GPU requirement. **There is no GUI, general scene editor, or production-ready 4K/video pipeline yet.** The renderer uses a tiny built-in demonstration scene; project parsing/validation is intentionally minimal. 4K offline rendering is not yet verified and can be very slow on low-end CPUs.

## Build (Linux)

Requires a C++17 compiler and CMake 3.16+. No third-party libraries are used.

```sh
cmake -S . -B build
cmake --build build -j1
ctest --test-dir build --output-on-failure
```

If CMake is unavailable, build directly with `c++ -std=c++17 -O2 -Wall -Wextra -Wpedantic src/main.cpp -o kce`.

## Headless use

```sh
./build/kce --version
./build/kce --new-project /tmp/demo.kce
./build/kce --validate /tmp/demo.kce
./build/kce --render /tmp/demo.kce --output /tmp/demo.ppm --width 640 --height 360 --samples 1
```

Output is binary PPM (P6), viewable by common image tools. Existing project files are never overwritten by `--new-project`. The renderer is a fixed, built-in sphere/ground demo and does not yet interpret object parameters from scene files. Samples are capped at 256 and dimensions at 8192; memory is bounded to a scanline, though render time scales with pixels and samples. Output folders should have sufficient disk space.

## Status and limitations

- CLI/project scaffold: PARTIAL; lightweight signature validation only (not a complete JSON parser/schema).
- CPU ray renderer: PARTIAL; camera rays, sphere intersections, simple diffuse lighting and sky; no BVH, mesh import, path tracing, shadows, materials system, or cancellation.
- Native GUI/editor, animation, terrain, asset import, image-sequence resume, FFmpeg/video: NOT IMPLEMENTED.
- 4K: dimension limit is not a performance/quality claim; not benchmarked.

See [docs/TECHNICAL_DECISIONS.md](docs/TECHNICAL_DECISIONS.md), [docs/PERFORMANCE_AND_LIMITATIONS.md](docs/PERFORMANCE_AND_LIMITATIONS.md), [docs/UNREAL_RESEARCH_NOTES.md](docs/UNREAL_RESEARCH_NOTES.md), and [LICENSES.md](LICENSES.md).