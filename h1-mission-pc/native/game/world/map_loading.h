#ifndef MISSION_WORLD_MAP_LOADING_H
#define MISSION_WORLD_MAP_LOADING_H
#include "compat/scalar_types.h"

/**
 * 执行地图切换脚本，重建图层、实体和场景资源。
 */
/* WARNING: Removing unreachable block (ram,0x83c2b614) */ /* WARNING: Removing unreachable block
                                                              (ram,0x83c2b518) */
/* WARNING: Removing unreachable block (ram,0x83c2b400) */ /* WARNING: Removing unreachable block
                                                              (ram,0x83c2b254) */
/* WARNING: Removing unreachable block (ram,0x83c2b108) */ /* WARNING: Removing unreachable block
                                                              (ram,0x83c2b164) */
/* WARNING: Removing unreachable block (ram,0x83c2b39c) */ /* WARNING: Removing unreachable block
                                                              (ram,0x83c2b4a8) */
/* WARNING: Removing unreachable block (ram,0x83c2b58c) */
/* WARNING: Removing unreachable block (ram,0x83c2b690) */ uint32_t
map_enter(uint16_t map_id, short x, short y);

/**
 * 释放当前地图图层和临时瓦片缓存。
 */
uint32_t map_release(void);

/**
 * 释放当前场景实体描述缓存。
 */
uint32_t world_release_entity_cache(void);

/**
 * 按资源编号取得实体外观、碰撞与动画描述。
 * @param resource_id 资源索引中的编号。
 */
uint32_t entity_descriptor_get(short resource_id);

#endif
