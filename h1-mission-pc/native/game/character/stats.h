#ifndef MISSION_CHARACTER_STATS_H
#define MISSION_CHARACTER_STATS_H
#include "compat/scalar_types.h"

/**
 * 根据武器、灵气点和基础攻击重算灵气攻击上下界。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_spirit_attack(int actor_address);

/**
 * 重算角色攻击、防御、生命、灵气和技能值等派生属性。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_derived_stats(int actor_address);

/**
 * 由基础体格计算攻击上下界。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_base_attack(int actor_address);

/**
 * 根据武器、技能点和基础攻击重算技能攻击上下界。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_skill_attack(int actor_address);

/**
 * 由属性和等级计算命中数值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_accuracy(int actor_address);

/**
 * 将角色敏捷同步到对应派生字段。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_agility_value(int actor_address);

/**
 * 将基础攻击速率恢复为默认值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_reset_attack_rate(int actor_address);

/**
 * 由角色基础属性计算防御基值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_base_defense(int actor_address);

/**
 * 计入装备和属性后重算第一组防御。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t actor_rebuild_primary_defense(int actor_address, uint32_t reserved,
                                       uint32_t equipment_bonus);

/**
 * 计入装备和属性后重算第二组防御。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t actor_rebuild_secondary_defense(int actor_address, uint32_t reserved,
                                         uint32_t equipment_bonus);

/**
 * 由角色属性计算闪避基值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_evasion(int actor_address);

/**
 * 根据角色属性和等级重算最大生命值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_max_health(int actor_address);

/**
 * 根据灵气点和等级重算最大灵气值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_max_spirit(int actor_address);

/**
 * 根据技能点和等级重算最大技能值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_max_skill(int actor_address);

/**
 * 按玩家命中与目标闪避计算命中百分比。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t combat_player_hit_chance(int actor_address, int target_address);

/**
 * 按敌方命中与玩家闪避计算命中百分比。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t combat_enemy_hit_chance(int actor_address, int target_address);

#endif
