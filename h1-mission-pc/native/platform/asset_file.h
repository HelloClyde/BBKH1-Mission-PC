#ifndef MISSION_ASSET_FILE_H
#define MISSION_ASSET_FILE_H
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

typedef struct AssetFile AssetFile;
/** Open a legacy file or an indexed H1CZ resource; only read-only modes are accepted. */
AssetFile *asset_file_open(const char *path, const char *mode);
/** Read complete elements, decoding only the blocks intersecting the requested range. */
size_t asset_file_read(void *destination, size_t size, size_t count, AssetFile *file);
/** Seek in the original logical byte stream without expanding the installed resource. */
int asset_file_seek(AssetFile *file, int64_t offset, int origin);
/** Return the logical, uncompressed position, including offsets beyond 4 GiB. */
int64_t asset_file_tell(AssetFile *file);
/** Read one logical byte, or EOF at the end or on a decoding error. */
int asset_file_getc(AssetFile *file);
/** Release the single decoded-block buffer, decoder context and native file handle. */
int asset_file_close(AssetFile *file);
#endif
