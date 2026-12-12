#ifndef MISSION_SKILLS_LEARNING_H
#define MISSION_SKILLS_LEARNING_H
#include "compat/scalar_types.h"

/** 仅恢复旧存档中缺失的未学习飞镖一级编号。 */
void skills_restore_missing_dart(void);

/**
 * 显示技能列表、学习条件及当前等级，处理学习与选择。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t skills_dialog_run(int actor_address);

/**
 * 校验技能点和学习条件，更新角色技能记录。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t skill_learn(int actor_address, uint16_t skill_id, char show_message);

/**
 * 按技能编号搜索角色技能记录数组。
 */
uint32_t skill_find_slot(short skill_id, int skill_records, uint32_t record_count);

#endif
