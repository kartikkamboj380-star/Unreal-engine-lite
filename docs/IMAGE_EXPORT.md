# Image output formats

Renderer output format is selected from the filename extension:

- `.ppm`: binary P6, streamed scanline by scanline directly to the destination.
- `.png`: 8-bit RGB PNG with filter type 0 and a built-in zlib stream using DEFLATE stored blocks (no libpng/zlib dependency). For PNG the raw filtered scanlines are first streamed to a temporary file, then encoded into a PNG IDAT chunk and removed after success. The temporary file is created in the system temp directory; ensure it has room for roughly `height × (1 + 3 × width)` bytes. PNG is valid but intentionally uses uncompressed DEFLATE, so it is usually larger than an optimized PNG.

Both formats enforce output no-overwrite behavior and support the same CPU renderer. JPEG, alpha channels, color profiles, and compression tuning are not supported. Animated sequence output remains PPM for now; MP4 is not implemented.
