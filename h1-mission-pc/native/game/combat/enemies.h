#ifndef MISSION_COMBAT_ENEMIES_H
#define MISSION_COMBAT_ENEMIES_H
#include "compat/scalar_types.h"

/**
 * 计算敌人对玩家的命中和伤害并应用结果。
 */
uint32_t enemy_resolve_hit(uint32_t actor_slot, uint32_t enemy_slot, uint8_t attack_kind);

/**
 * 扣除玩家生命并在死亡时进入失败处理。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t player_apply_damage(uint32_t reserved, int attacker_address, short damage,
                             uint32_t hit_chance);

/**
 * 读取敌人资源并分配初始属性、位置和活动范围。
 * @param resource_id 资源索引中的编号。
 */
uint32_t enemy_spawn(uint16_t resource_id, short x, short y, uint8_t direction, uint8_t action,
                     uint8_t flags, uint16_t appearance, uint16_t script_id,
                     uint16_t interaction_id, uint16_t level, uint8_t range_x, uint8_t range_y);

/**
 * 根据当前动作推进玩家状态与场景位置。
 */
uint32_t player_update_action_state(void);

/**
 * 将路线节点写入指定敌人的移动记录。
 */
uint32_t enemy_set_route(uint32_t enemy_slot, uint32_t node_count, int nodes);

/**
 * 按敌人状态分派待机、追踪、攻击和技能逻辑。
 */
uint32_t enemy_update_action(uint32_t enemy_slot);

/**
 * 按方向检查通行条件并更新场景实体的位置。
 */
uint32_t world_move_entity_step(uint8_t entity_kind, short entity_slot, short direction);

/**
 * 更新敌人生成、待机计时和动作状态。
 */
uint32_t enemies_update_states(void);

/**
 * 按资源编号查找敌人并返回槽位。
 * @param resource_id 资源索引中的编号。
 */
short enemy_find_by_resource(short resource_id, uint16_t *slot_out);

/**
 * 清空指定敌人记录。
 */
uint32_t enemy_remove(uint32_t enemy_slot);

/**
 * 清空当前地图的全部敌人记录。
 */
uint32_t enemies_clear(void);

#endif
