/** @file effects.c
 * skills/effects：按职责组织的原生 C 实现。
 */
#include "game/skills/effects.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/combat/enemies.h"
#include "game/combat/player.h"
#include "runtime/float32.h"
#include "runtime/strings.h"
#include "game/ui/hud.h"
#include "game/world/geometry.h"
#include "game/world/map_loading.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"

static uint32_t skill_effect_apply_to_target(int effect_address, uint16_t target_slot);
static uint32_t skill_effect_damage_player(int effect_address, uint32_t actor_slot);
static uint32_t skill_effect_damage_enemy(int effect_address, uint32_t enemy_slot);
static uint32_t skill_effect_heal_player(int effect_address, uint16_t actor_slot);
static uint32_t skill_effect_heal_enemy(int effect_address, uint16_t enemy_slot);
static uint32_t skill_effect_restore_player_health(int effect_address, uint32_t actor_slot);
static uint32_t skill_effect_restore_enemy_health(int effect_address, uint32_t enemy_slot);
static uint32_t skill_effect_apply_timed_modifier(int effect_address, int actor_address,
                                                  int enemy_address);

/**
 * 推进移动投射物，检查碰撞并更新绘制记录。
 */
uint32_t skill_effect_update_projectile(short *effect_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    uint8_t effect_term;
    int shifted_value;
    uint32_t effect_term_next;
    int effect_term_previous;
    uint32_t target_slot;

    target_slot = 0;
    if (*(char *)((int)effect_address + 0x15) != '\0') {
        *(uint8_t *)((int)effect_address + 0x15) = 0;
        effect_term = *(uint8_t *)(effect_address + 9);
        target_slot = (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x38);
        if ((uint32_t)effect_term < target_slot + 1) {
            if (target_slot == 0) {
                trap(7);
            }
            effect_address[1] =
                effect_address[4] - (uint16_t)effect_term * (short)(0x50 / target_slot);
            effect_address[2] =
                (uint16_t)effect_term *
                    (short)(0x110 / *(uint8_t *)(*(int *)(effect_address + 0xe) + 0x38)) +
                effect_address[5];
        }
        map_world_to_tile(effect_address[1], effect_address[2], &locals.tile_x, locals.tile_y);
        render_order_remove_object(*effect_address);
        target_slot = entity_descriptor_get(*(short *)(*(int *)(effect_address + 0xe) + 0x44));
        shifted_value = render_order_add_object('\x04', locals.tile_x, locals.tile_y[0],
                                                target_slot, (uint32_t)effect_address);
        effect_term_previous = *(int *)(effect_address + 0xe);
        *effect_address = (short)shifted_value;
        target_slot = 0;
        if (*(uint8_t *)(effect_term_previous + 0x38) + 1 ==
            (uint32_t)*(uint8_t *)(effect_address + 9)) {
            if ((char)effect_address[0xd] == '\x01') {
                if (*(char *)(effect_term_previous + 0xd) == '\x01') {
                    if (*(char *)(effect_term_previous + 0xf) == '\x01') {
                        target_slot = 0;
                        shifted_value = 0;
                        do {
                            shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                            if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                                ((&g_enemies_health)[shifted_value * 4] != 0)) {
                                effect_term_next =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                                if (((int)((int)effect_address[1] - effect_term_next) <
                                     (int)(short)(&g_enemies_world_x)[shifted_value * 4]) &&
                                    ((((int)(short)(&g_enemies_world_x)[shifted_value * 4] <
                                           (int)((int)effect_address[1] + effect_term_next) &&
                                       (effect_term_next = (uint32_t)*(
                                            uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                        (int)((int)effect_address[2] - effect_term_next) <
                                            (int)(short)(&g_enemies_world_y)[shifted_value * 4])) &&
                                      ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                                       (int)((int)effect_address[2] + effect_term_next))))) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            shifted_value = target_slot << 1;
                        } while (target_slot < 0x32);
                        target_slot = 0xfe;
                    } else {
                        target_slot = 0xfe;
                        if (*(char *)(effect_term_previous + 0xf) == '\x02') {
                            target_slot = 0;
                            shifted_value = 0;
                            do {
                                shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                                if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                                    ((&g_enemies_health)[shifted_value * 4] != 0)) {
                                    effect_term_next = (uint32_t)*(
                                        uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                                    if ((((int)((int)effect_address[1] - effect_term_next) <
                                          (int)(short)(&g_enemies_world_x)[shifted_value * 4]) &&
                                         (((int)(short)(&g_enemies_world_x)[shifted_value * 4] <
                                               (int)((int)effect_address[1] + effect_term_next) &&
                                           (effect_term_next = (uint32_t)*(
                                                uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                            (int)((int)effect_address[2] - effect_term_next) <
                                                (int)(short)(&g_enemies_world_y)[shifted_value *
                                                                                 4])))) &&
                                        ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                                         (int)((int)effect_address[2] + effect_term_next))) {
                                        skill_effect_apply_to_target((int)effect_address,
                                                                     (uint16_t)target_slot);
                                    }
                                }
                                target_slot = target_slot + 1 & 0xffff;
                                shifted_value = target_slot << 1;
                            } while (target_slot < 0x32);
                            target_slot = 0;
                            shifted_value = 0;
                            do {
                                shifted_value = shifted_value * 4 + target_slot * -5;
                                if (((&g_actors_id)[shifted_value * 4] != 0) &&
                                    ((&g_actors_health)[shifted_value * 4] != 0)) {
                                    effect_term_next = (uint32_t)*(
                                        uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                                    if (((int)((int)effect_address[1] - effect_term_next) <
                                         (int)(short)(&g_actors_world_x)[shifted_value * 4]) &&
                                        ((((int)(short)(&g_actors_world_x)[shifted_value * 4] <
                                               (int)((int)effect_address[1] + effect_term_next) &&
                                           (effect_term_next = (uint32_t)*(
                                                uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                            (int)((int)effect_address[2] - effect_term_next) <
                                                (int)(short)(&g_actors_world_y)[shifted_value *
                                                                                4])) &&
                                          ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                                           (int)((int)effect_address[2] + effect_term_next))))) {
                                        skill_effect_apply_to_target((int)effect_address,
                                                                     (uint16_t)target_slot);
                                    }
                                }
                                target_slot = target_slot + 1 & 0xffff;
                                shifted_value = target_slot << 6;
                            } while (target_slot < 5);
                            target_slot = 0xfe;
                        }
                    }
                } else if (*(char *)(effect_term_previous + 0xf) == '\x01') {
                    target_slot = 0;
                    shifted_value = 0;
                    do {
                        shifted_value = shifted_value * 4 + target_slot * -5;
                        if (((&g_actors_id)[shifted_value * 4] != 0) &&
                            ((&g_actors_health)[shifted_value * 4] != 0)) {
                            effect_term_next =
                                (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                            if ((((int)((int)effect_address[1] - effect_term_next) <
                                  (int)(short)(&g_actors_world_x)[shifted_value * 4]) &&
                                 (((int)(short)(&g_actors_world_x)[shifted_value * 4] <
                                       (int)((int)effect_address[1] + effect_term_next) &&
                                   (effect_term_next = (uint32_t)*(
                                        uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                    (int)((int)effect_address[2] - effect_term_next) <
                                        (int)(short)(&g_actors_world_y)[shifted_value * 4])))) &&
                                ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                                 (int)((int)effect_address[2] + effect_term_next))) {
                                skill_effect_apply_to_target((int)effect_address,
                                                             (uint16_t)target_slot);
                            }
                        }
                        target_slot = target_slot + 1 & 0xffff;
                        shifted_value = target_slot << 6;
                    } while (target_slot < 5);
                    target_slot = 0xfe;
                } else {
                    target_slot = 0xfe;
                    if (*(char *)(effect_term_previous + 0xf) == '\x04') {
                        target_slot = 0;
                        shifted_value = 0;
                        do {
                            shifted_value = shifted_value * 4 + target_slot * -5;
                            effect_term_previous =
                                (int)(short)(&g_actors_world_x)[shifted_value * 4];
                            if ((((*(short *)(*(int *)(effect_address + 0x10) + 0xae) !=
                                   effect_term_previous) ||
                                  (*(short *)(*(int *)(effect_address + 0x10) + 0xb0) !=
                                   (&g_actors_world_y)[shifted_value * 4])) &&
                                 ((&g_actors_id)[shifted_value * 4] != 0)) &&
                                ((&g_actors_health)[shifted_value * 4] != 0)) {
                                effect_term_next =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                                if ((((int)((int)effect_address[1] - effect_term_next) <
                                      effect_term_previous) &&
                                     (effect_term_previous <
                                      (int)((int)effect_address[1] + effect_term_next))) &&
                                    ((effect_term_next = (uint32_t)*(
                                          uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                      (int)((int)effect_address[2] - effect_term_next) <
                                              (int)(short)(&g_actors_world_y)[shifted_value * 4] &&
                                          ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                                           (int)((int)effect_address[2] + effect_term_next))))) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            shifted_value = target_slot << 6;
                        } while (target_slot < 5);
                        target_slot = 0xfe;
                    }
                }
            } else if (*(char *)(effect_term_previous + 0xd) == '\x01') {
                if (*(char *)(effect_term_previous + 0xf) == '\x01') {
                    target_slot = 0;
                    shifted_value = 0;
                    do {
                        shifted_value = shifted_value * 4 + target_slot * -5;
                        if (((&g_actors_id)[shifted_value * 4] != 0) &&
                            ((&g_actors_health)[shifted_value * 4] != 0)) {
                            effect_term_next =
                                (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                            if (((int)((int)effect_address[1] - effect_term_next) <
                                 (int)(short)(&g_actors_world_x)[shifted_value * 4]) &&
                                ((((int)(short)(&g_actors_world_x)[shifted_value * 4] <
                                       (int)((int)effect_address[1] + effect_term_next) &&
                                   (effect_term_next = (uint32_t)*(
                                        uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                    (int)((int)effect_address[2] - effect_term_next) <
                                        (int)(short)(&g_actors_world_y)[shifted_value * 4])) &&
                                  ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                                   (int)((int)effect_address[2] + effect_term_next))))) {
                                skill_effect_apply_to_target((int)effect_address,
                                                             (uint16_t)target_slot);
                            }
                        }
                        target_slot = target_slot + 1 & 0xffff;
                        shifted_value = target_slot << 6;
                    } while (target_slot < 5);
                    target_slot = 0xfe;
                } else {
                    target_slot = 0xfe;
                    if (*(char *)(effect_term_previous + 0xf) == '\x02') {
                        target_slot = 0;
                        shifted_value = 0;
                        do {
                            shifted_value = shifted_value * 4 + target_slot * -5;
                            if (((&g_actors_id)[shifted_value * 4] != 0) &&
                                ((&g_actors_health)[shifted_value * 4] != 0)) {
                                effect_term_next =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                                if ((((int)((int)effect_address[1] - effect_term_next) <
                                      (int)(short)(&g_actors_world_x)[shifted_value * 4]) &&
                                     (((int)(short)(&g_actors_world_x)[shifted_value * 4] <
                                           (int)((int)effect_address[1] + effect_term_next) &&
                                       (effect_term_next = (uint32_t)*(
                                            uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                        (int)((int)effect_address[2] - effect_term_next) <
                                            (int)(short)(&g_actors_world_y)[shifted_value *
                                                                            4])))) &&
                                    ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                                     (int)((int)effect_address[2] + effect_term_next))) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            shifted_value = target_slot << 6;
                        } while (target_slot < 5);
                        target_slot = 0;
                        shifted_value = 0;
                        do {
                            shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                            if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                                ((&g_enemies_health)[shifted_value * 4] != 0)) {
                                effect_term_next =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                                if (((int)((int)effect_address[1] - effect_term_next) <
                                     (int)(short)(&g_enemies_world_x)[shifted_value * 4]) &&
                                    ((((int)(short)(&g_enemies_world_x)[shifted_value * 4] <
                                           (int)((int)effect_address[1] + effect_term_next) &&
                                       (effect_term_next = (uint32_t)*(
                                            uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                        (int)((int)effect_address[2] - effect_term_next) <
                                            (int)(short)(&g_enemies_world_y)[shifted_value * 4])) &&
                                      ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                                       (int)((int)effect_address[2] + effect_term_next))))) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            shifted_value = target_slot << 1;
                        } while (target_slot < 0x32);
                        target_slot = 0xfe;
                    }
                }
            } else if (*(char *)(effect_term_previous + 0xf) == '\x01') {
                target_slot = 0;
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                    if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                        ((&g_enemies_health)[shifted_value * 4] != 0)) {
                        effect_term_next =
                            (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                        if ((((int)((int)effect_address[1] - effect_term_next) <
                              (int)(short)(&g_enemies_world_x)[shifted_value * 4]) &&
                             (((int)(short)(&g_enemies_world_x)[shifted_value * 4] <
                                   (int)((int)effect_address[1] + effect_term_next) &&
                               (effect_term_next =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                (int)((int)effect_address[2] - effect_term_next) <
                                    (int)(short)(&g_enemies_world_y)[shifted_value * 4])))) &&
                            ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                             (int)((int)effect_address[2] + effect_term_next))) {
                            skill_effect_apply_to_target((int)effect_address,
                                                         (uint16_t)target_slot);
                        }
                    }
                    target_slot = target_slot + 1 & 0xffff;
                    shifted_value = target_slot << 1;
                } while (target_slot < 0x32);
                target_slot = 0xfe;
            } else {
                target_slot = 0;
                if (*(char *)(effect_term_previous + 0xf) == '\x04') {
                    shifted_value = 0;
                    do {
                        shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                        effect_term_previous = (int)(short)(&g_enemies_world_x)[shifted_value * 4];
                        if ((((*(short *)(*(int *)(effect_address + 0x10) + 0x40) !=
                               effect_term_previous) ||
                              (*(short *)(*(int *)(effect_address + 0x10) + 0x42) !=
                               (&g_enemies_world_y)[shifted_value * 4])) &&
                             ((&g_enemies_id)[shifted_value * 4] != 0)) &&
                            ((&g_enemies_health)[shifted_value * 4] != 0)) {
                            effect_term_next =
                                (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3a);
                            if ((((int)((int)effect_address[1] - effect_term_next) <
                                  effect_term_previous) &&
                                 (effect_term_previous <
                                  (int)((int)effect_address[1] + effect_term_next))) &&
                                ((effect_term_next =
                                      (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3b),
                                  (int)((int)effect_address[2] - effect_term_next) <
                                          (int)(short)(&g_enemies_world_y)[shifted_value * 4] &&
                                      ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                                       (int)((int)effect_address[2] + effect_term_next))))) {
                                skill_effect_apply_to_target((int)effect_address,
                                                             (uint16_t)target_slot);
                            }
                        }
                        target_slot = target_slot + 1 & 0xffff;
                        shifted_value = target_slot << 1;
                    } while (target_slot < 0x32);
                    target_slot = 0xfe;
                } else {
                    target_slot = 0xfe;
                }
            }
        }
    }
    return target_slot;
}

/**
 * 按方向向量推进技能效果并处理命中。
 */
uint32_t skill_effect_update_directional(short *effect_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint8_t padding_before_x_word[24];
            uint32_t x_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y_word[28];
            uint32_t y_word;
        };
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y[3];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[14];
            short saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[12];
            short saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[10];
            short saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_first_rectangle[8];
            uint16_t first_rectangle;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[22];
            short saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[20];
            short saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[18];
            short saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_second_rectangle[16];
            uint16_t second_rectangle;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), x_word) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y_word) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 14, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), first_rectangle) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 22,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 18, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), second_rectangle) == 16, "local record offset");
    uint8_t effect_term;
    uint8_t effect_term_next;
    uint32_t target_slot;
    int remainder;
    uint32_t left_word;
    uint32_t left_word_next;
    short effect_term_previous;
    short effect_term_candidate;
    int effect_term_limit;
    uint32_t masked_value;

    if (*(char *)((int)effect_address + 0x15) == '\0') {
        return 0;
    }
    *(uint8_t *)((int)effect_address + 0x15) = 0;
    target_slot = (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x37);
    masked_value = 0x10;
    if (target_slot == 0) {
        target_slot = 8;
    } else {
        masked_value = (target_slot & 0x7f) << 1;
    }
    if (*(char *)(*(int *)(effect_address + 0xe) + 0x3c) == '\0') {
        direction_unit_vector((uint8_t)effect_address[8], &locals.x_word, &locals.y_word);
        left_word = soft_i32_to_f32((int)effect_address[4]);
        effect_term = *(uint8_t *)(effect_address + 9);
        left_word_next = soft_i32_to_f32(effect_term * masked_value);
        left_word_next = soft_f32_multiply(left_word_next, locals.y_word);
        left_word = soft_f32_add(left_word, left_word_next);
        left_word = soft_f32_to_i32(left_word);
        effect_address[1] = (short)left_word;
        left_word = soft_i32_to_f32((int)effect_address[5]);
        target_slot = soft_i32_to_f32(effect_term * target_slot);
        target_slot = soft_f32_multiply(target_slot, locals.x_word);
        target_slot = soft_f32_add(left_word, target_slot);
        target_slot = soft_f32_to_i32(target_slot);
        effect_address[2] = (short)target_slot;
        goto continue_effects_limit;
    }
    target_slot = runtime_random();
    remainder = integer_absolute((int)target_slot % 100);
    if (0x31 < remainder)
        goto continue_effects_limit;
    effect_term = *(uint8_t *)(effect_address + 8);
    target_slot = runtime_random();
    remainder = integer_absolute((int)target_slot % 5);
    remainder = effect_term / 9 + remainder;
    effect_term_limit = remainder + 6;
    remainder = remainder + 0xd;
    if (-1 < effect_term_limit) {
        remainder = effect_term_limit;
    }
    switch (effect_term_limit + (remainder >> 3) * -8 & 0xff) {
    case 0:
        effect_term_candidate =
            effect_address[2] + (uint16_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x37);
        break;
    case 1:
        remainder = *(int *)(effect_address + 0xe);
        effect_term_candidate = effect_address[2];
        effect_term_previous = effect_address[1] + (uint16_t)*(uint8_t *)(remainder + 0x37) * -2;
        goto continue_effects_previous;
    case 2:
        effect_term_candidate =
            effect_address[1] + (uint16_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x37) * -2;
        goto continue_effects_next;
    case 3:
        remainder = *(int *)(effect_address + 0xe);
        effect_term_candidate = effect_address[2];
        effect_term_previous = effect_address[1] + (uint16_t)*(uint8_t *)(remainder + 0x37) * -2;
        goto continue_effects;
    case 4:
        effect_term_candidate =
            effect_address[2] - (uint16_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x37);
        break;
    case 5:
        remainder = *(int *)(effect_address + 0xe);
        effect_term_candidate = effect_address[2];
        effect_term_previous = effect_address[1] + (uint16_t)*(uint8_t *)(remainder + 0x37) * 2;
    continue_effects:
        effect_address[1] = effect_term_previous;
        effect_term_candidate = effect_term_candidate - (uint16_t)*(uint8_t *)(remainder + 0x37);
        goto continue_effects_candidate;
    case 6:
        effect_term_candidate =
            effect_address[1] + (uint16_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x37) * 2;
    continue_effects_next:
        effect_address[1] = effect_term_candidate;
        goto continue_effects_limit;
    case 7:
        remainder = *(int *)(effect_address + 0xe);
        effect_term_candidate = effect_address[2];
        effect_term_previous = effect_address[1] + (uint16_t)*(uint8_t *)(remainder + 0x37) * 2;
    continue_effects_previous:
        effect_address[1] = effect_term_previous;
        effect_term_candidate = effect_term_candidate + (uint16_t)*(uint8_t *)(remainder + 0x37);
    continue_effects_candidate:
        effect_address[2] = effect_term_candidate;
    default:
        goto continue_effects_limit;
    }
    effect_address[2] = effect_term_candidate;
continue_effects_limit:
    map_world_to_tile(effect_address[1], effect_address[2], &locals.tile_x, locals.tile_y);
    render_order_remove_object(*effect_address);
    target_slot = entity_descriptor_get(*(short *)(*(int *)(effect_address + 0xe) + 0x44));
    remainder = render_order_add_object('\x04', locals.tile_x, locals.tile_y[0], target_slot,
                                        (uint32_t)effect_address);
    effect_term_limit = *(int *)(effect_address + 0xe);
    *effect_address = (short)remainder;
    if (masked_value == 0) {
        trap(7);
    }
    if ((uint32_t)*(uint8_t *)(effect_address + 0xc) <
        *(uint8_t *)(effect_term_limit + 0x3a) / masked_value) {
        *(uint8_t *)(effect_address + 0xc) = *(uint8_t *)(effect_address + 0xc) + 1;
    } else {
        *(uint8_t *)(effect_address + 0xc) = 0;
        if (*(char *)((int)effect_address + 0x13) != '\x03') {
            effect_term = *(uint8_t *)(effect_term_limit + 0x3b) >> 1;
            effect_term_next = *(uint8_t *)(effect_term_limit + 0x3a) >> 1;
            locals.saved_value = effect_address[2] + (uint16_t)effect_term;
            locals.saved_value_next = effect_address[1] + (uint16_t)effect_term_next;
            locals.saved_value_previous = effect_address[2] - (uint16_t)effect_term;
            locals.first_rectangle = effect_address[1] - (uint16_t)effect_term_next;
            if ((char)effect_address[0xd] == '\x01') {
                target_slot = 0;
                if (*(char *)(effect_term_limit + 0xd) == '\x01') {
                    if (*(char *)(effect_term_limit + 0xf) == '\x01') {
                        target_slot = 0;
                        remainder = 0;
                        do {
                            remainder = remainder * 0x10 + target_slot * 0x15;
                            if (((&g_enemies_id)[remainder * 4] != 0) &&
                                ((&g_enemies_health)[remainder * 4] != 0)) {
                                locals.saved_value_candidate =
                                    (&g_enemies_world_y)[remainder * 4] + 2;
                                locals.saved_value_limit = (&g_enemies_world_x)[remainder * 4] + 2;
                                locals.saved_value_part = (&g_enemies_world_y)[remainder * 4] + -2;
                                locals.second_rectangle = (&g_enemies_world_x)[remainder * 4] - 2;
                                masked_value = rectangles_have_corner_overlap(
                                    &locals.first_rectangle, &locals.second_rectangle);
                                if (masked_value != 0) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            remainder = target_slot << 1;
                        } while (target_slot < 0x32);
                    } else if (*(char *)(effect_term_limit + 0xf) == '\x02') {
                        target_slot = 0;
                        remainder = 0;
                        do {
                            remainder = remainder * 0x10 + target_slot * 0x15;
                            if (((&g_enemies_id)[remainder * 4] != 0) &&
                                ((&g_enemies_health)[remainder * 4] != 0)) {
                                locals.saved_value_candidate =
                                    (&g_enemies_world_y)[remainder * 4] + 2;
                                locals.saved_value_limit = (&g_enemies_world_x)[remainder * 4] + 2;
                                locals.saved_value_part = (&g_enemies_world_y)[remainder * 4] + -2;
                                locals.second_rectangle = (&g_enemies_world_x)[remainder * 4] - 2;
                                masked_value = rectangles_have_corner_overlap(
                                    &locals.first_rectangle, &locals.second_rectangle);
                                if (masked_value != 0) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            remainder = target_slot << 1;
                        } while (target_slot < 0x32);
                        target_slot = 0;
                        remainder = 0;
                        do {
                            remainder = remainder * 4 + target_slot * -5;
                            if (((&g_actors_id)[remainder * 4] != 0) &&
                                ((&g_actors_health)[remainder * 4] != 0)) {
                                locals.saved_value_candidate =
                                    (&g_actors_world_y)[remainder * 4] + 2;
                                locals.saved_value_limit = (&g_actors_world_x)[remainder * 4] + 2;
                                locals.saved_value_part = (&g_actors_world_y)[remainder * 4] + -2;
                                locals.second_rectangle = (&g_actors_world_x)[remainder * 4] - 2;
                                masked_value = rectangles_have_corner_overlap(
                                    &locals.first_rectangle, &locals.second_rectangle);
                                if (masked_value != 0) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            remainder = target_slot << 6;
                        } while (target_slot < 5);
                    }
                } else {
                    remainder = 0;
                    do {
                        remainder = remainder * 4 + target_slot * -5;
                        if (((&g_actors_id)[remainder * 4] != 0) &&
                            ((&g_actors_health)[remainder * 4] != 0)) {
                            locals.saved_value_candidate = (&g_actors_world_y)[remainder * 4] + 2;
                            locals.saved_value_limit = (&g_actors_world_x)[remainder * 4] + 2;
                            locals.saved_value_part = (&g_actors_world_y)[remainder * 4] + -2;
                            locals.second_rectangle = (&g_actors_world_x)[remainder * 4] - 2;
                            masked_value = rectangles_have_corner_overlap(&locals.first_rectangle,
                                                                          &locals.second_rectangle);
                            if (masked_value != 0) {
                                skill_effect_apply_to_target((int)effect_address,
                                                             (uint16_t)target_slot);
                            }
                        }
                        target_slot = target_slot + 1 & 0xffff;
                        remainder = target_slot << 6;
                    } while (target_slot < 5);
                }
            } else {
                target_slot = 0;
                if (*(char *)(effect_term_limit + 0xd) == '\x01') {
                    if (*(char *)(effect_term_limit + 0xf) == '\x01') {
                        target_slot = 0;
                        remainder = 0;
                        do {
                            remainder = remainder * 4 + target_slot * -5;
                            if (((&g_actors_id)[remainder * 4] != 0) &&
                                ((&g_actors_health)[remainder * 4] != 0)) {
                                locals.saved_value_candidate =
                                    (&g_actors_world_y)[remainder * 4] + 2;
                                locals.saved_value_limit = (&g_actors_world_x)[remainder * 4] + 2;
                                locals.saved_value_part = (&g_actors_world_y)[remainder * 4] + -2;
                                locals.second_rectangle = (&g_actors_world_x)[remainder * 4] - 2;
                                masked_value = rectangles_have_corner_overlap(
                                    &locals.first_rectangle, &locals.second_rectangle);
                                if (masked_value != 0) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            remainder = target_slot << 6;
                        } while (target_slot < 5);
                    } else if (*(char *)(effect_term_limit + 0xf) == '\x02') {
                        target_slot = 0;
                        remainder = 0;
                        do {
                            remainder = remainder * 4 + target_slot * -5;
                            if (((&g_actors_id)[remainder * 4] != 0) &&
                                ((&g_actors_health)[remainder * 4] != 0)) {
                                locals.saved_value_candidate =
                                    (&g_actors_world_y)[remainder * 4] + 2;
                                locals.saved_value_limit = (&g_actors_world_x)[remainder * 4] + 2;
                                locals.saved_value_part = (&g_actors_world_y)[remainder * 4] + -2;
                                locals.second_rectangle = (&g_actors_world_x)[remainder * 4] - 2;
                                masked_value = rectangles_have_corner_overlap(
                                    &locals.first_rectangle, &locals.second_rectangle);
                                if (masked_value != 0) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            remainder = target_slot << 6;
                        } while (target_slot < 5);
                        target_slot = 0;
                        remainder = 0;
                        do {
                            remainder = remainder * 0x10 + target_slot * 0x15;
                            if (((&g_enemies_id)[remainder * 4] != 0) &&
                                ((&g_enemies_health)[remainder * 4] != 0)) {
                                locals.saved_value_candidate =
                                    (&g_enemies_world_y)[remainder * 4] + 2;
                                locals.saved_value_limit = (&g_enemies_world_x)[remainder * 4] + 2;
                                locals.saved_value_part = (&g_enemies_world_y)[remainder * 4] + -2;
                                locals.second_rectangle = (&g_enemies_world_x)[remainder * 4] - 2;
                                masked_value = rectangles_have_corner_overlap(
                                    &locals.first_rectangle, &locals.second_rectangle);
                                if (masked_value != 0) {
                                    skill_effect_apply_to_target((int)effect_address,
                                                                 (uint16_t)target_slot);
                                }
                            }
                            target_slot = target_slot + 1 & 0xffff;
                            remainder = target_slot << 1;
                        } while (target_slot < 0x32);
                    }
                } else {
                    remainder = 0;
                    do {
                        remainder = remainder * 0x10 + target_slot * 0x15;
                        if (((&g_enemies_id)[remainder * 4] != 0) &&
                            ((&g_enemies_health)[remainder * 4] != 0)) {
                            locals.saved_value_candidate = (&g_enemies_world_y)[remainder * 4] + 2;
                            locals.saved_value_limit = (&g_enemies_world_x)[remainder * 4] + 2;
                            locals.saved_value_part = (&g_enemies_world_y)[remainder * 4] + -2;
                            locals.second_rectangle = (&g_enemies_world_x)[remainder * 4] - 2;
                            masked_value = rectangles_have_corner_overlap(&locals.first_rectangle,
                                                                          &locals.second_rectangle);
                            if (masked_value != 0) {
                                skill_effect_apply_to_target((int)effect_address,
                                                             (uint16_t)target_slot);
                            }
                        }
                        target_slot = target_slot + 1 & 0xffff;
                        remainder = target_slot << 1;
                    } while (target_slot < 0x32);
                }
            }
        }
    }
    return 0;
}

/**
 * 处理区域效果的周期触发和目标筛选。
 */
uint32_t skill_effect_update_area(int effect_address)
{
    uint32_t effect_term;
    int shifted_value;
    int effect_term_next;
    uint32_t target_slot;

    shifted_value = *(int *)(effect_address + 0x1c);
    if (*(uint8_t *)(shifted_value + 0x3d) == 0) {
        trap(7);
    }
    if ((((uint32_t)*(uint8_t *)(effect_address + 0x12) %
              (uint32_t)*(uint8_t *)(shifted_value + 0x3d) ==
          0) &&
         (*(char *)(effect_address + 0x15) != '\0')) &&
        (*(uint8_t *)(effect_address + 0x15) = 0, *(char *)(effect_address + 0x13) != '\x03')) {
        if (*(char *)(effect_address + 0x1a) == '\x01') {
            if (*(char *)(shifted_value + 0xd) == '\x01') {
                if (*(char *)(shifted_value + 0xf) == '\x01') {
                    target_slot = 0;
                    shifted_value = 0;
                    do {
                        shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                        if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                            ((&g_enemies_health)[shifted_value * 4] != 0)) {
                            effect_term =
                                (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                            if ((((int)((int)*(short *)(effect_address + 2) - effect_term) <
                                  (int)(short)(&g_enemies_world_x)[shifted_value * 4]) &&
                                 (((int)(short)(&g_enemies_world_x)[shifted_value * 4] <
                                       (int)((int)*(short *)(effect_address + 2) + effect_term) &&
                                   (effect_term = (uint32_t)*(
                                        uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                                    (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                        (int)(short)(&g_enemies_world_y)[shifted_value * 4])))) &&
                                ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                                 (int)((int)*(short *)(effect_address + 4) + effect_term))) {
                                skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                            }
                        }
                        target_slot = target_slot + 1 & 0xffff;
                        shifted_value = target_slot << 1;
                    } while (target_slot < 0x32);
                } else if (*(char *)(shifted_value + 0xf) == '\x02') {
                    target_slot = 0;
                    shifted_value = 0;
                    do {
                        shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                        if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                            ((&g_enemies_health)[shifted_value * 4] != 0)) {
                            effect_term =
                                (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                            if (((int)((int)*(short *)(effect_address + 2) - effect_term) <
                                 (int)(short)(&g_enemies_world_x)[shifted_value * 4]) &&
                                ((((int)(short)(&g_enemies_world_x)[shifted_value * 4] <
                                       (int)((int)*(short *)(effect_address + 2) + effect_term) &&
                                   (effect_term = (uint32_t)*(
                                        uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                                    (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                        (int)(short)(&g_enemies_world_y)[shifted_value * 4])) &&
                                  ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                                   (int)((int)*(short *)(effect_address + 4) + effect_term))))) {
                                skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                            }
                        }
                        target_slot = target_slot + 1 & 0xffff;
                        shifted_value = target_slot << 1;
                    } while (target_slot < 0x32);
                    target_slot = 0;
                    shifted_value = 0;
                    do {
                        shifted_value = shifted_value * 4 + target_slot * -5;
                        if (((&g_actors_id)[shifted_value * 4] != 0) &&
                            ((&g_actors_health)[shifted_value * 4] != 0)) {
                            effect_term =
                                (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                            if ((((int)((int)*(short *)(effect_address + 2) - effect_term) <
                                  (int)(short)(&g_actors_world_x)[shifted_value * 4]) &&
                                 (((int)(short)(&g_actors_world_x)[shifted_value * 4] <
                                       (int)((int)*(short *)(effect_address + 2) + effect_term) &&
                                   (effect_term = (uint32_t)*(
                                        uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                                    (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                        (int)(short)(&g_actors_world_y)[shifted_value * 4])))) &&
                                ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                                 (int)((int)*(short *)(effect_address + 4) + effect_term))) {
                                skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                            }
                        }
                        target_slot = target_slot + 1 & 0xffff;
                        shifted_value = target_slot << 6;
                    } while (target_slot < 5);
                }
            } else if (*(char *)(shifted_value + 0xf) == '\x01') {
                target_slot = 0;
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 4 + target_slot * -5;
                    if (((&g_actors_id)[shifted_value * 4] != 0) &&
                        ((&g_actors_health)[shifted_value * 4] != 0)) {
                        effect_term =
                            (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                        if (((int)((int)*(short *)(effect_address + 2) - effect_term) <
                             (int)(short)(&g_actors_world_x)[shifted_value * 4]) &&
                            ((((int)(short)(&g_actors_world_x)[shifted_value * 4] <
                                   (int)((int)*(short *)(effect_address + 2) + effect_term) &&
                               (effect_term =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                                (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                    (int)(short)(&g_actors_world_y)[shifted_value * 4])) &&
                              ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                               (int)((int)*(short *)(effect_address + 4) + effect_term))))) {
                            skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                        }
                    }
                    target_slot = target_slot + 1 & 0xffff;
                    shifted_value = target_slot << 6;
                } while (target_slot < 5);
            } else if (*(char *)(shifted_value + 0xf) == '\x04') {
                target_slot = 0;
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 4 + target_slot * -5;
                    effect_term_next = (int)(short)(&g_actors_world_x)[shifted_value * 4];
                    if (((*(short *)(*(int *)(effect_address + 0x20) + 0xae) != effect_term_next) ||
                         (*(short *)(*(int *)(effect_address + 0x20) + 0xb0) !=
                          (&g_actors_world_y)[shifted_value * 4])) &&
                        (((&g_actors_id)[shifted_value * 4] != 0 &&
                          ((&g_actors_health)[shifted_value * 4] != 0)))) {
                        effect_term =
                            (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                        if ((((int)((int)*(short *)(effect_address + 2) - effect_term) <
                              effect_term_next) &&
                             (effect_term_next <
                              (int)((int)*(short *)(effect_address + 2) + effect_term))) &&
                            ((effect_term =
                                  (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                              (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                      (int)(short)(&g_actors_world_y)[shifted_value * 4] &&
                                  ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                                   (int)((int)*(short *)(effect_address + 4) + effect_term))))) {
                            skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                        }
                    }
                    target_slot = target_slot + 1 & 0xffff;
                    shifted_value = target_slot << 6;
                } while (target_slot < 5);
            }
        } else if (*(char *)(shifted_value + 0xd) == '\x01') {
            if (*(char *)(shifted_value + 0xf) == '\x01') {
                target_slot = 0;
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 4 + target_slot * -5;
                    if (((&g_actors_id)[shifted_value * 4] != 0) &&
                        ((&g_actors_health)[shifted_value * 4] != 0)) {
                        effect_term =
                            (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                        if (((int)((int)*(short *)(effect_address + 2) - effect_term) <
                             (int)(short)(&g_actors_world_x)[shifted_value * 4]) &&
                            ((((int)(short)(&g_actors_world_x)[shifted_value * 4] <
                                   (int)((int)*(short *)(effect_address + 2) + effect_term) &&
                               (effect_term =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                                (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                    (int)(short)(&g_actors_world_y)[shifted_value * 4])) &&
                              ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                               (int)((int)*(short *)(effect_address + 4) + effect_term))))) {
                            skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                        }
                    }
                    target_slot = target_slot + 1 & 0xffff;
                    shifted_value = target_slot << 6;
                } while (target_slot < 5);
            } else if (*(char *)(shifted_value + 0xf) == '\x02') {
                target_slot = 0;
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 4 + target_slot * -5;
                    if (((&g_actors_id)[shifted_value * 4] != 0) &&
                        ((&g_actors_health)[shifted_value * 4] != 0)) {
                        effect_term =
                            (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                        if ((((int)((int)*(short *)(effect_address + 2) - effect_term) <
                              (int)(short)(&g_actors_world_x)[shifted_value * 4]) &&
                             (((int)(short)(&g_actors_world_x)[shifted_value * 4] <
                                   (int)((int)*(short *)(effect_address + 2) + effect_term) &&
                               (effect_term =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                                (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                    (int)(short)(&g_actors_world_y)[shifted_value * 4])))) &&
                            ((int)(short)(&g_actors_world_y)[shifted_value * 4] <
                             (int)((int)*(short *)(effect_address + 4) + effect_term))) {
                            skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                        }
                    }
                    target_slot = target_slot + 1 & 0xffff;
                    shifted_value = target_slot << 6;
                } while (target_slot < 5);
                target_slot = 0;
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                    if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                        ((&g_enemies_health)[shifted_value * 4] != 0)) {
                        effect_term =
                            (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                        if (((int)((int)*(short *)(effect_address + 2) - effect_term) <
                             (int)(short)(&g_enemies_world_x)[shifted_value * 4]) &&
                            ((((int)(short)(&g_enemies_world_x)[shifted_value * 4] <
                                   (int)((int)*(short *)(effect_address + 2) + effect_term) &&
                               (effect_term =
                                    (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                                (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                    (int)(short)(&g_enemies_world_y)[shifted_value * 4])) &&
                              ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                               (int)((int)*(short *)(effect_address + 4) + effect_term))))) {
                            skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                        }
                    }
                    target_slot = target_slot + 1 & 0xffff;
                    shifted_value = target_slot << 1;
                } while (target_slot < 0x32);
            }
        } else if (*(char *)(shifted_value + 0xf) == '\x01') {
            target_slot = 0;
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                    ((&g_enemies_health)[shifted_value * 4] != 0)) {
                    effect_term = (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                    if ((((int)((int)*(short *)(effect_address + 2) - effect_term) <
                          (int)(short)(&g_enemies_world_x)[shifted_value * 4]) &&
                         (((int)(short)(&g_enemies_world_x)[shifted_value * 4] <
                               (int)((int)*(short *)(effect_address + 2) + effect_term) &&
                           (effect_term =
                                (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                            (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                (int)(short)(&g_enemies_world_y)[shifted_value * 4])))) &&
                        ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                         (int)((int)*(short *)(effect_address + 4) + effect_term))) {
                        skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                    }
                }
                target_slot = target_slot + 1 & 0xffff;
                shifted_value = target_slot << 1;
            } while (target_slot < 0x32);
        } else {
            target_slot = 0;
            if (*(char *)(shifted_value + 0xf) == '\x04') {
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 0x10 + target_slot * 0x15;
                    effect_term_next = (int)(short)(&g_enemies_world_x)[shifted_value * 4];
                    if ((((*(short *)(*(int *)(effect_address + 0x20) + 0x40) !=
                           effect_term_next) ||
                          (*(short *)(*(int *)(effect_address + 0x20) + 0x42) !=
                           (&g_enemies_world_y)[shifted_value * 4])) &&
                         ((&g_enemies_id)[shifted_value * 4] != 0)) &&
                        ((&g_enemies_health)[shifted_value * 4] != 0)) {
                        effect_term =
                            (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3a);
                        if ((((int)((int)*(short *)(effect_address + 2) - effect_term) <
                              effect_term_next) &&
                             (effect_term_next <
                              (int)((int)*(short *)(effect_address + 2) + effect_term))) &&
                            ((effect_term =
                                  (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x3b),
                              (int)((int)*(short *)(effect_address + 4) - effect_term) <
                                      (int)(short)(&g_enemies_world_y)[shifted_value * 4] &&
                                  ((int)(short)(&g_enemies_world_y)[shifted_value * 4] <
                                   (int)((int)*(short *)(effect_address + 4) + effect_term))))) {
                            skill_effect_apply_to_target(effect_address, (uint16_t)target_slot);
                        }
                    }
                    target_slot = target_slot + 1 & 0xffff;
                    shifted_value = target_slot << 1;
                } while (target_slot < 0x32);
            }
        }
    }
    return 0;
}

/**
 * 将效果附着到目标位置并应用持续状态。
 */
uint32_t skill_effect_update_attached(short *effect_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    uint8_t effect_term;
    short resource_id;
    uint32_t sprite_descriptor;
    uint32_t effect_term_next;
    int effect_term_previous;
    int actor_address;
    int enemy_address;

    actor_address = 0;
    enemy_address = 0;
    if (*(char *)((int)effect_address + 0x1b) == '\x01') {
        actor_address = *(int *)(effect_address + 0x12);
    continue_effects:
        if (actor_address == 0)
            goto continue_effects_next;
        resource_id = (short)actor_record(actor_address)->sprite_id;
    } else {
        if (*(char *)((int)effect_address + 0x1b) == '\x02') {
            enemy_address = *(int *)(effect_address + 0x12);
            goto continue_effects;
        }
    continue_effects_next:
        resource_id = *(short *)(enemy_address + 0x44);
    }
    sprite_descriptor = entity_descriptor_get(resource_id);
    if (sprite_descriptor == 0) {
        return 0;
    }
    effect_term_next = entity_descriptor_get(*(short *)(*(int *)(effect_address + 0xe) + 0x44));
    if (effect_term_next == 0) {
        return 0;
    }
    effect_term = *(uint8_t *)(*(int *)(effect_address + 0xe) + 0x2d);
    if (effect_term != 2) {
        if (effect_term < 3) {
            if (effect_term == 1) {
                if (actor_address == 0) {
                    effect_address[1] = *(short *)(enemy_address + 0x40);
                    resource_id =
                        (*(short *)(enemy_address + 0x42) - *(short *)(sprite_descriptor + 2)) +
                        -0x14;
                } else {
                    effect_address[1] = (short)actor_record(actor_address)->world_x;
                    resource_id = (short)actor_record(actor_address)->world_y -
                                  *(short *)(sprite_descriptor + 2);
                }
                effect_address[2] = resource_id;
            }
            goto continue_effects_previous;
        }
        if (effect_term != 3)
            goto continue_effects_previous;
    }
    if (actor_address == 0) {
        effect_address[1] = *(short *)(enemy_address + 0x40);
        resource_id = *(short *)(enemy_address + 0x42);
    } else {
        effect_address[1] = (short)actor_record(actor_address)->world_x;
        resource_id = (short)actor_record(actor_address)->world_y;
    }
    effect_address[2] = resource_id;
continue_effects_previous:
    map_world_to_tile(effect_address[1], effect_address[2], &locals.tile_x, locals.tile_y);
    render_order_remove_object(*effect_address);
    sprite_descriptor = entity_descriptor_get(*(short *)(*(int *)(effect_address + 0xe) + 0x44));
    effect_term_previous = render_order_add_object('\x04', locals.tile_x, locals.tile_y[0],
                                                   sprite_descriptor, (uint32_t)effect_address);
    *effect_address = (short)effect_term_previous;
    if (2 < (uint8_t)(*(char *)(*(int *)(effect_address + 0xe) + 0xd) - 1U)) {
        sprite_descriptor = (uint32_t)*(uint8_t *)(*(int *)(effect_address + 0xe) + 0x3d);
        if (sprite_descriptor != 0) {
            if (sprite_descriptor == 0) {
                trap(7);
            }
            if ((uint32_t)*(uint8_t *)(effect_address + 9) % sprite_descriptor != 0) {
                return 0;
            }
        }
        if (*(char *)((int)effect_address + 0x15) == '\0') {
            return 0;
        }
        *(uint8_t *)((int)effect_address + 0x15) = 0;
    }
    sprite_descriptor = 0;
    if (*(char *)((int)effect_address + 0x13) != '\x03') {
        if (actor_address == 0) {
            actor_address = 0;
        } else {
            enemy_address = 0;
        }
        sprite_descriptor =
            skill_effect_apply_timed_modifier((int)effect_address, actor_address, enemy_address);
    }
    return sprite_descriptor;
}

/**
 * 按施法方、目标方和效果类型分派命中结果。
 */
static uint32_t skill_effect_apply_to_target(int effect_address, uint16_t target_slot)
{
    if (*(char *)(effect_address + 0x1a) == '\x01') {
        if (*(char *)(*(int *)(effect_address + 0x1c) + 0xd) == '\x01') {
            skill_effect_damage_enemy(effect_address, (uint32_t)target_slot);
        } else {
            skill_effect_heal_player(effect_address, target_slot);
        }
    } else if (*(char *)(*(int *)(effect_address + 0x1c) + 0xd) == '\x01') {
        skill_effect_damage_player(effect_address, (uint32_t)target_slot);
    } else {
        skill_effect_heal_enemy(effect_address, target_slot);
    }
    return 0;
}

/**
 * 计算敌方技能命中玩家后的伤害。
 */
static uint32_t skill_effect_damage_player(int effect_address, uint32_t actor_slot)
{
    bool effect_term;

    effect_term = *(char *)(effect_address + 0x1a) == '\x02';
    if (effect_term) {
        enemy_resolve_hit(*(uint32_t *)(effect_address + 0x20),
                          (uint32_t)(&g_actors_id + (actor_slot & 0xffff) * 0x3ec), '\x01');
    }
    return (uint32_t)effect_term;
}

/**
 * 计算玩家技能命中敌人后的伤害。
 */
static uint32_t skill_effect_damage_enemy(int effect_address, uint32_t enemy_slot)
{
    bool effect_term;

    effect_term = *(char *)(effect_address + 0x1a) == '\x01';
    if (effect_term) {
        player_resolve_hit(*(uint32_t *)(effect_address + 0x20),
                           (uint32_t)(&g_enemies_id + (enemy_slot & 0xffff) * 0xd4), '\x01');
    }
    return (uint32_t)effect_term;
}

/**
 * 对玩家应用技能中的生命恢复量。
 */
static uint32_t skill_effect_heal_player(int effect_address, uint16_t actor_slot)
{
    uint8_t effect_term;

    effect_term = *(uint8_t *)(*(int *)(effect_address + 0x1c) + 0xe);
    if (((effect_term != 0) && (3 < effect_term)) && (effect_term == 4)) {
        skill_effect_restore_player_health(effect_address, (uint32_t)actor_slot);
    }
    return 1;
}

/**
 * 对敌人应用技能中的生命恢复量。
 */
static uint32_t skill_effect_heal_enemy(int effect_address, uint16_t enemy_slot)
{
    uint8_t effect_term;

    effect_term = *(uint8_t *)(*(int *)(effect_address + 0x1c) + 0xe);
    if (((effect_term != 0) && (3 < effect_term)) && (effect_term == 4)) {
        skill_effect_restore_enemy_health(effect_address, (uint32_t)enemy_slot);
    }
    return 1;
}

/**
 * 增加玩家生命并限制到最大生命值。
 */
static uint32_t skill_effect_restore_player_health(int effect_address, uint32_t actor_slot)
{
    short effect_term;
    uint32_t masked_value;
    int effect_term_next;

    masked_value = actor_slot & 0xffff;
    effect_term_next = *(int *)(effect_address + 0x1c);
    effect_term = (&g_actors_health)[masked_value * 0x3ec] + *(short *)(effect_term_next + 0x1a);
    (&g_actors_health)[masked_value * 0x3ec] = effect_term;
    if ((uint16_t)(&g_actors_max_health)[masked_value * 0x3ec] <
        (uint16_t)(effect_term + *(short *)(effect_term_next + 0x1a))) {
        (&g_actors_health)[masked_value * 0x3ec] = (&g_actors_max_health)[masked_value * 0x3ec];
    }
    return 1;
}

/**
 * 增加敌人生命并限制到最大生命值。
 */
static uint32_t skill_effect_restore_enemy_health(int effect_address, uint32_t enemy_slot)
{
    uint16_t masked_value;
    uint16_t effect_term;
    uint16_t *masked_value_next;

    masked_value_next = &g_enemies_health + (enemy_slot & 0xffff) * 0xd4;
    masked_value = *(uint16_t *)(&g_enemies_max_health + (enemy_slot & 0xffff) * 0x1a8);
    effect_term = *masked_value_next + *(short *)(*(int *)(effect_address + 0x1c) + 0x1a);
    *masked_value_next = effect_term;
    if (masked_value < effect_term) {
        *masked_value_next = masked_value;
    }
    return 1;
}

/**
 * 在效果开始和结束时增减目标属性，处理中途伤害。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t skill_effect_apply_timed_modifier(int effect_address, int actor_address,
                                                  int enemy_address)
{
    short effect_term;
    uint16_t effect_term_next;
    int effect_term_previous;

    if (actor_address == 0) {
        effect_term_previous = *(int *)(effect_address + 0x1c);
        if (*(char *)(effect_term_previous + 0xd) != '\x01') {
            switch (*(uint8_t *)(effect_term_previous + 0xe)) {
            default:
                return 0;
            case 1:
                goto continue_effects;
            case 2:
                if (*(char *)(effect_address + 0x16) == '\0') {
                    *(uint8_t *)(effect_address + 0x16) = 1;
                    *(short *)(enemy_address + 0x16) =
                        *(short *)(enemy_address + 0x16) + *(short *)(effect_term_previous + 0x1a);
                }
                if ((int)(*(uint8_t *)(effect_term_previous + 0x38) - 1) <=
                    (int)(uint32_t)*(uint8_t *)(effect_address + 0x12)) {
                    if (*(char *)(effect_address + 0x16) == '\x01') {
                        *(uint8_t *)(effect_address + 0x16) = 0;
                        *(short *)(enemy_address + 0x16) = *(short *)(enemy_address + 0x16) -
                                                           *(short *)(effect_term_previous + 0x1a);
                        return 0;
                    }
                    return 0;
                }
                return 0;
            case 4:
                effect_term_next =
                    *(short *)(enemy_address + 0x18) + *(short *)(effect_term_previous + 0x1a);
                *(uint16_t *)(enemy_address + 0x18) = effect_term_next;
                if (effect_term_next <= *(uint16_t *)(enemy_address + 0x20)) {
                    return 0;
                }
                *(uint16_t *)(enemy_address + 0x18) = *(uint16_t *)(enemy_address + 0x20);
                return 0xfe;
            case 5:
                *(short *)(enemy_address + 0x1a) =
                    *(short *)(enemy_address + 0x1a) + *(short *)(effect_term_previous + 0x1a);
                return 0;
            case 6:
                *(short *)(enemy_address + 0x1c) =
                    *(short *)(enemy_address + 0x1c) + *(short *)(effect_term_previous + 0x1a);
                return 0;
            }
        }
        enemy_apply_damage(*(uint32_t *)(effect_address + 0x20), enemy_address,
                           *(short *)(effect_term_previous + 0x1a), 100);
        effect_term = *(short *)(enemy_address + 0x18);
    } else {
        effect_term_previous = *(int *)(effect_address + 0x1c);
        if (*(char *)(effect_term_previous + 0xd) != '\x01') {
            switch (*(uint8_t *)(effect_term_previous + 0xe)) {
            default:
                return 0;
            case 1:
                if (*(char *)(effect_address + 0x16) == '\0') {
                    *(uint8_t *)(effect_address + 0x16) = 1;
                    actor_record(actor_address)->defense =
                        (short)actor_record(actor_address)->defense +
                        *(short *)(effect_term_previous + 0x1a);
                }
                if ((int)(*(uint8_t *)(effect_term_previous + 0x38) - 1) <=
                    (int)(uint32_t)*(uint8_t *)(effect_address + 0x12)) {
                    if (*(char *)(effect_address + 0x16) != '\x01') {
                        return 0;
                    }
                    *(uint8_t *)(effect_address + 0x16) = 0;
                    actor_record(actor_address)->defense =
                        (short)actor_record(actor_address)->defense -
                        *(short *)(effect_term_previous + 0x1a);
                    return 0;
                }
                return 0;
            case 2:
                goto continue_effects_next;
            case 4:
                effect_term_next = (short)actor_record(actor_address)->health +
                                   *(short *)(effect_term_previous + 0x1a);
                actor_record(actor_address)->health = effect_term_next;
                if (effect_term_next <= actor_record(actor_address)->max_health) {
                    return 0;
                }
                actor_record(actor_address)->health = actor_record(actor_address)->max_health;
                return 0xfe;
            case 5:
                effect_term_next = (short)actor_record(actor_address)->spirit +
                                   *(short *)(effect_term_previous + 0x1a);
                actor_record(actor_address)->spirit = effect_term_next;
                if (effect_term_next <= actor_record(actor_address)->max_spirit) {
                    return 0;
                }
                actor_record(actor_address)->spirit = actor_record(actor_address)->max_spirit;
                return 0xfe;
            case 6:
                effect_term_next = (short)actor_record(actor_address)->skill +
                                   *(short *)(effect_term_previous + 0x1a);
                actor_record(actor_address)->skill = effect_term_next;
                if (effect_term_next <= actor_record(actor_address)->max_skill) {
                    return 0;
                }
                actor_record(actor_address)->skill = actor_record(actor_address)->max_skill;
                return 0xfe;
            }
        }
        player_apply_damage(*(uint32_t *)(effect_address + 0x20), actor_address,
                            *(short *)(effect_term_previous + 0x1a), 100);
        effect_term = (short)actor_record(actor_address)->health;
    }
    if (effect_term != 0) {
        return 0;
    }
    return 0xfe;
continue_effects:
    if (*(char *)(effect_address + 0x16) == '\0') {
        *(uint8_t *)(effect_address + 0x16) = 1;
        *(short *)(enemy_address + 0x14) =
            *(short *)(enemy_address + 0x14) + *(short *)(effect_term_previous + 0x1a);
    }
    if ((int)(*(uint8_t *)(effect_term_previous + 0x38) - 1) <=
        (int)(uint32_t)*(uint8_t *)(effect_address + 0x12)) {
        if (*(char *)(effect_address + 0x16) == '\x01') {
            *(uint8_t *)(effect_address + 0x16) = 0;
            *(short *)(enemy_address + 0x14) =
                *(short *)(enemy_address + 0x14) - *(short *)(effect_term_previous + 0x1a);
            return 0;
        }
        return 0;
    }
    return 0;
continue_effects_next:
    if (*(char *)(effect_address + 0x16) == '\0') {
        *(uint8_t *)(effect_address + 0x16) = 1;
        actor_record(actor_address)->evasion_rating =
            (short)actor_record(actor_address)->evasion_rating +
            *(short *)(effect_term_previous + 0x1a);
    }
    if ((int)(*(uint8_t *)(effect_term_previous + 0x38) - 1) <=
        (int)(uint32_t)*(uint8_t *)(effect_address + 0x12)) {
        if (*(char *)(effect_address + 0x16) == '\x01') {
            *(uint8_t *)(effect_address + 0x16) = 0;
            actor_record(actor_address)->evasion_rating =
                (short)actor_record(actor_address)->evasion_rating -
                *(short *)(effect_term_previous + 0x1a);
            return 0;
        }
        return 0;
    }
    return 0;
}
