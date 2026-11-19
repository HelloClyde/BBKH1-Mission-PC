#ifndef MISSION_WORLD_NPCS_H
#define MISSION_WORLD_NPCS_H
#include "compat/scalar_types.h"

/**
 * 按场景障碍和活动范围为角色选择生成位置。
 */
uint32_t npc_choose_spawn_position(int npc_address, short tile_column, short tile_row);

/**
 * 解析角色描述并分配场景角色记录。
 * @param resource_id 资源索引中的编号。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t npc_spawn(uint32_t name, uint16_t resource_id, uint8_t action, short x, short y,
                   uint8_t direction, uint32_t reserved, uint16_t appearance, uint32_t reserved_9,
                   uint32_t reserved_10, uint8_t range_x, uint8_t range_y, uint16_t actor_id);

/**
 * 遍历当前场景角色并推进各自动作。
 */
uint32_t npcs_update(void);

/**
 * 遍历当前场景敌人并推进各自动作。
 */
uint32_t enemies_update(void);

/**
 * 执行角色移动一步并更新碰撞与绘制顺序。
 */
uint32_t npc_move_step(uint32_t npc_slot);

/**
 * 在场景角色上方绘制姓名和文字提示。
 */
uint32_t npcs_draw_names(void);

/**
 * 遍历角色槽并分派逐帧动作。
 */
uint32_t npcs_update_actions(void);

/**
 * 清空指定角色记录。
 */
uint32_t npc_remove(uint32_t npc_slot);

/**
 * 将指定角色标记为隐藏。
 */
uint32_t npc_hide(uint32_t npc_slot);

/**
 * 清空场景中全部角色记录。
 */
uint32_t npcs_clear(void);

/**
 * 按角色编号搜索角色槽。
 */
char npc_find_by_id(short actor_id, uint8_t *slot_out);

#endif
