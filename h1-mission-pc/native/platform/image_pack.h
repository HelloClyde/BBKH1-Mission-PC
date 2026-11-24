#ifndef MISSION_IMAGE_PACK_H
#define MISSION_IMAGE_PACK_H
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
typedef struct ImagePack ImagePack;
/** Open an image-indexed logical stream. The caller retains ownership of the physical file. */
ImagePack *image_pack_open(FILE *source, uint64_t physical_bytes);
/** Return the original H1TX/H1AN/H1WG stream length, including lossless metadata. */
uint64_t image_pack_size(const ImagePack *pack);
/** Decode intersecting images on demand; world tiles share global overlap coordinates. */
size_t image_pack_read(ImagePack *pack, uint64_t position, void *destination, size_t bytes);
/** Release metadata and bounded decoded-image caches. */
void image_pack_close(ImagePack *pack);
#endif
