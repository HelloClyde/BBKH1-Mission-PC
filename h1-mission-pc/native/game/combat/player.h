#ifndef MISSION_COMBAT_PLAYER_H
#define MISSION_COMBAT_PLAYER_H
#include "compat/scalar_types.h"

/**
 * 计算玩家对目标的命中和伤害并应用结果。
 */
uint32_t player_resolve_hit(uint32_t actor_slot, uint32_t enemy_slot, uint8_t attack_kind);

/**
 * 扣除敌人生命，处理死亡、经验和剧情入口。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t enemy_apply_damage(uint32_t reserved, int enemy_address, short damage,
                            uint32_t hit_chance);

/**
 * 根据玩家位置和朝向搜索近战目标。
 */
uint32_t player_find_attack_target(uint32_t actor_slot);

/**
 * 推进技能动作帧，并在命中帧应用技能。
 */
uint32_t player_update_skill_animation(void);

/**
 * 依次处理玩家普通攻击和技能施放。
 */
uint32_t player_update_combat(uint32_t actor_slot);

#endif
