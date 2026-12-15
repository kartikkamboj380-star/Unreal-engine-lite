# Performance and limitations

Environment audited: Linux x86-64, Debian 12 GCC 12.2, 2 logical CPUs, about 3.8 GiB RAM available, 20 GiB free on the repository filesystem. `cmake` was not installed; `/dev/dri` was absent, so no graphics device was detected (not a definitive hardware GPU inventory). No 4K benchmark was run. The renderer keeps only the current output stream and per-pixel local state, but writes a full PPM image and does not bound disk usage. It is single-threaded. No measured peak RSS or render time is claimed. The small smoke test renders 32x24.

This is an early demonstrator, not a practical editor/rendering suite yet. No dedicated GPU is used or required for the CLI. Higher resolutions are accepted subject to hard limits, but speed, memory, and visual quality at 4K are unverified. Output is image-only PPM; there is no FFmpeg integration.
