#ifndef MISSION_CHARACTER_PROGRESSION_H
#define MISSION_CHARACTER_PROGRESSION_H
#include "compat/scalar_types.h"

/**
 * 检查经验阈值，提升等级并发放属性与技能点。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_try_level_up(int actor_address);

/**
 * 按原经验倍率增加经验并检查升级。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_award_scaled_experience(int actor_address, uint32_t experience);

/**
 * 增加击杀奖励经验并处理升级。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_award_experience(int actor_address, int experience);

/**
 * 扣除本级经验的一半作为死亡损失。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_apply_death_penalty(int actor_address);

/**
 * 按脚本要求调整角色经验并检查升级。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_adjust_experience(int actor_address, char experience);

/**
 * 在指定角色槽创建玩家并初始化位置和基础属性。
 */
uint32_t actor_create_player(uint32_t actor_slot, uint16_t spawn_resource,
                             uint16_t appearance_resource, uint16_t spawn_state);

#endif
