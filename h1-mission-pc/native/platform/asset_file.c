#include "platform/asset_file.h"
#include "platform/file_io.h"
#include "platform/image_pack.h"
#include "zstd.h"
#include "webp/decode.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

enum { ASSET_HEADER_BYTES = 24, ASSET_ENTRY_BYTES = 16, MAX_BLOCK_BYTES = 16 * 1024 * 1024 };
struct AssetFile {
    FILE *source;
    uint64_t physical_bytes, logical_bytes, position;
    uint32_t block_size, block_count, cached_block, version;
    int compressed;
    unsigned char *decoded, *stored, *intermediate;
    size_t stored_capacity;
    ZSTD_DCtx *decoder;
    ImagePack *images;
};

/** Decode wire integers explicitly; the archive has no native padding or pointer fields. */
static uint32_t read_u32(const unsigned char *bytes)
{
    return (uint32_t)bytes[0] | (uint32_t)bytes[1] << 8 |
           (uint32_t)bytes[2] << 16 | (uint32_t)bytes[3] << 24;
}

/** Read an unsigned 64-bit directory offset from its little-endian representation. */
static uint64_t read_u64(const unsigned char *bytes)
{
    return read_u32(bytes) | (uint64_t)read_u32(bytes + 4) << 32;
}

AssetFile *asset_file_open(const char *path, const char *mode)
{
    if (strcmp(mode, "rb") && strcmp(mode, "r")) { errno = EINVAL; return NULL; }
    FILE *source = fopen(path, "rb");
    if (!source) return NULL;
    AssetFile *file = calloc(1, sizeof(*file));
    if (!file) { fclose(source); return NULL; }
    file->source = source;
    file->cached_block = UINT32_MAX;
    if (mission_file_seek(source, 0, SEEK_END)) goto invalid;
    int64_t physical = mission_file_tell(source);
    if (physical < 0 || mission_file_seek(source, 0, SEEK_SET)) goto invalid;
    file->physical_bytes = file->logical_bytes = (uint64_t)physical;
    unsigned char header[ASSET_HEADER_BYTES];
    size_t bytes = fread(header, 1, sizeof(header), source);
    if (bytes >= 4 && !memcmp(header,"H1IP",4)) {
        file->images=image_pack_open(source,file->physical_bytes);
        if(!file->images)goto invalid;
        file->logical_bytes=image_pack_size(file->images);file->compressed=1;
    } else if (bytes >= 4 && !memcmp(header, "H1CZ", 4)) {
        if (bytes != sizeof(header) || (read_u32(header + 4) != 1 && read_u32(header + 4) != 2)) goto invalid;
        file->version = read_u32(header + 4);
        file->block_size = read_u32(header + 8);
        file->block_count = read_u32(header + 12);
        file->logical_bytes = read_u64(header + 16);
        if (file->block_size < 4096 || file->block_size > MAX_BLOCK_BYTES ||
            (file->block_size & (file->block_size - 1)) ||
            file->logical_bytes > INT64_MAX || file->block_count > 1048576 ||
            file->block_count != file->logical_bytes / file->block_size +
                (file->logical_bytes % file->block_size != 0) ||
            ASSET_HEADER_BYTES + (uint64_t)file->block_count * ASSET_ENTRY_BYTES > file->physical_bytes)
            goto invalid;
        file->compressed = 1;
    }
    if (mission_file_seek(source, 0, SEEK_SET)) goto invalid;
    return file;
invalid:
    asset_file_close(file);
    errno = EINVAL;
    return NULL;
}

/** Validate one indexed block before allocation, IO or decompression into the bounded cache. */
static int load_block(AssetFile *file, uint32_t index)
{
    if (file->cached_block == index) return 1;
    file->cached_block = UINT32_MAX;
    if (index >= file->block_count) return 0;
    unsigned char entry[ASSET_ENTRY_BYTES];
    if (mission_file_seek(file->source, ASSET_HEADER_BYTES + (uint64_t)index * ASSET_ENTRY_BYTES, SEEK_SET) ||
        fread(entry, 1, sizeof(entry), file->source) != sizeof(entry)) return 0;
    uint64_t offset = read_u64(entry);
    uint32_t bytes = read_u32(entry + 8), codec = read_u32(entry + 12);
    uint64_t directory_end = ASSET_HEADER_BYTES + (uint64_t)file->block_count * ASSET_ENTRY_BYTES;
    size_t expected = file->block_size;
    if (file->logical_bytes - (uint64_t)index * file->block_size < expected)
        expected = (size_t)(file->logical_bytes - (uint64_t)index * file->block_size);
    if (offset < directory_end || offset > file->physical_bytes ||
        !bytes || bytes > file->block_size + 65536 || bytes > file->physical_bytes - offset ||
        codec < 1 || codec > (file->version == 1 ? 1u : 3u)) return 0;
    if (!file->decoded) file->decoded = malloc(file->block_size + 65536);
    if (!file->decoded) return 0;
    if (mission_file_seek(file->source, offset, SEEK_SET)) return 0;
    {
        if (file->stored_capacity < bytes) {
            unsigned char *replacement = realloc(file->stored, bytes);
            if (!replacement) return 0;
            file->stored = replacement; file->stored_capacity = bytes;
        }
        if (!file->decoder) file->decoder = ZSTD_createDCtx();
        if (!file->decoder || fread(file->stored, 1, bytes, file->source) != bytes) return 0;
        if (codec == 1) {
            size_t decoded = ZSTD_decompressDCtx(file->decoder, file->decoded, expected, file->stored, bytes);
            if (ZSTD_isError(decoded) || decoded != expected) return 0;
        } else {
            if (!file->intermediate) file->intermediate = malloc(file->block_size + 65536);
            if (!file->intermediate) return 0;
            size_t decoded = ZSTD_decompressDCtx(file->decoder, file->intermediate,
                file->block_size + 65536, file->stored, bytes);
            if (ZSTD_isError(decoded)) return 0;
            if (codec == 2) {
                if (decoded != expected) return 0;
                size_t pixels = expected / 4;
                unsigned blue = 0, green = 0, red = 0, alpha = 0;
                for (size_t pixel = 0; pixel < pixels; ++pixel) {
                    blue += file->intermediate[pixel]; green += file->intermediate[pixels+pixel];
                    red += file->intermediate[2*pixels+pixel]; alpha += file->intermediate[3*pixels+pixel];
                    file->decoded[4*pixel] = (unsigned char)(blue+green);
                    file->decoded[4*pixel+1] = (unsigned char)green;
                    file->decoded[4*pixel+2] = (unsigned char)(red+green);
                    file->decoded[4*pixel+3] = (unsigned char)alpha;
                }
                memcpy(file->decoded+pixels*4, file->intermediate+pixels*4, expected-pixels*4);
            } else {
                WebPBitstreamFeatures features;
                if (WebPGetFeatures(file->intermediate, decoded, &features) != VP8_STATUS_OK ||
                    features.format != 2 || features.width <= 0 || features.height <= 0 ||
                    (uint64_t)features.width*features.height*4 < expected ||
                    (uint64_t)features.width*features.height*4 > expected+65536 ||
                    !WebPDecodeBGRAInto(file->intermediate, decoded, file->decoded,
                        file->block_size+65536, features.width*4)) return 0;
            }
        }
    }
    file->cached_block = index;
    return 1;
}

size_t asset_file_read(void *destination, size_t size, size_t count, AssetFile *file)
{
    if (!size || !count || count > SIZE_MAX / size) return 0;
    size_t wanted = size * count, received = 0;
    uint64_t remaining = file->logical_bytes - file->position;
    if (wanted > remaining) wanted = (size_t)remaining;
    if(file->images) {
        received=image_pack_read(file->images,file->position,destination,wanted);
        file->position+=received;if(received<wanted)errno=EIO;return received/size;
    }
    if (!file->compressed) {
        received = fread(destination, 1, wanted, file->source);
        file->position += received;
        return received / size;
    }
    while (received < wanted) {
        uint32_t block = (uint32_t)(file->position / file->block_size);
        size_t within = (size_t)(file->position % file->block_size);
        if (!load_block(file, block)) { errno = EIO; break; }
        size_t take = file->block_size - within;
        if (take > wanted - received) take = wanted - received;
        memcpy((unsigned char *)destination + received, file->decoded + within, take);
        received += take; file->position += take;
    }
    return received / size;
}

int asset_file_seek(AssetFile *file, int64_t offset, int origin)
{
    uint64_t base;
    if (origin == SEEK_SET) base = 0;
    else if (origin == SEEK_CUR) base = file->position;
    else if (origin == SEEK_END) base = file->logical_bytes;
    else { errno = EINVAL; return -1; }
    uint64_t distance = offset < 0 ? (uint64_t)(-(offset + 1)) + 1 : (uint64_t)offset;
    if ((offset < 0 && distance > base) ||
        (offset >= 0 && distance > file->logical_bytes - base)) { errno = EINVAL; return -1; }
    uint64_t target = offset < 0 ? base - distance : base + distance;
    if (!file->compressed && mission_file_seek(file->source, target, SEEK_SET)) return -1;
    file->position = target;
    return 0;
}

int64_t asset_file_tell(AssetFile *file) { return (int64_t)file->position; }

int asset_file_getc(AssetFile *file)
{
    unsigned char byte;
    return asset_file_read(&byte, 1, 1, file) == 1 ? byte : EOF;
}

int asset_file_close(AssetFile *file)
{
    if (!file) return 0;
    int result = fclose(file->source);
    image_pack_close(file->images);
    ZSTD_freeDCtx(file->decoder);
    free(file->stored); free(file->decoded); free(file->intermediate); free(file);
    return result;
}
