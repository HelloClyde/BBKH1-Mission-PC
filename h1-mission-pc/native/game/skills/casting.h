#ifndef MISSION_SKILLS_CASTING_H
#define MISSION_SKILLS_CASTING_H
#include "compat/scalar_types.h"

/**
 * 根据技能效果类型生成特效、投射物或范围作用。
 */
uint32_t skill_cast(int skill_address, short x, short y, uint8_t direction, int caster_address);

/**
 * 遍历活动技能效果，更新寿命并回收结束的实例。
 */
uint32_t skill_effects_update(void);

#endif
