# Textures and material status

The current OBJ material subset supports `Kd` and one `map_Kd` diffuse image per `newmtl`. `map_Kd` accepts a path relative to the MTL file. Supported images are PPM P3 and P6, up to 4 million pixels per file and 16 million combined scene texture pixels. Image samples are loaded as 8-bit RGB. Missing images and malformed/truncated PPM files return errors; missing MTL files emit a warning. Map options, paths with spaces, PNG/JPEG, alpha, color profiles, and mipmaps are not supported.

OBJ UVs are barycentrically interpolated at triangle hits. The sampler wraps coordinates and bilinearly filters four texels. The sampled diffuse color is multiplied by MTL `Kd` and lit using the renderer's existing ambient-plus-Lambert diffuse model. This is a useful textured diffuse workflow, **not a complete PBR implementation**. Roughness, metallic, normal maps, AO maps, transparency, specular BRDFs, and HDR workflows remain unimplemented.

The original `examples/assets/faceted_rock.ppm` is a tiny procedural-style authored test texture, distributed with the project example and no external asset provenance.
