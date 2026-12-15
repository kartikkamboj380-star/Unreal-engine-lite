# Kartik Cinema Engine

An original, experimental CPU-first cinematic tool—not Unreal Engine and not affiliated with Epic Games. It currently provides a native headless CLI, versioned JSON scene files, and a CPU ray-based renderer with camera framing, sphere/plane/triangle geometry, per-object base color, directional diffuse lighting and hard shadows. It has no GPU requirement. **There is no GUI or production-ready 4K/video pipeline yet.** Supported scene inputs are currently limited to those three primitive types; OBJ and glTF/GLB are not yet supported. 4K output is not yet verified and can be very slow on low-end CPUs.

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

Output is binary PPM (P6), viewable by common image tools. Existing project files are never overwritten by `--new-project`. The renderer reads camera, directional light, and objects from the project JSON. Supported objects are `sphere`, `plane`, and `triangle`; triangle vertices are world-space positions. Camera fields are `position`, `look_at`, and `fov` (degrees). Object fields include `type`, `color`, and type-specific geometry such as sphere `radius`, plane `normal`/`position`, or triangle `vertices`. Samples are capped at 256 and dimensions at 8192; rendering streams to disk without a full-frame color buffer, though render time scales with pixels, samples, and object count. Existing output files are not overwritten.

## Status and limitations

- CLI/project scaffold: PARTIAL; lightweight signature validation only (not a complete JSON parser/schema).
- CPU ray renderer: PARTIAL; scene-driven perspective camera, sphere/plane/triangle intersections, per-object color, directional diffuse light, hard shadow rays, streamed PPM output. No BVH, mesh importer, physically based materials, path tracing, or cancellation.
- Native GUI/editor, animation, terrain, asset import, image-sequence resume, FFmpeg/video: NOT IMPLEMENTED.
- 4K: dimension limit is not a performance/quality claim; not benchmarked.

See [docs/TECHNICAL_DECISIONS.md](docs/TECHNICAL_DECISIONS.md), [docs/PERFORMANCE_AND_LIMITATIONS.md](docs/PERFORMANCE_AND_LIMITATIONS.md), [docs/UNREAL_RESEARCH_NOTES.md](docs/UNREAL_RESEARCH_NOTES.md), and [LICENSES.md](LICENSES.md).