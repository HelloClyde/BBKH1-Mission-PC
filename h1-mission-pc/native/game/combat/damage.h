#ifndef MISSION_COMBAT_DAMAGE_H
#define MISSION_COMBAT_DAMAGE_H
#include "compat/scalar_types.h"

/**
 * 抽取玩家攻击范围并应用防御、穿透和暴击概率。
 */
int combat_roll_player_damage(int attacker_address, int target_address, char attack_kind);

/**
 * 计算敌方攻击造成的伤害，并应用闪避和减伤。
 */
int combat_roll_enemy_damage(int defender_address, int attacker_address, char attack_kind);

#endif
