#ifndef MISSION_TERRAIN_WORLD_H
#define MISSION_TERRAIN_WORLD_H
#include <stdint.h>
#include <stdio.h>

typedef struct TerrainWorld {
    char path[512];
    uint32_t resource, hash, columns, rows, density, width, height;
    int checked, available;
} TerrainWorld;

/** 仅启用资源号、原地图内容和尺寸都匹配的离线 SeedVR 地表。 */
int terrain_world_select(TerrainWorld *world, const char *texture_directory, uint32_t resource,
                         uint32_t hash, unsigned columns, unsigned rows, FILE *trace);
/** 按世界坐标读取带相邻保护像素的缓存块；透明区域保留原水面及空格回退。 */
uint32_t *terrain_world_chunk(const TerrainWorld *world, int chunk_x, int chunk_y,
                              int density, int border, int *complete);
#endif
