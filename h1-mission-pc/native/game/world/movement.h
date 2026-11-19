#ifndef MISSION_WORLD_MOVEMENT_H
#define MISSION_WORLD_MOVEMENT_H
#include "compat/scalar_types.h"

/**
 * 依据目标与输入推进玩家移动，处理碰撞及触发点。
 */
uint32_t player_move_step(uint32_t actor_slot, char movement_mode);

/**
 * 检测当前位置的触发区域并运行对应场景脚本。
 */
uint32_t world_trigger_tile_script(short source_column, short source_row, short target_column,
                                   short target_row, int entity_slot, char entity_kind);

/**
 * 设置地图实体占用标志。
 */
uint32_t world_mark_entity_tile(short column, short row);

/**
 * 清除地图实体占用标志。
 */
uint32_t world_clear_entity_tile(short column, short row);

/**
 * 检查玩家附近可交互实体并执行其脚本。
 */
uint32_t world_interact_nearby(void);

/**
 * 对选定位置或实体执行场景交互。
 */
uint32_t world_interact_target(void);

/**
 * 检查瓦片是否携带场景触发标志。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t map_tile_is_trigger(uint32_t reserved, uint32_t reserved_2, short column, short row);

/**
 * 按瓦片坐标查找角色、敌人或场景物件。
 */
int *world_find_entity_at_tile(int *column, uint8_t row, short entity_kind);

/**
 * 读取方向输入，推进移动并同步攻击状态。
 */
uint32_t player_update_movement(void);

#endif
