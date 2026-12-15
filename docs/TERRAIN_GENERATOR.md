# Procedural terrain (experimental)

Generate a reproducible OBJ heightfield and self-contained KCE project:

```sh
kce --generate-terrain /tmp/hills --seed 42 --resolution 64
kce --validate /tmp/hills/terrain.kce
kce --render /tmp/hills/terrain.kce --output /tmp/hills/preview.png --width 640 --height 360
kce --render-animation /tmp/hills/terrain.kce --output /tmp/hills/frames --start 1 --end 120 --fps 24
```

Resolution is 8..256 vertices on each side. A seeded hash-based, multi-frequency value-noise field is mixed with broad hill forms. The generator writes OBJ positions, UVs, smooth normals, two elevation-based MTL assignments, and a tiny bundled PPM soil texture. The generated project includes a simple linear camera move. Re-running with the same seed and settings produced byte-identical OBJ output in the tested 32-grid case.

This is a basic heightfield starting point, not a realistic world generator. It does not make overhangs/cliffs, rivers, roads, trees, buildings, biome transitions, erosion simulation, or collision-aware scattering; its soil texture is small and tiled. Max resolution creates 130,050 triangles and should not be used in low-memory workflows without measurement. The generator refuses to overwrite an existing output directory.
