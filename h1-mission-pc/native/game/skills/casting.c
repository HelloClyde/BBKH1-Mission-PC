/** @file casting.c
 * skills/casting：按职责组织的原生 C 实现。
 */
#include "game/skills/casting.h"
#include "compat/data_layout.h"
#include "runtime/float32.h"
#include "runtime/strings.h"
#include "game/skills/effects.h"
#include "game/world/geometry.h"
#include "game/world/map_loading.h"
#include "game/world/npcs.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"

static uint32_t skill_effect_spawn(short x, short y, int skill_address, uint8_t direction,
                                   uint32_t reserved, uint8_t caster_kind, uint8_t target_kind,
                                   int caster_address, uint32_t target_address);
static uint32_t skill_effect_update(int effect_address);
static uint32_t skill_relocate_caster(int caster_address, short x, short y);
static uint32_t skill_capture_repeated_cast_origin(int skill_address, uint16_t x, uint16_t y,
                                                   uint8_t direction);
static uint32_t skill_emit_spread_positions(int skill_address, short x, short y, uint32_t direction,
                                            uint8_t caster_kind, uint32_t caster_address);
static uint32_t skill_emit_projectile_fan(int skill_address, short x, short y, uint32_t direction,
                                          uint8_t caster_kind, uint32_t caster_address);
static uint32_t skill_emit_spread_alias(uint32_t skill_address, short x, short y, uint8_t direction,
                                        uint8_t caster_kind, uint32_t caster_address);
static uint32_t skill_apply_to_targets(int skill_address, short x, short y, uint8_t direction,
                                       char caster_kind, int caster_address);
static uint32_t skill_emit_positions_on_ray(short x, short y, int skill_address, uint32_t direction,
                                            uint8_t caster_kind, uint32_t caster_address);
static uint32_t skill_target_in_sector(uint32_t direction, uint32_t ray_count, uint32_t angle_step,
                                       uint32_t range, short source_x, short source_y,
                                       short target_x, short target_y);

/**
 * 根据技能效果类型生成特效、投射物或范围作用。
 */
uint32_t skill_cast(int skill_address, short x, short y, uint8_t direction, int caster_address)
{
    uint8_t casting_term;
    uint32_t casting_result;
    char casting_term_next;
    int effect_position;
    int effect_position_next;
    uint8_t caster_kind;

    if (skill_address == 0) {
        return 0;
    }
    effect_position_next = 0;
    if (*(char *)(caster_address + 2) == '\x01') {
        caster_kind = '\x01';
        effect_position = caster_address;
    } else {
        effect_position = 0;
        if (*(char *)(caster_address + 2) == '\x02') {
            caster_kind = '\x02';
            effect_position_next = caster_address;
        }
    }
    if (*(char *)(skill_address + 0x20) != '\0') {
        casting_result = skill_relocate_caster(skill_address, x, y);
        return casting_result;
    }
    skill_capture_repeated_cast_origin(skill_address, x, y, direction);
    casting_term = *(uint8_t *)(skill_address + 0x2c);
    if (casting_term == 2) {
        skill_emit_projectile_fan(skill_address, x, y, (uint32_t)direction, caster_kind,
                                  caster_address);
        casting_term_next = *(char *)(skill_address + 4);
    } else if (casting_term < 3) {
        if (casting_term != 1) {
            return 0;
        }
        skill_emit_spread_positions(skill_address, x, y, (uint32_t)direction, caster_kind,
                                    caster_address);
        casting_term_next = *(char *)(skill_address + 4);
    } else if (casting_term == 3) {
        skill_emit_spread_alias(skill_address, x, y, direction, caster_kind, caster_address);
        casting_term_next = *(char *)(skill_address + 4);
    } else {
        if (casting_term != 4) {
            return 0;
        }
        skill_apply_to_targets(skill_address, x, y, direction, caster_kind, caster_address);
        casting_term_next = *(char *)(skill_address + 4);
    }
    if (casting_term_next == '\0') {
        if (effect_position == 0) {
            if (*(char *)(skill_address + 0xc) == '\x01') {
                *(short *)(effect_position_next + 0x1a) =
                    *(short *)(effect_position_next + 0x1a) - *(short *)(skill_address + 0x18);
            } else {
                if (*(char *)(skill_address + 0xc) != '\x02')
                    goto continue_casting;
                *(short *)(effect_position_next + 0x1c) =
                    *(short *)(effect_position_next + 0x1c) - *(short *)(skill_address + 0x18);
            }
        } else if (*(char *)(skill_address + 0xc) == '\x01') {
            *(short *)(effect_position + 0x5c) =
                *(short *)(effect_position + 0x5c) - *(short *)(skill_address + 0x18);
        } else {
            if (*(char *)(skill_address + 0xc) != '\x02')
                goto continue_casting;
            *(short *)(effect_position + 0x5e) =
                *(short *)(effect_position + 0x5e) - *(short *)(skill_address + 0x18);
        }
        casting_term_next = *(char *)(skill_address + 4);
    }
continue_casting:
    *(uint8_t *)(skill_address + 4) = casting_term_next + 1U;
    *(uint8_t *)(skill_address + 5) = 0;
    if (*(char *)(skill_address + 0x2e) == '\0') {
        *(uint8_t *)(skill_address + 6) = 0;
    } else {
        if ((uint8_t)(casting_term_next + 1U) < *(uint8_t *)(skill_address + 0x2f)) {
            return 1;
        }
        *(uint8_t *)(skill_address + 6) = 0;
    }
    *(uint8_t *)(skill_address + 4) = 0;
    return 1;
}

/**
 * 分配技能效果实例，绑定施法者、目标和绘制对象。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
static uint32_t skill_effect_spawn(short x, short y, int skill_address, uint8_t direction,
                                   uint32_t reserved, uint8_t caster_kind, uint8_t target_kind,
                                   int caster_address, uint32_t target_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte[16];
            uint8_t *saved_byte;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[12];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_pointer[20];
            uint8_t *saved_pointer;
        };
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_object_data[24];
            uint16_t *object_data;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_pointer) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), object_data) == 24, "local record offset");
    uint8_t casting_term;
    int shifted_value;
    int casting_term_next;
    uint32_t random_value;
    uint8_t effect_position;
    uint32_t sprite_descriptor;

    if ((skill_address != 0) && (sprite_descriptor = 0, caster_address != 0)) {
        shifted_value = 0;
        do {
            if ((&g_skills_casting_state_next)[(shifted_value + sprite_descriptor) * 2] == 0) {
                if (299 < sprite_descriptor) {
                    return 0;
                }
                locals.saved_value = sprite_descriptor * 4;
                casting_term_next = sprite_descriptor * 0x28;
                locals.saved_byte = &g_skills_casting_state + casting_term_next;
                locals.saved_value_next = casting_term_next;
                bytes_fill(locals.saved_byte, '\0', 0x28);
                *(short *)(&g_skills_casting_state_limit + casting_term_next) = x;
                *(short *)(&g_skills_casting_state_part + casting_term_next) = y;
                *(short *)(locals.saved_byte + 2) = x;
                *(short *)(locals.saved_byte + 4) = y;
                *(short *)(&g_skills_casting_state_saved + casting_term_next) = x;
                *(short *)(&g_skills_casting_state_scaled + casting_term_next) = y;
                (&g_skills_casting_state_converted)[casting_term_next] = direction;
                random_value = runtime_random();
                shifted_value = locals.saved_value_next;
                casting_term = *(uint8_t *)(skill_address + 0x40);
                locals.saved_pointer = &g_skills_casting_state_8 + locals.saved_value_next;
                if (casting_term == 0) {
                    trap(7);
                }
                (&g_skills_casting_state_2)[casting_term_next] = 0;
                (&g_skills_casting_state_4)[casting_term_next] = 0;
                (&g_skills_casting_state_10)[locals.saved_value_next] = target_kind;
                (&g_skills_casting_state_3)[casting_term_next] = 1;
                (&g_skills_casting_state_9)[locals.saved_value_next] = caster_kind;
                (&g_skills_casting_state_6)[casting_term_next] = 0;
                *(int *)((int)&g_skills_casting_state_next + locals.saved_value_next) =
                    skill_address;
                *(int *)(locals.saved_byte + 0x20) = caster_address;
                *(uint32_t *)(&g_skills_casting_state_12 + locals.saved_value_next) =
                    target_address;
                *locals.saved_pointer = 0;
                (&g_skills_casting_state_remaining)[casting_term_next] =
                    (char)((int)random_value % (int)(uint32_t)casting_term);
                casting_term = *(uint8_t *)(skill_address + 0x2c);
                if (casting_term == 1) {
                    *(short *)(locals.saved_byte + 2) = x + 0x50;
                    *(short *)(locals.saved_byte + 4) = y + -0x110;
                    *(short *)(&g_skills_casting_state_limit + casting_term_next) = x + 0x50;
                    *(short *)(&g_skills_casting_state_saved + casting_term_next) = x;
                    *(short *)(&g_skills_casting_state_part + casting_term_next) = y + -0x110;
                    *(short *)(&g_skills_casting_state_scaled + casting_term_next) = y;
                    random_value = runtime_random();
                    shifted_value =
                        (*(uint8_t *)(*(int *)((int)&g_skills_casting_state_next + shifted_value) +
                                      0x30) >>
                         1) +
                        1;
                    if (shifted_value == 0) {
                        trap(7);
                    }
                    (&g_skills_casting_state_7)[casting_term_next] =
                        (char)((int)random_value % shifted_value);
                } else if ((casting_term != 0) && (casting_term < 5)) {
                    if (*(char *)(skill_address + 0x2d) == '\x03') {
                        effect_position = 1;
                    } else {
                        effect_position = 2;
                    }
                    (&g_skills_casting_state_candidate)[(locals.saved_value + sprite_descriptor) *
                                                        8] = effect_position;
                }
                map_world_to_tile(x, y, &locals.tile_x, &locals.tile_y);
                shifted_value = locals.saved_value + sprite_descriptor;
                sprite_descriptor = entity_descriptor_get(
                    *(short *)((&g_skills_casting_state_next)[shifted_value * 2] + 0x44));
                if (sprite_descriptor == 0) {
                    return 0;
                }
                locals.object_data = (uint16_t *)(&g_skills_casting_state + shifted_value * 8);
                shifted_value =
                    render_order_add_object('\x04', locals.tile_x, locals.tile_y, sprite_descriptor,
                                            (uint32_t)locals.object_data);
                *locals.object_data = (short)shifted_value;
                skill_effect_update((int)locals.object_data);
                return 1;
            }
            sprite_descriptor = sprite_descriptor + 1 & 0xffff;
            shifted_value = sprite_descriptor << 2;
        } while (sprite_descriptor < 300);
    }
    return 0;
}

/**
 * 遍历活动技能效果，更新寿命并回收结束的实例。
 */
uint32_t skill_effects_update(void)
{
    char casting_flag;
    uint32_t casting_term;
    uint8_t casting_flag_next;
    int casting_term_next;
    short object_index;
    uint32_t effect_value;
    int casting_term_previous;
    uint8_t *effect_value_next;
    uint32_t casting_index;

    casting_index = 0;
    do {
        casting_term_next = casting_index * 0x28;
        effect_value_next = &g_skills_casting_state_previous + casting_term_next;
        if (((short *)(&g_skills_casting_state_next)[casting_index * 10] != (short *)0x0) &&
            (*(short *)(&g_skills_casting_state_next)[casting_index * 10] != 0)) {
            if ((*(int *)(&g_skills_casting_state_11 + casting_term_next) == 0) ||
                (((&g_skills_casting_state_9)[casting_term_next] == '\0' ||
                  (*(short *)(&g_skills_casting_state_11 + casting_term_next) != 0)))) {
                casting_term_next = casting_index * 0x28;
                effect_value_next = &g_skills_casting_state_previous + casting_term_next;
                if ((*(int *)(&g_skills_casting_state_12 + casting_term_next) == 0) ||
                    (((&g_skills_casting_state_10)[casting_term_next] == '\0' ||
                      (*(short *)(&g_skills_casting_state_12 + casting_term_next) != 0)))) {
                    casting_term_next = casting_index * 0x28;
                    casting_flag = (&g_skills_casting_state_remaining)[casting_term_next];
                    casting_term_previous = (&g_skills_casting_state_next)[casting_index * 10];
                    (&g_skills_casting_state_remaining)[casting_term_next] = casting_flag + 1U;
                    if (*(uint8_t *)(casting_term_previous + 0x39) <=
                        (uint8_t)(casting_flag + 1U)) {
                        casting_flag = (&g_skills_casting_state_2)[casting_term_next];
                        (&g_skills_casting_state_5)[casting_term_next] = 1;
                        casting_flag_next = casting_flag + 1;
                        (&g_skills_casting_state_2)[casting_term_next] = casting_flag_next;
                        (&g_skills_casting_state_remaining)[casting_term_next] = 0;
                        casting_term = (uint32_t)*(uint8_t *)(casting_term_previous + 0x41);
                        if (casting_flag_next < casting_term) {
                            (&g_skills_casting_state_4)[casting_term_next] = casting_flag;
                            casting_term = (uint32_t)*(uint8_t *)(casting_term_previous + 0x41);
                        }
                        effect_value =
                            (uint32_t)(uint8_t)(&g_skills_casting_state_2)[casting_term_next];
                        if ((casting_term <= effect_value) &&
                            (effect_value < *(uint8_t *)(casting_term_previous + 0x38))) {
                            (&g_skills_casting_state_3)[casting_term_next] = 2;
                            if (*(uint8_t *)(casting_term_previous + 0x42) == 0) {
                                trap(7);
                            }
                            (&g_skills_casting_state_4)[casting_term_next] =
                                *(uint8_t *)(casting_term_previous + 0x41) +
                                (char)((int)(effect_value -
                                             *(uint8_t *)(casting_term_previous + 0x41)) %
                                       (int)(uint32_t)*(uint8_t *)(casting_term_previous + 0x42));
                        }
                        casting_term_previous = casting_index * 0x28;
                        effect_value_next =
                            &g_skills_casting_state_previous + casting_term_previous;
                        casting_term_next = (&g_skills_casting_state_next)[casting_index * 10];
                        casting_flag_next = (&g_skills_casting_state_2)[casting_term_previous];
                        if ((uint32_t)*(uint8_t *)(casting_term_next + 0x38) <=
                            (uint32_t)casting_flag_next) {
                            (&g_skills_casting_state_3)[casting_term_previous] = 3;
                            (&g_skills_casting_state_4)[casting_term_previous] =
                                (casting_flag_next + *(char *)(casting_term_next + 0x41) +
                                 *(char *)(casting_term_next + 0x42)) -
                                *(char *)(casting_term_next + 0x38);
                        }
                        if (((uint32_t)*(uint8_t *)(casting_term_next + 0x38) +
                                 (uint32_t)*(uint8_t *)(casting_term_next + 0x43) <=
                             (uint32_t)casting_flag_next) &&
                            (casting_term_next != 0)) {
                            object_index =
                                *(short *)(&g_skills_casting_state + casting_term_previous);
                            goto continue_casting;
                        }
                    }
                    casting_term_next = casting_index * 0x28;
                    casting_term =
                        skill_effect_update((int)(&g_skills_casting_state + casting_term_next));
                    if (casting_term != 0) {
                        if (casting_term == 0xfe) {
                            effect_value_next =
                                &g_skills_casting_state_previous + casting_term_next;
                            if ((&g_skills_casting_state_next)[casting_index * 10] != 0) {
                                object_index =
                                    *(short *)(&g_skills_casting_state + casting_term_next);
                                goto continue_casting;
                            }
                        } else if (casting_term == 0xfd) {
                            (&g_skills_casting_state_2)[casting_term_next] =
                                *(uint8_t *)((&g_skills_casting_state_next)[casting_index * 10] +
                                             0x38);
                        }
                    }
                    goto continue_casting_next;
                }
                object_index = *(short *)(&g_skills_casting_state + casting_term_next);
            } else {
                object_index = *(short *)(&g_skills_casting_state + casting_term_next);
            }
        continue_casting:
            render_order_remove_object(object_index);
            *(uint32_t *)(effect_value_next + 0x18) = 0;
        }
    continue_casting_next:
        casting_index = casting_index + 1 & 0xffff;
        if (299 < casting_index) {
            return 1;
        }
    } while (true);
}

/**
 * 按效果运动类型分派技能实例的逐帧处理。
 */
static uint32_t skill_effect_update(int effect_address)
{
    uint8_t casting_term;
    uint32_t casting_term_next;

    casting_term = *(uint8_t *)(*(int *)(effect_address + 0x1c) + 0x2c);
    casting_term_next = 0;
    if (casting_term == 2) {
        casting_term_next = skill_effect_update_directional((short *)effect_address);
    } else if (casting_term < 3) {
        if (casting_term == 1) {
            skill_effect_update_projectile((short *)effect_address);
            casting_term_next = 0;
        }
    } else if (casting_term == 3) {
        skill_effect_update_area(effect_address);
        casting_term_next = 0;
    } else {
        casting_term_next = 0;
        if (casting_term == 4) {
            casting_term_next = skill_effect_update_attached((short *)effect_address);
        }
    }
    return casting_term_next;
}

/**
 * 寻找目标周围的可通行位置并移动施法实体。
 */
static uint32_t skill_relocate_caster(int caster_address, short x, short y)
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
    bool condition_met;
    short *casting_term;
    int casting_term_next;
    uint32_t casting_index;
    short tile_column;
    int casting_term_previous;
    short tile_row;
    int casting_term_candidate;

    map_world_to_tile(x, y, &locals.tile_x, locals.tile_y);
    condition_met = false;
    casting_index = 0;
    do {
        tile_row = (short)casting_term_candidate;
        tile_column = (short)casting_term_previous;
        if (condition_met)
            goto continue_casting;
        casting_term_candidate = (int)((locals.tile_y[0] - casting_index) * 0x10000) >> 0x10;
        if (casting_term_candidate < (int)((int)(short)locals.tile_y[0] + casting_index)) {
            casting_term_next = casting_term_candidate * (uint32_t)FIELD2(g_map_dimensions_word, 2);
            do {
                if (condition_met)
                    break;
                casting_term_previous = (int)((locals.tile_x - casting_index) * 0x10000) >> 0x10;
                if (casting_term_previous < (int)((int)(short)locals.tile_x + casting_index)) {
                    casting_term =
                        (short *)((casting_term_next + casting_term_previous) * 4 + g_map_tiles);
                    do {
                        if (((-1 < *casting_term) && (-1 < casting_term[1])) &&
                            ((casting_term[1] & 0x2000U) == 0)) {
                            condition_met = true;
                            break;
                        }
                        casting_term_previous = (casting_term_previous + 1) * 0x10000 >> 0x10;
                        casting_term = casting_term + 2;
                    } while (casting_term_previous <
                             (int)((int)(short)locals.tile_x + casting_index));
                }
                casting_term_candidate = (casting_term_candidate + 1) * 0x10000 >> 0x10;
                casting_term_next = casting_term_next + (uint32_t)FIELD2(g_map_dimensions_word, 2);
            } while (casting_term_candidate < (int)((int)(short)locals.tile_y[0] + casting_index));
        }
        tile_row = (short)casting_term_candidate;
        tile_column = (short)casting_term_previous;
        casting_index = casting_index + 1 & 0xff;
    } while (casting_index < 5);
    casting_index = 0;
    if (condition_met) {
    continue_casting:
        npc_choose_spawn_position(caster_address, tile_column, tile_row);
        *(uint8_t *)(caster_address + 6) = 0;
        casting_index = 1;
    }
    return casting_index;
}

/**
 * 记录持续施法所需的初始位置和方向。
 */
static uint32_t skill_capture_repeated_cast_origin(int skill_address, uint16_t x, uint16_t y,
                                                   uint8_t direction)
{
    uint32_t casting_term;

    casting_term = 0;
    if (((*(char *)(skill_address + 0x2e) != '\0') &&
         (casting_term = 3, *(char *)(skill_address + 4) == '\0')) &&
        (*(char *)(skill_address + 0x31) == '\x03')) {
        *(uint8_t *)(skill_address + 7) = direction;
        *(uint16_t *)(skill_address + 8) = x;
        *(uint16_t *)(skill_address + 10) = y;
        return 3;
    }
    return casting_term;
}

/**
 * 按方向间隔生成一组扩散技能位置。
 */
static uint32_t skill_emit_spread_positions(int skill_address, short x, short y, uint32_t direction,
                                            uint8_t caster_kind, uint32_t caster_address)
{
    uint32_t casting_term;
    uint32_t masked_value;
    uint32_t direction_next;
    uint32_t effect_value;

    direction_next = direction & 0xff;
    if ((*(char *)(skill_address + 0x2e) != '\0') && (*(char *)(skill_address + 0x31) == '\x03')) {
        x = *(short *)(skill_address + 8);
        y = *(short *)(skill_address + 10);
        direction_next = (uint32_t)*(uint8_t *)(skill_address + 7);
    }
    casting_term = (uint32_t)*(uint8_t *)(skill_address + 0x36);
    if (0x48 < casting_term) {
        *(uint8_t *)(skill_address + 0x36) = 0x48;
        casting_term = 0x48;
    }
    if (casting_term == 0) {
        *(uint8_t *)(skill_address + 0x36) = 2;
        casting_term = 2;
    }
    effect_value = 0x48 / casting_term;
    if (casting_term == 0) {
        trap(7);
    }
    if (effect_value < *(uint8_t *)(skill_address + 0x32)) {
        *(char *)(skill_address + 0x32) = (char)effect_value;
    }
    skill_emit_positions_on_ray(x, y, skill_address, direction_next, caster_kind, caster_address);
    casting_term = (uint32_t)*(uint8_t *)(skill_address + 0x32);
    masked_value = 0;
    if (0 < (int)(casting_term - 1) >> 1) {
        do {
            casting_term = masked_value + 1;
            skill_emit_positions_on_ray(
                x, y, skill_address,
                (casting_term * *(uint8_t *)(skill_address + 0x36) + direction_next) % 0x48,
                caster_kind, caster_address);
            masked_value = casting_term & 0xff;
            skill_emit_positions_on_ray(
                x, y, skill_address,
                (int)((direction_next - casting_term * *(uint8_t *)(skill_address + 0x36)) + 0x48) %
                        0x48 &
                    0xff,
                caster_kind, caster_address);
            casting_term = (uint32_t)*(uint8_t *)(skill_address + 0x32);
        } while ((int)masked_value < (int)(casting_term - 1) >> 1);
    }
    if (effect_value <= casting_term) {
        skill_emit_positions_on_ray(
            x, y, skill_address,
            ((effect_value >> 1) * (uint32_t)*(uint8_t *)(skill_address + 0x36) + direction_next) %
                0x48,
            caster_kind, caster_address);
    }
    return 0;
}

/**
 * 按方向间隔生成扇形投射物。
 */
static uint32_t skill_emit_projectile_fan(int skill_address, short x, short y, uint32_t direction,
                                          uint8_t caster_kind, uint32_t caster_address)
{
    uint32_t casting_term;
    int casting_term_next;
    uint32_t masked_value;
    uint32_t effect_value;
    uint32_t direction_next;
    uint32_t effect_value_next;

    direction_next = direction & 0xff;
    if ((*(char *)(skill_address + 0x2e) != '\0') && (*(char *)(skill_address + 0x31) == '\x03')) {
        x = *(short *)(skill_address + 8);
        y = *(short *)(skill_address + 10);
        direction_next = (uint32_t)*(uint8_t *)(skill_address + 7);
    }
    casting_term = (uint32_t)*(uint8_t *)(skill_address + 0x36);
    if (0x48 < casting_term) {
        *(uint8_t *)(skill_address + 0x36) = 0x48;
        casting_term = 0x48;
    }
    if (casting_term == 0) {
        *(uint8_t *)(skill_address + 0x36) = 2;
        casting_term = 2;
    }
    effect_value_next = 0x48 / casting_term;
    if (casting_term == 0) {
        trap(7);
    }
    if (effect_value_next < *(uint8_t *)(skill_address + 0x32)) {
        *(char *)(skill_address + 0x32) = (char)effect_value_next;
    }
    skill_effect_spawn(x, y, skill_address, (uint8_t)direction_next, 0, caster_kind, '\0',
                       caster_address, 0);
    casting_term = (uint32_t)*(uint8_t *)(skill_address + 0x32);
    masked_value = 0;
    if (0 < (int)(casting_term - 1) >> 1) {
        do {
            effect_value = masked_value + 1;
            casting_term = effect_value * *(uint8_t *)(skill_address + 0x36) + direction_next;
            skill_effect_spawn(x, y, skill_address,
                               (char)casting_term + (char)(casting_term / 0x48) * -0x48, 0,
                               caster_kind, '\0', caster_address, 0);
            masked_value = effect_value & 0xff;
            casting_term_next =
                (direction_next - effect_value * *(uint8_t *)(skill_address + 0x36)) + 0x48;
            skill_effect_spawn(x, y, skill_address,
                               (char)casting_term_next + (char)(casting_term_next / 0x48) * -0x48,
                               0, caster_kind, '\0', caster_address, 0);
            casting_term = (uint32_t)*(uint8_t *)(skill_address + 0x32);
        } while ((int)masked_value < (int)(casting_term - 1) >> 1);
    }
    if (effect_value_next <= casting_term) {
        direction_next = (effect_value_next >> 1) * (uint32_t)*(uint8_t *)(skill_address + 0x36) +
                         direction_next;
        skill_effect_spawn(x, y, skill_address,
                           (char)direction_next + (char)(direction_next / 0x48) * -0x48, 0,
                           caster_kind, '\0', caster_address, 0);
    }
    return 0;
}

/**
 * 按原技能入口转发到扩散位置生成逻辑。
 */
static uint32_t skill_emit_spread_alias(uint32_t skill_address, short x, short y, uint8_t direction,
                                        uint8_t caster_kind, uint32_t caster_address)
{
    uint32_t casting_result;

    casting_result = skill_emit_spread_positions(skill_address, x, y, (uint32_t)direction,
                                                 caster_kind, caster_address);
    return casting_result;
}

/**
 * 筛选技能范围内的玩家或敌人并生成作用实例。
 */
static uint32_t skill_apply_to_targets(int skill_address, short x, short y, uint8_t direction,
                                       char caster_kind, int caster_address)
{
    uint8_t casting_term;
    uint32_t direction_next;
    uint32_t casting_term_next;
    short x_next;
    int shifted_value;
    short y_next;
    uint32_t casting_index;
    uint8_t target_kind;

    direction_next = (uint32_t)direction;
    if (caster_kind == '\x01') {
        if (*(char *)(skill_address + 0xd) == '\x01') {
            if (*(char *)(skill_address + 0xf) == '\x01') {
                casting_index = 0;
                do {
                    if ((((&g_enemies_id)[casting_index * 0xd4] != 0) &&
                         ((&g_enemies_health)[casting_index * 0xd4] != 0)) &&
                        (casting_term_next = skill_target_in_sector(
                             direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                             (uint32_t)*(uint8_t *)(skill_address + 0x36),
                             (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                     (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                                 0xff,
                             x, y, (&g_enemies_world_x)[casting_index * 0xd4],
                             (&g_enemies_world_y)[casting_index * 0xd4]),
                         casting_term_next != 0)) {
                        skill_effect_spawn((&g_enemies_world_x)[casting_index * 0xd4],
                                           (&g_enemies_world_y)[casting_index * 0xd4],
                                           skill_address, direction, 0, '\x01', '\x02',
                                           caster_address,
                                           (uint32_t)(&g_enemies_id + casting_index * 0xd4));
                    }
                    casting_index = casting_index + 1 & 0xffff;
                } while (casting_index < 0x32);
                return 0;
            }
            if (*(char *)(skill_address + 0xf) != '\x02') {
                return 0;
            }
            casting_index = 0;
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 0x10 + casting_index * 0x15;
                if ((((&g_enemies_id)[shifted_value * 4] != 0) &&
                     ((&g_enemies_health)[shifted_value * 4] != 0)) &&
                    (casting_term_next = skill_target_in_sector(
                         direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                         (uint32_t)*(uint8_t *)(skill_address + 0x36),
                         (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                 (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                             0xff,
                         x, y, (&g_enemies_world_x)[shifted_value * 4],
                         (&g_enemies_world_y)[shifted_value * 4]),
                     casting_term_next != 0)) {
                    skill_effect_spawn((&g_enemies_world_x)[shifted_value * 4],
                                       (&g_enemies_world_y)[shifted_value * 4], skill_address,
                                       direction, 0, '\x01', '\x02', caster_address,
                                       (uint32_t)(&g_enemies_id + shifted_value * 4));
                }
                casting_index = casting_index + 1 & 0xffff;
                shifted_value = casting_index << 1;
            } while (casting_index < 0x32);
            casting_index = 0;
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 4 + casting_index * -5;
                if (((&g_actors_id)[shifted_value * 4] != 0) &&
                    ((&g_actors_health)[shifted_value * 4] != 0)) {
                    if (((&g_actors_world_x)[shifted_value * 4] != x) ||
                        (x_next = x, y_next = y, (&g_actors_world_y)[shifted_value * 4] != y)) {
                        casting_term_next = skill_target_in_sector(
                            direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                            (uint32_t)*(uint8_t *)(skill_address + 0x36),
                            (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                    (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                                0xff,
                            x, y, (&g_actors_world_x)[shifted_value * 4],
                            (&g_actors_world_y)[shifted_value * 4]);
                        if (casting_term_next == 0)
                            goto continue_casting;
                        x_next = (&g_actors_world_x)[shifted_value * 4];
                        y_next = (&g_actors_world_y)[shifted_value * 4];
                    }
                    skill_effect_spawn(x_next, y_next, skill_address, direction, 0, '\x01', '\x01',
                                       caster_address,
                                       (uint32_t)(&g_actors_id + shifted_value * 4));
                }
            continue_casting:
                casting_index = casting_index + 1 & 0xffff;
                shifted_value = casting_index << 6;
                if (4 < casting_index) {
                    return 0;
                }
            } while (true);
        }
        casting_term = *(uint8_t *)(skill_address + 0xf);
        if (casting_term != 3) {
            if (3 < casting_term) {
                if (casting_term != 4) {
                    return 0;
                }
                casting_index = 0;
                do {
                    if (((&g_actors_id)[casting_index * 0x3ec] != 0) &&
                        ((&g_actors_health)[casting_index * 0x3ec] != 0)) {
                        if ((((&g_actors_world_x)[casting_index * 0x3ec] != x) ||
                             ((&g_actors_world_y)[casting_index * 0x3ec] != y)) &&
                            ((casting_term_next = skill_target_in_sector(
                                  direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                                  (uint32_t)*(uint8_t *)(skill_address + 0x36),
                                  (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                          (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                                      0xff,
                                  x, y, (&g_actors_world_x)[casting_index * 0x3ec],
                                  (&g_actors_world_y)[casting_index * 0x3ec]),
                              casting_term_next != 0 &&
                                  (skill_effect_spawn(
                                       (&g_actors_world_x)[casting_index * 0x3ec],
                                       (&g_actors_world_y)[casting_index * 0x3ec], skill_address,
                                       direction, 0, '\x01', '\x01', caster_address,
                                       (uint32_t)(&g_actors_id + casting_index * 0x3ec)),
                                   *(uint8_t *)(skill_address + 0x32) < 2)))) {
                            return 1;
                        }
                    }
                    casting_index = casting_index + 1 & 0xffff;
                    if (4 < casting_index) {
                        return 0;
                    }
                } while (true);
            }
            if (casting_term != 1) {
                return 0;
            }
            casting_index = 0;
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 4 + casting_index * -5;
                if (((&g_actors_id)[shifted_value * 4] != 0) &&
                    ((&g_actors_health)[shifted_value * 4] != 0)) {
                    if (((&g_actors_world_x)[shifted_value * 4] != x) ||
                        (x_next = x, y_next = y, (&g_actors_world_y)[shifted_value * 4] != y)) {
                        casting_term_next = skill_target_in_sector(
                            direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                            (uint32_t)*(uint8_t *)(skill_address + 0x36),
                            (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                    (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                                0xff,
                            x, y, (&g_actors_world_x)[shifted_value * 4],
                            (&g_actors_world_y)[shifted_value * 4]);
                        if (casting_term_next == 0)
                            goto continue_casting_next;
                        x_next = (&g_actors_world_x)[shifted_value * 4];
                        y_next = (&g_actors_world_y)[shifted_value * 4];
                    }
                    skill_effect_spawn(x_next, y_next, skill_address, direction, 0, '\x01', '\x01',
                                       caster_address,
                                       (uint32_t)(&g_actors_id + shifted_value * 4));
                }
            continue_casting_next:
                casting_index = casting_index + 1 & 0xffff;
                shifted_value = casting_index << 6;
                if (4 < casting_index) {
                    return 0;
                }
            } while (true);
        }
        x_next = *(short *)(caster_address + 0xae);
        y_next = *(short *)(caster_address + 0xb0);
        target_kind = '\x01';
    } else {
        if (*(char *)(skill_address + 0xd) == '\x01') {
            if (*(char *)(skill_address + 0xf) == '\x01') {
                casting_index = 0;
                do {
                    if ((((&g_actors_id)[casting_index * 0x3ec] != 0) &&
                         ((&g_actors_health)[casting_index * 0x3ec] != 0)) &&
                        (casting_term_next = skill_target_in_sector(
                             direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                             (uint32_t)*(uint8_t *)(skill_address + 0x36),
                             (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                     (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                                 0xff,
                             x, y, (&g_actors_world_x)[casting_index * 0x3ec],
                             (&g_actors_world_y)[casting_index * 0x3ec]),
                         casting_term_next != 0)) {
                        skill_effect_spawn((&g_actors_world_x)[casting_index * 0x3ec],
                                           (&g_actors_world_y)[casting_index * 0x3ec],
                                           skill_address, direction, 0, caster_kind, '\x01',
                                           caster_address,
                                           (uint32_t)(&g_actors_id + casting_index * 0x3ec));
                    }
                    casting_index = casting_index + 1 & 0xffff;
                } while (casting_index < 5);
                return 0;
            }
            if (*(char *)(skill_address + 0xf) != '\x02') {
                return 0;
            }
            casting_index = 0;
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 4 + casting_index * -5;
                if ((((&g_actors_id)[shifted_value * 4] != 0) &&
                     ((&g_actors_health)[shifted_value * 4] != 0)) &&
                    (casting_term_next = skill_target_in_sector(
                         direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                         (uint32_t)*(uint8_t *)(skill_address + 0x36),
                         (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                 (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                             0xff,
                         x, y, (&g_actors_world_x)[shifted_value * 4],
                         (&g_actors_world_y)[shifted_value * 4]),
                     casting_term_next != 0)) {
                    skill_effect_spawn((&g_actors_world_x)[shifted_value * 4],
                                       (&g_actors_world_y)[shifted_value * 4], skill_address,
                                       direction, 0, caster_kind, '\x01', caster_address,
                                       (uint32_t)(&g_actors_id + shifted_value * 4));
                }
                casting_index = casting_index + 1 & 0xffff;
                shifted_value = casting_index << 6;
            } while (casting_index < 5);
            casting_index = 0;
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 0x10 + casting_index * 0x15;
                if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                    ((&g_enemies_health)[shifted_value * 4] != 0)) {
                    if (((&g_enemies_world_x)[shifted_value * 4] != x) ||
                        (x_next = x, y_next = y, (&g_enemies_world_y)[shifted_value * 4] != y)) {
                        casting_term_next = skill_target_in_sector(
                            direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                            (uint32_t)*(uint8_t *)(skill_address + 0x36),
                            (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                    (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                                0xff,
                            x, y, (&g_enemies_world_x)[shifted_value * 4],
                            (&g_enemies_world_y)[shifted_value * 4]);
                        if (casting_term_next == 0)
                            goto continue_casting_previous;
                        x_next = (&g_enemies_world_x)[shifted_value * 4];
                        y_next = (&g_enemies_world_y)[shifted_value * 4];
                    }
                    skill_effect_spawn(x_next, y_next, skill_address, direction, 0, caster_kind,
                                       '\x02', caster_address,
                                       (uint32_t)(&g_enemies_id + shifted_value * 4));
                }
            continue_casting_previous:
                casting_index = casting_index + 1 & 0xffff;
                shifted_value = casting_index << 1;
                if (0x31 < casting_index) {
                    return 0;
                }
            } while (true);
        }
        casting_term = *(uint8_t *)(skill_address + 0xf);
        if (casting_term != 3) {
            if (3 < casting_term) {
                if (casting_term != 4) {
                    return 0;
                }
                casting_index = 0;
                while (true) {
                    if ((((((&g_enemies_world_x)[casting_index * 0xd4] != x) ||
                           ((&g_enemies_world_y)[casting_index * 0xd4] != y)) &&
                          ((&g_enemies_id)[casting_index * 0xd4] != 0)) &&
                         (((&g_enemies_health)[casting_index * 0xd4] != 0 &&
                           (casting_term_next = skill_target_in_sector(
                                direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                                (uint32_t)*(uint8_t *)(skill_address + 0x36),
                                (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                        (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                                    0xff,
                                x, y, (&g_enemies_world_x)[casting_index * 0xd4],
                                (&g_enemies_world_y)[casting_index * 0xd4]),
                            casting_term_next != 0)))) &&
                        (skill_effect_spawn((&g_enemies_world_x)[casting_index * 0xd4],
                                            (&g_enemies_world_y)[casting_index * 0xd4],
                                            skill_address, direction, 0, caster_kind, '\x02',
                                            caster_address,
                                            (uint32_t)(&g_enemies_id + casting_index * 0xd4)),
                         *(uint8_t *)(skill_address + 0x32) < 2))
                        break;
                    casting_index = casting_index + 1 & 0xffff;
                    if (0x31 < casting_index) {
                        return 0;
                    }
                }
                return 1;
            }
            casting_index = 0;
            if (casting_term != 1) {
                return 0;
            }
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 0x10 + casting_index * 0x15;
                if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                    ((&g_enemies_health)[shifted_value * 4] != 0)) {
                    if (((&g_enemies_world_x)[shifted_value * 4] != x) ||
                        (x_next = x, y_next = y, (&g_enemies_world_y)[shifted_value * 4] != y)) {
                        casting_term_next = skill_target_in_sector(
                            direction_next, (uint32_t)*(uint8_t *)(skill_address + 0x32),
                            (uint32_t)*(uint8_t *)(skill_address + 0x36),
                            (uint32_t)*(uint8_t *)(skill_address + 0x33) *
                                    (uint32_t)*(uint8_t *)(skill_address + 0x37) &
                                0xff,
                            x, y, (&g_enemies_world_x)[shifted_value * 4],
                            (&g_enemies_world_y)[shifted_value * 4]);
                        if (casting_term_next == 0)
                            goto continue_casting_candidate;
                        x_next = (&g_enemies_world_x)[shifted_value * 4];
                        y_next = (&g_enemies_world_y)[shifted_value * 4];
                    }
                    skill_effect_spawn(x_next, y_next, skill_address, direction, 0, caster_kind,
                                       '\x02', caster_address,
                                       (uint32_t)(&g_enemies_id + shifted_value * 4));
                }
            continue_casting_candidate:
                casting_index = casting_index + 1 & 0xffff;
                shifted_value = casting_index << 1;
                if (0x31 < casting_index) {
                    return 0;
                }
            } while (true);
        }
        x_next = *(short *)(caster_address + 0x40);
        y_next = *(short *)(caster_address + 0x42);
        target_kind = '\x02';
    }
    skill_effect_spawn(x_next, y_next, skill_address, direction, 0, caster_kind, target_kind,
                       caster_address, caster_address);
    return 0;
}

/**
 * 根据技能方向、距离和数量生成射线上的作用位置。
 */
static uint32_t skill_emit_positions_on_ray(short x, short y, int skill_address, uint32_t direction,
                                            uint8_t caster_kind, uint32_t caster_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            uint8_t padding_before_caster_kind[12];
            uint32_t caster_kind;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_direction[8];
            uint32_t direction;
        };
        struct __attribute__((packed)) {
            uint32_t right_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y_word[4];
            uint32_t y_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[16];
            uint32_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), caster_kind) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), direction) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_word) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y_word) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 16, "local record offset");
    uint8_t casting_term;
    short y_next;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t value_word;
    uint32_t value_word_next;
    int remainder;
    int remainder_next;
    uint32_t remainder_previous;
    uint32_t casting_index;
    int effect_position;

    left_word = (uint32_t)*(uint8_t *)(skill_address + 0x37);
    effect_position = (int)x;
    locals.caster_kind = (uint32_t)caster_kind;
    locals.direction = direction & 0xff;
    if (left_word == 0) {
        remainder = 0x10;
        left_word = 8;
    } else {
        remainder = (left_word & 0x7f) << 1;
    }
    direction_unit_vector((uint8_t)direction, &locals.right_word, &locals.y_word);
    casting_term = *(uint8_t *)(skill_address + 0x33);
    left_word_next = soft_i32_to_f32((uint32_t)casting_term * remainder);
    left_word_next = soft_f32_multiply(left_word_next, locals.y_word);
    left_word = soft_i32_to_f32(casting_term * left_word);
    left_word = soft_f32_multiply(left_word, locals.right_word);
    if (*(char *)(skill_address + 0x35) == '\0') {
        remainder_previous = (uint32_t)*(uint8_t *)(skill_address + 0x34);
    } else {
        remainder_previous = runtime_random();
        remainder = *(uint8_t *)(skill_address + 0x34) + 1;
        if (remainder == 0) {
            trap(7);
        }
        remainder_previous = integer_absolute((int)remainder_previous % remainder);
        remainder_previous = remainder_previous & 0xff;
    }
    casting_index = 0;
    if (remainder_previous != 0) {
        locals.saved_value = soft_f32_compare_for_less_equal(left_word_next, 0);
        do {
            if ((int)locals.saved_value < 0) {
                value_word = runtime_random();
                value_word_next = soft_f32_multiply(left_word_next, k_skills_casting_data);
                value_word_next = soft_f32_to_i32(value_word_next);
                remainder = integer_absolute((int)(short)value_word_next);
                if (remainder + 1 == 0) {
                    trap(7);
                }
                remainder = integer_absolute((int)value_word % (remainder + 1));
                remainder = remainder * -0x20;
            } else {
                value_word = runtime_random();
                value_word_next = soft_f32_multiply(left_word_next, k_skills_casting_data);
                value_word_next = soft_f32_to_i32(value_word_next);
                remainder = (short)value_word_next + 1;
                if (remainder == 0) {
                    trap(7);
                }
                remainder = integer_absolute((int)value_word % remainder);
                remainder = remainder * 0x20;
            }
            value_word = locals.y_word;
            value_word_next = soft_f32_multiply(locals.y_word, k_skills_casting_data_next);
            value_word_next = soft_f32_to_i32(value_word_next);
            remainder = (value_word_next + effect_position + remainder) * 0x10000;
            remainder_next = remainder >> 0x10;
            value_word_next = soft_f32_compare_unordered_positive(left_word_next, 0);
            if (value_word_next == 0) {
                value_word = soft_f32_compare_for_less_equal(left_word, 0);
                if ((int)value_word < 0) {
                    value_word = runtime_random();
                    value_word_next = soft_f32_multiply(left_word, k_skills_casting_data_previous);
                    value_word_next = soft_f32_to_i32(value_word_next);
                    remainder_next = integer_absolute((int)(short)value_word_next);
                    if (remainder_next + 1 == 0) {
                        trap(7);
                    }
                    remainder_next = integer_absolute((int)value_word % (remainder_next + 1));
                    y_next = (short)remainder_next * -0x10;
                } else {
                    value_word = runtime_random();
                    value_word_next = soft_f32_multiply(left_word, k_skills_casting_data_previous);
                    value_word_next = soft_f32_to_i32(value_word_next);
                    remainder_next = (short)value_word_next + 1;
                    if (remainder_next == 0) {
                        trap(7);
                    }
                    remainder_next = integer_absolute((int)value_word % remainder_next);
                    y_next = (short)remainder_next * 0x10;
                }
                value_word = soft_f32_multiply(locals.right_word, k_skills_casting_data_candidate);
                value_word = soft_f32_to_i32(value_word);
                y_next = (short)value_word + y + y_next;
            } else {
                value_word_next = soft_f32_compare_for_less_equal(left_word, 0);
                if ((int)value_word_next < 0) {
                    value_word_next = soft_i32_to_f32(remainder_next - effect_position);
                    value_word_next = soft_f32_multiply(value_word_next, locals.right_word);
                    value_word = soft_f32_divide(value_word_next, value_word);
                    value_word = soft_f32_to_i32(value_word);
                    remainder_next = integer_absolute((int)(short)value_word);
                    y_next = y - (short)remainder_next;
                } else {
                    value_word_next = soft_i32_to_f32(remainder_next - effect_position);
                    value_word_next = soft_f32_multiply(value_word_next, locals.right_word);
                    value_word = soft_f32_divide(value_word_next, value_word);
                    value_word = soft_f32_to_i32(value_word);
                    remainder_next = integer_absolute((int)(short)value_word);
                    y_next = y + (short)remainder_next;
                }
            }
            value_word = skill_effect_spawn((short)((uint32_t)remainder >> 0x10), y_next,
                                            skill_address, (uint8_t)locals.direction, 0,
                                            (uint8_t)locals.caster_kind, '\0', caster_address, 0);
            if (value_word == 0) {
                return 0;
            }
            casting_index = casting_index + 1 & 0xff;
        } while (casting_index < remainder_previous);
    }
    return 1;
}

/**
 * 检查目标与施法原点的距离和角度范围。
 */
static uint32_t skill_target_in_sector(uint32_t direction, uint32_t ray_count, uint32_t angle_step,
                                       uint32_t range, short source_x, short source_y,
                                       short target_x, short target_y)
{
    uint8_t casting_flag;
    int absolute_delta;
    int absolute_delta_next;
    uint32_t inherited_result;
    uint32_t remainder;
    uint32_t masked_value;
    uint32_t masked_value_next;
    uint32_t remainder_next;

    masked_value = angle_step & 0xff;
    absolute_delta = integer_absolute((int)target_x - (int)source_x);
    absolute_delta_next = integer_absolute((int)target_y - (int)source_y);
    remainder = 0;
    if ((int)(short)absolute_delta * (int)(short)absolute_delta +
            (int)(short)absolute_delta_next * (int)(short)absolute_delta_next <=
        (int)((range & 0xff) * (range & 0xff) * 0x10)) {
        if (0x48 < masked_value) {
            masked_value = 0x48;
        }
        if (masked_value == 0) {
            masked_value = 2;
        }
        remainder_next = 0x48 / masked_value;
        if (masked_value == 0) {
            trap(7);
        }
        masked_value_next = ray_count & 0xff;
        if (remainder_next < (ray_count & 0xff)) {
            masked_value_next = remainder_next;
        }
        remainder = 1;
        if (masked_value_next < remainder_next) {
            remainder = masked_value_next * masked_value & 0xff;
            if (remainder < 2) {
                remainder = 0x12;
            }
            absolute_delta = (int)(remainder - 1) >> 1;
            remainder_next = (int)((direction & 0xff) + absolute_delta) % 0x48 & 0xff;
            remainder = (int)(((direction & 0xff) - absolute_delta) + 0x48) % 0x48 & 0xff;
            casting_flag = direction_between_points(source_x, source_y, target_x, target_y);
            masked_value = CONCAT31(inherited_result, casting_flag);
            if (remainder_next < remainder) {
                if ((masked_value >= remainder) && (masked_value < 0x49)) {
                    return 1;
                }
            } else if (masked_value < remainder) {
                return 0;
            }
            remainder = 1;
            if (remainder_next < masked_value) {
                remainder = 0;
            }
        }
    }
    return remainder;
}
