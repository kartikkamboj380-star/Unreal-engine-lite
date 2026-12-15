# Kartik Cinema Engine

An original, experimental CPU-first cinematic tool—not Unreal Engine and not affiliated with Epic Games. It provides a native headless CLI, versioned JSON scene files, scene-driven CPU ray rendering, and Wavefront OBJ mesh importing with a BVH. It has no GPU requirement. **There is no GUI or production-ready video pipeline yet.** A prior simple-scene 4K PPM output was verified, but 4K on imported meshes, complex scenes, or higher samples has not been benchmarked.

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
./build/kce --render-animation /tmp/shot.kce --output /tmp/frames --start 1 --end 48 --fps 24 --width 640 --height 360
```

Output is binary PPM (P6) or PNG selected by the output filename extension (`.ppm` or `.png`). PNG export uses a small built-in uncompressed DEFLATE stream and has no external dependency. Existing project files are never overwritten by `--new-project`. The renderer reads camera, directional light, and objects from the project JSON. Supported objects are `sphere`, `plane`, `triangle`, and `obj`. OBJ paths are relative to the scene file; importer handles position/UV/normal indices (including negative indices), polygon fan triangulation, computed face normals when normals are absent, `usemtl`, and MTL `Kd` diffuse colors. Triangle meshes are traversed through a median-split BVH. The sample at `examples/obj_scene.kce` uses a small original OBJ+MTL rock mesh. OBJ UVs feed wrapped bilinear PPM diffuse texture sampling through MTL `map_Kd`; see `docs/TEXTURES_AND_MATERIALS.md`. PNG/JPEG texture inputs, PBR parameters, and GLB/glTF are not implemented. Camera fields are `position`, `look_at`, and `fov` (degrees); set `projection` to `orthographic` and `ortho_height` to use an orthographic camera. OBJ objects accept `position`, Euler-degree `rotation`, and per-axis `scale` transforms. Samples are capped at 256 and dimensions at 8192; rendering streams to disk without a full-frame color buffer. Mesh safety caps are 5 million positions and 1 million triangles. Existing output files are not overwritten.

## Status and limitations

- CLI/project scaffold: PARTIAL; hand-written JSON syntax parser and basic KCE scene validation, without full schema diagnostics.
- CPU ray renderer: PARTIAL; scene-driven perspective/orthographic cameras, primitives, OBJ triangle meshes via median-split BVH, interpolated normals, PPM albedo maps with bilinear UV sampling, diffuse lighting, hard shadow rays, streamed PPM/PNG output. No PBR, path tracing, or cancellation.
- OBJ import/textures: PARTIAL; positions, UV/normal indices, fan triangulation, MTL diffuse color, PPM `map_Kd` and BVH are implemented. PNG/JPEG texture input, PBR, and glTF/GLB: NOT IMPLEMENTED.
- Camera animation/image sequence: PARTIAL; linearly interpolated camera keyframes and resumable PPM sequence output work. Object animation and easing are not implemented.
- PNG image output: PARTIAL; valid 8-bit RGB PNG export uses uncompressed DEFLATE, verified at 1080p/4K. JPEG, GUI, FFmpeg/MP4: NOT IMPLEMENTED.
- Terrain generator: PARTIAL; seeded noisy heightfield OBJ+MTL with diffuse tile and camera path. Erosion, water, vegetation, roads, buildings and biome generation are not implemented.
- 4K: the small textured OBJ sample and PNG/PPM exporters were verified at 3840×2160 and one sample per pixel; complex-scene throughput, higher quality settings and production image quality remain unverified.

See [docs/OBJ_AND_BVH.md](docs/OBJ_AND_BVH.md), [docs/TEXTURES_AND_MATERIALS.md](docs/TEXTURES_AND_MATERIALS.md), [docs/ANIMATION.md](docs/ANIMATION.md), [docs/IMAGE_EXPORT.md](docs/IMAGE_EXPORT.md), [docs/TERRAIN_GENERATOR.md](docs/TERRAIN_GENERATOR.md), [docs/TECHNICAL_DECISIONS.md](docs/TECHNICAL_DECISIONS.md), [docs/PERFORMANCE_AND_LIMITATIONS.md](docs/PERFORMANCE_AND_LIMITATIONS.md), [docs/UNREAL_RESEARCH_NOTES.md](docs/UNREAL_RESEARCH_NOTES.md), and [LICENSES.md](LICENSES.md).