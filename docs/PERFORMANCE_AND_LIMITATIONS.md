# Performance and limitations

Environment: Linux x86-64, Debian 12, GCC 12.2, 2 logical CPUs, approximately 3.8 GiB RAM available, and 20 GiB free disk. CMake was not installed. `/dev/dri` was absent, which is not a definitive inventory of graphics hardware. All tested renders were CPU-only.

## Measured renders

Single run, built-in two-object sample (1 sample/pixel):

| Resolution | Elapsed | Verified output |
|---|---:|---:|
| 1920×1080 | 0.450 s | P6 PPM, 6,220,817 bytes |
| 3840×2160 | 1.582 s | P6 PPM, 24,883,217 bytes |

Single run, imported 9-triangle OBJ sample with bilinear PPM albedo texture (1 sample/pixel):

| Resolution | Elapsed | Verified output |
|---|---:|---:|
| 1920×1080 | 0.574 s | P6 PPM, 6,220,817 bytes |
| 3840×2160 | 1.778 s | P6 PPM, 24,883,217 bytes |

Times are single-run observations, not reproducible performance guarantees. No image-quality metric or repeated timing distribution was measured. The OBJ PPM process peak RSS was approximately 10.1 MiB at 1080p and 16.2 MiB at 4K, sampled using Python child-process `ru_maxrss` in an earlier run (the latter was cumulative across sequential child runs). Current textured PNG export separately measured 0.521 s at 1080p (6,222,418 bytes) and 2.206 s at 4K (24,887,323 bytes); both PNGs passed full chunk CRC, zlib decompression, dimension, and scanline-length checks. The PNG process peak RSS was about 10.2 MiB as reported by `ru_maxrss` across the sequential runs. These are single-run observations only; no claim is made for high samples, large production assets, or other hardware.

A separate generated 12,000-triangle OBJ parsed and rendered at 64×64 in approximately 0.07 s total wall time. A 32×32-grid seeded procedural heightfield (1,922 triangles) generated deterministically, validated, and rendered to 160×120 PNG in approximately 0.025 s on the same host. These are smoke/stress checks, not large-scene benchmarks; peak RSS was not recorded for them.

## Limits

The renderer streams PPM scanlines, but stores imported OBJ vertices/triangles and the BVH in memory. Input limits are five million OBJ positions and one million scene triangles, not recommended 4 GB workloads. There is no chunk loading, LOD, cancellation, low-memory preset, or peak memory display. The renderer is single-threaded and current mesh material support is diffuse MTL `Kd` only. UVs are imported but textures are not sampled. 4K output was verified for the simple and tiny OBJ sample at one sample per pixel; high-quality settings, complex environments, and image quality at 4K remain unverified. There is no PNG or FFmpeg integration.
