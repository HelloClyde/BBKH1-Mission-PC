#include "platform/asset_file.h"
#include "platform/terrain_world.h"
#include "platform/file_io.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { WORLD_CHUNK_WIDTH = 128, WORLD_CHUNK_HEIGHT = 64, WORLD_HEADER_BYTES = 44 };

/** 以整数全局相位向下取整，相邻缓存的重叠像素不会因浮点累加产生色差。 */
static int world_floor_ratio(int64_t numerator, int denominator)
{
    return (int)(numerator/denominator-(numerator%denominator < 0));
}

/** 校验完整文件长度及绑定信息，地图格改变后不能错误复用同号地面的旧画面。 */
int terrain_world_select(TerrainWorld *world, const char *texture_directory, uint32_t resource,
                         uint32_t hash, unsigned columns, unsigned rows, FILE *trace)
{
    if (world->checked && world->resource == resource && world->hash == hash &&
        world->columns == columns && world->rows == rows)
        return world->available;
    memset(world, 0, sizeof(*world));
    world->checked = 1; world->resource = resource; world->hash = hash;
    world->columns = columns; world->rows = rows;
    int length = snprintf(world->path, sizeof(world->path), "%s/../terrain/world-%05u.h1wg",
                          texture_directory, resource);
    if (length < 0 || length >= (int)sizeof(world->path)) return 0;
    AssetFile *stream = asset_file_open(world->path, "rb");
    if (!stream) return 0;
    uint32_t header[11];
    int valid = asset_file_read(header, 4, 11, stream) == 11 && !memcmp(header, "H1WG", 4) &&
        header[1] == 1 && header[2] == resource && header[3] == hash &&
        header[4] == columns && header[5] == rows && header[6] >= 1 && header[6] <= 8 &&
        header[7] > 0 && header[7] <= 65536 && header[8] > 0 && header[8] <= 65536 &&
        (uint64_t)header[7]*header[8] <= 1024u*1024u*1024u && header[9] == 1 && !header[10] &&
        (uint64_t)(columns*32u+32u)*header[6] == header[7] &&
        (uint64_t)(rows*8u+32u)*header[6] == header[8];
    if (valid)
        valid = !asset_file_seek(stream, 0, SEEK_END) &&
            asset_file_tell(stream) == WORLD_HEADER_BYTES+(int64_t)header[7]*header[8]*4;
    asset_file_close(stream);
    if (valid) {
        world->density = header[6]; world->width = header[7]; world->height = header[8];
        world->available = 1;
    }
    if (trace)
        fprintf(trace, "TERRAIN_WORLD %s resource=%u hash=%08x pixels=%ux%u\n",
                valid ? "ready" : "fallback", resource, hash, world->width, world->height);
    return valid;
}

/** 双线性采样同一张已融合世界表面；不同缓存块不会各自推理或各自选择边缘。 */
uint32_t *terrain_world_chunk(const TerrainWorld *world, int chunk_x, int chunk_y,
                              int density, int border, int *complete)
{
    *complete = 0;
    if (!world->available || density < 1 || density > 8 || border < 0 || border > 16) return NULL;
    int width = WORLD_CHUNK_WIDTH*density+border*2;
    int height = WORLD_CHUNK_HEIGHT*density+border*2;
    int denominator = 2*density;
    int64_t sx = (2*((int64_t)chunk_x*WORLD_CHUNK_WIDTH*density-border)+1)*world->density-density;
    int64_t sy = (2*((int64_t)chunk_y*WORLD_CHUNK_HEIGHT*density-border)+1)*world->density-density;
    int left = world_floor_ratio(sx,denominator), top = world_floor_ratio(sy,denominator);
    int read_width = world_floor_ratio(sx+(int64_t)2*(width-1)*world->density,denominator)-left+2;
    int read_height = world_floor_ratio(sy+(int64_t)2*(height-1)*world->density,denominator)-top+2;
    uint32_t *source = calloc((size_t)read_width*read_height, 4);
    uint32_t *result = calloc((size_t)width*height, 4);
    AssetFile *stream = asset_file_open(world->path, "rb");
    if (!source || !result || !stream) {
        free(source); free(result); if (stream) asset_file_close(stream); return NULL;
    }
    int first = left < 0 ? -left : 0, last = read_width;
    if ((int64_t)left+last > world->width) last = (int)world->width-left;
    for (int row = 0; row < read_height && first < last; ++row) {
        int y = top+row;
        if (y < 0 || y >= (int)world->height) continue;
        int64_t offset = WORLD_HEADER_BYTES+((int64_t)y*world->width+left+first)*4;
        if (asset_file_seek(stream, offset, SEEK_SET) ||
            asset_file_read(source+(size_t)row*read_width+first,4,last-first,stream) != (size_t)(last-first)) {
            asset_file_close(stream); free(source); free(result); return NULL;
        }
    }
    asset_file_close(stream); *complete = 1;
    for (int y = 0; y < height; ++y) {
        int64_t numerator_y = sy+(int64_t)2*y*world->density;
        int py = world_floor_ratio(numerator_y,denominator), iy = py-top;
        double fy = (double)(numerator_y-(int64_t)py*denominator)/denominator;
        for (int x = 0; x < width; ++x) {
            int64_t numerator_x = sx+(int64_t)2*x*world->density;
            int px = world_floor_ratio(numerator_x,denominator), ix = px-left;
            double fx = (double)(numerator_x-(int64_t)px*denominator)/denominator;
            uint32_t a = source[iy*read_width+ix], b = source[iy*read_width+ix+1];
            uint32_t c = source[(iy+1)*read_width+ix], d = source[(iy+1)*read_width+ix+1];
            if ((a>>24) != 255 || (fx > 1e-8 && (b>>24) != 255) ||
                (fy > 1e-8 && (c>>24) != 255) || (fx*fy > 1e-8 && (d>>24) != 255)) {
                *complete = 0; continue;
            }
            uint32_t colour = 0xff000000u;
            for (int channel = 0; channel < 3; ++channel) {
                unsigned shift = channel*8;
                double upper = ((a>>shift)&255)*(1-fx)+((b>>shift)&255)*fx;
                double lower = ((c>>shift)&255)*(1-fx)+((d>>shift)&255)*fx;
                colour |= (uint32_t)(upper*(1-fy)+lower*fy+.5)<<shift;
            }
            result[y*width+x] = colour;
        }
    }
    free(source); return result;
}
