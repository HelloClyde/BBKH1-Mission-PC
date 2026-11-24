Deterministic raw bytes and checked Zstd blocks, plus intentionally damaged H1CZ fixtures. Python random.Random(427), Zstandard 1.5.7 / python-zstandard 0.25.0, 4096-byte blocks. No game art.

H1CZ v2 predicted.h1cz and webp.h1cz use the same reference bytes, including an incomplete final BGRA pixel. The former uses reversible color/previous-pixel/plane prediction. The latter uses WebP 1.6.0 / Pillow 12.3.0, exact lossless BGRA, width 64, method 4; both are wrapped in checksummed Zstd level 19. Their corrupt variants alter the final checksum. These compare the Python encoder against the independent native decoder.

lossy-webp.h1cz and oversized-webp.h1cz have valid Zstd checksums but forbidden WebP payloads: lossy RGB or an output exceeding the bounded block allocation. The native reader must reject both.
