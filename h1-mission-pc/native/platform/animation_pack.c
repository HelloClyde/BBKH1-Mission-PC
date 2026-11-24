#include <errno.h>
#include "platform/asset_file.h"
#include "platform/animation_pack.h"
#include "platform/runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct AnimationHeader {
    char magic[4];
    uint32_t version, logical_width, logical_height, width, height;
    uint32_t columns, rows, multiplier, edge_count, frame_count;
} AnimationHeader;
typedef struct AnimationEdge { uint32_t before, after; } AnimationEdge;
typedef struct AnimationFrame { uint32_t offset, bytes; } AnimationFrame;
_Static_assert(sizeof(AnimationHeader) == 44, "H1AN header");
struct AnimationPack {
    AnimationHeader header;
    AnimationEdge *edges;
    AnimationFrame *frames;
    char path[320];
};

/** Validate dimensions, directory ranges and file size before any allocation or read. */
AnimationPack *animation_pack_open(SdlGameRuntime *runtime, const char *path,
    unsigned logical_width, unsigned logical_height, unsigned columns, unsigned rows)
{
    AssetFile *file = asset_file_open(path, "rb");
    if (!file) {
        if (errno != ENOENT) runtime_fail(runtime, 0, "animation resource open");
        return NULL;
    }
    AnimationPack *pack = calloc(1, sizeof(*pack));
    if (!pack) { asset_file_close(file); runtime_fail(runtime, 0, "animation directory allocation"); return NULL; }
    AnimationHeader *header = &pack->header;
    int valid = asset_file_read(header, 1, sizeof(*header), file) == sizeof(*header) &&
        !memcmp(header->magic, "H1AN", 4) && header->version == 1 &&
        header->logical_width == logical_width && header->logical_height == logical_height &&
        header->columns == columns && header->rows == rows &&
        header->width && header->height && header->width <= 16384 && header->height <= 16384 &&
        (uint64_t)header->width * header->height <= 16000000 &&
        header->multiplier >= 2 && header->multiplier <= 16 && header->edge_count <= 4096 &&
        header->frame_count == header->edge_count * (header->multiplier - 1);
    int64_t file_bytes = 0;
    if (valid && !asset_file_seek(file, 0, SEEK_END)) file_bytes = asset_file_tell(file); else valid = 0;
    uint64_t directory_end = sizeof(*header) + (uint64_t)header->edge_count * sizeof(AnimationEdge) +
        (uint64_t)header->frame_count * sizeof(AnimationFrame);
    if (file_bytes < 0 || directory_end > (uint64_t)file_bytes) valid = 0;
    if (valid) {
        pack->edges = calloc(header->edge_count + 1, sizeof(AnimationEdge));
        pack->frames = calloc(header->frame_count + 1, sizeof(AnimationFrame));
        valid = pack->edges && pack->frames && !asset_file_seek(file, sizeof(*header), SEEK_SET) &&
            asset_file_read(pack->edges, sizeof(AnimationEdge), header->edge_count, file) == header->edge_count &&
            asset_file_read(pack->frames, sizeof(AnimationFrame), header->frame_count, file) == header->frame_count;
    }
    for (unsigned index = 0; valid && index < header->edge_count; ++index)
        valid = pack->edges[index].before < columns * rows && pack->edges[index].after < columns * rows;
    for (unsigned index = 0; valid && index < header->frame_count; ++index) {
        AnimationFrame frame = pack->frames[index];
        valid = frame.offset >= directory_end && frame.bytes >= 4 &&
            (uint64_t)frame.offset + frame.bytes <= (uint64_t)file_bytes;
    }
    asset_file_close(file);
    if (!valid || strlen(path) >= sizeof(pack->path)) {
        animation_pack_close(pack);
        runtime_fail(runtime, 0, "invalid or truncated actor animation pack");
        return NULL;
    }
    strcpy(pack->path, path);
    return pack;
}

/** Logical grid and anchor are fixed; physical pixels remain independent of output resolution. */
void animation_pack_dimensions(const AnimationPack *pack, unsigned *width, unsigned *height)
{
    *width = pack->header.width; *height = pack->header.height;
}

/** Original endpoints remain exact; only approved intermediate edges can be selected. */
int animation_pack_frame(const AnimationPack *pack, unsigned before, unsigned after,
    unsigned fraction, unsigned *frame)
{
    if (!pack || fraction >= 65536 || before == after) return 0;
    unsigned step = (uint64_t)fraction * pack->header.multiplier / 65536;
    for (unsigned index = 0; index < pack->header.edge_count; ++index)
        if (pack->edges[index].before == before && pack->edges[index].after == after) {
            *frame = step ? index * (pack->header.multiplier - 1) + step - 1 : UINT_MAX;
            return 1;
        }
    return 0;
}

/** Each RLE command is checked against both the payload boundary and the output canvas. */
int animation_pack_decode(const AnimationPack *pack, unsigned frame, uint32_t *pixels)
{
    if (!pack || frame >= pack->header.frame_count) return 0;
    AnimationFrame entry = pack->frames[frame];
    AssetFile *file = asset_file_open(pack->path, "rb");
    if (!file) return 0;
    unsigned consumed = 0, written = 0, count = pack->header.width * pack->header.height;
    int valid = !asset_file_seek(file, entry.offset, SEEK_SET);
    while (valid && consumed < entry.bytes && written < count) {
        uint32_t command;
        if (entry.bytes - consumed < 4 || asset_file_read(&command, 4, 1, file) != 1) { valid = 0; break; }
        consumed += 4;
        unsigned run = command & 0x7fffffff;
        if (!run || run > count - written) { valid = 0; break; }
        if (command & 0x80000000) memset(pixels + written, 0, (size_t)run * 4);
        else {
            if ((uint64_t)run * 4 > entry.bytes - consumed || asset_file_read(pixels + written, 4, run, file) != run) {
                valid = 0; break;
            }
            consumed += run * 4;
        }
        written += run;
    }
    asset_file_close(file);
    return valid && consumed == entry.bytes && written == count;
}

/** No permanent file handles or pixel buffers are held by the directory. */
void animation_pack_close(AnimationPack *pack)
{
    if (pack) { free(pack->edges); free(pack->frames); free(pack); }
}
