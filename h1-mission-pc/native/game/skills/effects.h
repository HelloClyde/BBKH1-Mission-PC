#ifndef MISSION_SKILLS_EFFECTS_H
#define MISSION_SKILLS_EFFECTS_H
#include "compat/scalar_types.h"

/**
 * 推进移动投射物，检查碰撞并更新绘制记录。
 */
uint32_t skill_effect_update_projectile(short *effect_address);

/**
 * 按方向向量推进技能效果并处理命中。
 */
uint32_t skill_effect_update_directional(short *effect_address);

/**
 * 处理区域效果的周期触发和目标筛选。
 */
uint32_t skill_effect_update_area(int effect_address);

/**
 * 将效果附着到目标位置并应用持续状态。
 */
uint32_t skill_effect_update_attached(short *effect_address);

#endif
