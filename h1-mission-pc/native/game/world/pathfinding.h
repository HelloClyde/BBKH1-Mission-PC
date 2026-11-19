#ifndef MISSION_WORLD_PATHFINDING_H
#define MISSION_WORLD_PATHFINDING_H
#include "compat/scalar_types.h"

/**
 * 为实体构建到目标瓦片的路径。
 */
uint32_t path_find(short source_column, short source_row, short target_column, short target_row,
                   uint32_t path_out, uint32_t path_count_out, uint8_t entity_kind);

#endif
