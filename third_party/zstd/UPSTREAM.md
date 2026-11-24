# Zstandard decompressor

Official facebook/zstd v1.5.7, BSD license (LICENSE). Only the decoder is compiled, with ZSTD_DISABLE_ASM=1.

Archive SHA256: eb33e51f49a15e023950cd7825ca74a4a2b43db8354825ac24fc1b7ee09e6fa3

From build/single_file_libs: `python combine.py -r ../../lib -x legacy/zstd_legacy.h -o zstddeclib.c zstddeclib-in.c`. Headers are upstream lib/zstd.h and lib/zstd_errors.h.
