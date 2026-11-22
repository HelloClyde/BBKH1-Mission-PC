#ifndef MISSION_COMBAT_TARGETING_H
#define MISSION_COMBAT_TARGETING_H
#include <stdint.h>
/** 在原版前方三格中找活怪；其他占位和尸体不能遮掉有效候选。 */
uint32_t combat_pick_melee_target(unsigned actor_slot,unsigned facing);
/** 鼠标接近选定目标后，面向确实能攻击到该目标的原版方向。 */
int combat_face_melee_target(unsigned actor_slot,unsigned enemy_slot);
/** 按实际精灵位置及 alpha 选取鼠标下的活怪，未选中返回 -1。 */
int combat_pick_enemy_sprite(int world_x,int world_y);
#endif
