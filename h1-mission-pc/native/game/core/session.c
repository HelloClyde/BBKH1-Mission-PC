/** @file session.c
 * core/session：按职责组织的原生 C 实现。
 */
#include "game/core/session.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/character/regeneration.h"
#include "game/combat/enemies.h"
#include "game/combat/player.h"
#include "game/core/events.h"
#include "game/items/equipment.h"
#include "game/items/restocking.h"
#include "game/persistence/savegame.h"
#include "runtime/strings.h"
#include "game/skills/casting.h"
#include "game/skills/learning.h"
#include "game/ui/character.h"
#include "game/ui/dialogs.h"
#include "game/ui/inventory.h"
#include "game/ui/quests.h"
#include "game/ui/settings.h"
#include "game/ui/system_menu.h"
#include "game/world/movement.h"
#include "game/world/npcs.h"
#include "game/world/player_target.h"
#include "game/world/rendering.h"
#include "game/world/presentation.h"
#include "platform/minimap.h"
#include "platform/runtime.h"

static uint32_t world_session_update(void);
static uint32_t world_session_update_music(void);
static /* WARNING: Type propagation algorithm not settling */ uint32_t
world_session_handle_event(uint32_t *event);
static uint32_t world_session_handle_pointer(uint32_t *event);
static uint32_t world_session_handle_key(uint32_t *event);
static int world_open_system_action(void);
static uint32_t world_interact_at_player(void);

/**
 * 处理地图事件，更新游戏状态并提交场景画面。
 * 修改状态：g_core_session_state, g_core_session_state_previous, g_frame_counter。
 */
char world_session_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint32_t event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_code[4];
            uint32_t event_code;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    uint8_t session_index;
    uint32_t session_term;

    session_index = 0;
    world_presentation_reset();
joined_r0x83c1790c:
    do {
        while (true) {
            if (g_script_error != '\0') {
                return g_script_error;
            }
            g_sdl_runtime.world_polling = g_sdl_runtime.display.render_fps > 0;
            (*h1_gui->event_poll)((uint32_t)&locals.event);
            g_sdl_runtime.world_polling = 0;
            if (locals.event != 4)
                break;
            session_index = session_index + 1;
            if (0x18 < session_index) {
                locals.event = 1;
                session_index = 0;
                (*h1_gui->event_post)(1, locals.event_code, locals.event_position);
            }
        }
        if(minimap_handle_event(&g_sdl_runtime,&locals.event)) {
            g_sdl_runtime.presenting_world = 1;
            world_presentation_prepare(h1_pc_ticks_ms(g_sdl_runtime.host));
            world_render_frame();
            world_presentation_restore();
            sdl_present_frame(&g_sdl_runtime);
            g_sdl_runtime.presenting_world = 0;
            goto joined_r0x83c1790c;
        }
        if (4 < (int)locals.event) {
            if (locals.event == 0x10) {
                session_term = world_session_handle_event(&locals.event);
                if (session_term == 0xfe) {
                    return -2;
                }
            } else if (locals.event == 0x145) {
                g_sdl_runtime.presenting_world = 1;
                world_presentation_prepare(h1_pc_ticks_ms(g_sdl_runtime.host));
                world_render_frame();
                world_presentation_restore();
                sdl_present_frame(&g_sdl_runtime);
                g_sdl_runtime.presenting_world = 0;
                goto joined_r0x83c1790c;
            } else if (locals.event == 0x144) {
                g_frame_counter = g_frame_counter + 1;
                if (g_frame_counter == -0x15a0) {
                    g_frame_counter = 1;
                }
                world_presentation_tick_begin();
                session_term = world_session_update();
                world_presentation_tick_end(h1_pc_ticks_ms(g_sdl_runtime.host));
                if (!g_sdl_runtime.display.render_fps && ((session_term != 0) || (g_map_redraw_required != 0))) {
                    world_render_frame();
                }
            }
            break;
        }
        if (locals.event == 1)
            goto continue_session;
        if (locals.event != 2)
            break;
        g_core_session_state = FIELD2(locals.event_position, 2);
        g_core_session_state_previous = (uint16_t)locals.event_position;
        session_term = world_session_handle_key(&locals.event);
    } while (session_term != 0);
    goto continue_session_next;
continue_session:
    g_core_session_state = FIELD2(locals.event_position, 2);
    g_core_session_state_previous = (uint16_t)locals.event_position;
    session_term = world_session_handle_pointer(&locals.event);
    if (session_term != 0)
        goto joined_r0x83c1790c;
    player_select_pointer_target();
continue_session_next:
    event_handle_common_shortcuts((int *)&locals.event);
    goto joined_r0x83c1790c;
}

/**
 * 推进角色、怪物、技能和地图实体的逐帧逻辑。
 * 修改状态：k_core_session_data_limit, g_items_equipment_state, g_actors_record_field_92。
 */
static uint32_t world_session_update(void)
{
    bool condition_met;
    uint32_t session_value;
    uint32_t session_value_next;
    uint32_t session_value_previous;
    uint32_t session_value_candidate;
    uint32_t session_value_limit;
    uint32_t session_result;

    if (g_script_mode != '\0') {
        condition_met = 199 < k_core_session_data_limit;
        k_core_session_data_limit = k_core_session_data_limit + 1;
        if (condition_met) {
            k_core_session_data_limit = 1;
            enemies_update_states();
        }
        if (99 < g_actors_record_field_92) {
            g_actors_record_field_92 = 0;
            player_update_action_state();
        }
    }
    session_value = actors_update_regeneration();
    if (g_actors_spirit_regen_amount == '\0') {
        session_value_next = player_update_movement();
        session_value = session_value | session_value_next;
    } else {
        player_update_selected_target();
    }
    session_value_next = enemies_update();
    session_value_previous = npcs_update_actions();
    session_value_candidate = npcs_update();
    session_value_limit = skill_effects_update();
    session_result = player_update_skill_animation();
    session_result = session_value | session_value_next | session_value_previous |
                     session_value_candidate | session_value_limit | session_result;
    containers_update_restock();
    world_session_update_music();
    if (g_items_equipment_state == 1) {
        g_items_equipment_state = 0;
        actor_refresh_quick_items(-0x7c3399e0);
        session_result = 1;
    }
    return session_result;
}

/**
 * 根据当前场景状态选择并更新背景音乐。
 * 修改状态：g_core_session_state_candidate, g_core_session_state_limit。
 */
static uint32_t world_session_update_music(void)
{
    uint32_t loop;
    int remainder;

    if (g_core_session_state_limit == '\0') {
        g_core_session_state_limit = '\x01';
        audio_play_sample(0, &g_core_lifecycle_state_2, 0, 1);
    }
    if ((uint32_t)g_frame_counter % 1000 == 0) {
        if ((&g_core_session_state_part)[(uint32_t)g_core_session_state_candidate * 0x24] ==
            '\x01') {
            loop = runtime_random();
            remainder = integer_absolute((int)loop % 100);
            if (0x1d < remainder) {
                loop = runtime_random();
                loop = integer_absolute((int)loop % 3 + 1);
                audio_play_sample(
                    1, &g_core_lifecycle_state_3 + (uint32_t)g_core_session_state_candidate * 9,
                    loop, 1);
            }
        }
        loop = runtime_random();
        remainder = integer_absolute((int)loop % 5);
        g_core_session_state_candidate = (uint8_t)remainder;
    }
    return 1;
}

/**
 * 分派菜单、角色面板、物品面板及场景输入。
 * 修改状态：g_core_session_state_next, g_actors_selected_skill, g_actors_selected_weapon,
 * g_actors_record_field_8d。
 */
static /* WARNING: Type propagation algorithm not settling */

    uint32_t
    world_session_handle_event(uint32_t *event)
{
    uint8_t session_flag;
    int session_term;
    uint16_t effect_id;
    short skill_id;
    H1GuiApi_event_post_Fn *session_value;
    uint32_t session_index;
    int session_term_next;

    session_index = event[1];
    if (session_index == 1) {
        session_index = world_open_system_action();
        return session_index;
    }
    if ((session_index == 0x1c) || (session_index == 0x39)) {
        world_interact_at_player();
    } else {
        effect_id = (uint16_t)event[1];
        if (g_core_session_state_saved == effect_id) {
            skills_dialog_run(-0x7c3399e0);
            return 0;
        }
        if (g_core_session_state_scaled == effect_id) {
            character_dialog_run(-0x7c3399e0);
            return 0;
        }
        if (g_core_session_state_converted == effect_id) {
            inventory_dialog_run(-0x7c3399e0);
            return 0;
        }
        if (g_core_session_state_remaining == effect_id) {
            if (g_script_mode == '\0') {
                return 0;
            }
            if ((g_actors_record_field_aa & 8) != 0) {
                return 0;
            }
            g_actors_selected_skill = 1;
        } else if (g_core_session_state_2 == effect_id) {
            if (g_script_mode == '\0') {
                return 0;
            }
            if ((g_actors_record_field_aa & 4) != 0) {
                return 0;
            }
            if ((&g_actors_record_field_206)[(uint32_t)g_actors_selected_weapon * 0x24] != 0) {
                return 0;
            }
            g_actors_selected_skill = 2;
            g_actors_record_field_8d = g_actors_animation_frame * '\t';
        } else {
            if (g_core_session_state_3 == effect_id) {
                dialog_choice_run();
                return 0;
            }
            if (g_core_session_state_4 == effect_id) {
                quest_dialog_run();
                return 0;
            }
            if (g_core_session_state_5 == effect_id) {
                session_index = item_use(0x83cc6620, g_quick_health_item, '\x01');
                effect_id = g_quick_health_item;
            } else {
                if (g_core_session_state_6 != effect_id) {
                    if (g_core_session_state_7 == effect_id) {
                        item_selection_dialog_run();
                        return 0;
                    }
                    if (g_core_session_state_8 == effect_id) {
                        g_core_session_state_next = (uint32_t)(g_core_session_state_next == 0);
                        return 0;
                    }
                    skill_id = g_skills_learning_state_limit;
                    if ((((g_core_session_state_9 != effect_id) &&
                          (skill_id = g_core_session_state_14,
                           g_core_session_state_10 != effect_id)) &&
                         (skill_id = g_core_session_state_15,
                          g_core_session_state_11 != effect_id)) &&
                        ((skill_id = g_core_session_state_16,
                          g_core_session_state_12 != effect_id &&
                              (skill_id = g_core_session_state_17,
                               g_core_session_state_13 != effect_id)))) {
                        if (session_index == 0x68) {
                            if (g_actors_record_field_82 == 0) {
                                return 0;
                            }
                            session_flag = g_actors_record_field_82;
                            if (g_actors_selected_weapon != 0) {
                                session_flag = g_actors_selected_weapon;
                            }
                            g_actors_selected_weapon = session_flag - 1;
                            return 0;
                        }
                        if (session_index != 0x6d) {
                            return 0;
                        }
                        session_index = g_actors_record_field_82 - 1;
                        if (g_actors_record_field_82 == 0) {
                            return 0;
                        }
                        if ((int)(uint32_t)g_actors_selected_weapon < (int)session_index) {
                            g_actors_selected_weapon = g_actors_selected_weapon + 1;
                            return 0;
                        }
                        if (session_index != g_actors_selected_weapon) {
                            g_actors_selected_weapon = g_actors_record_field_82 - 1;
                            return 0;
                        }
                        g_actors_selected_weapon = 0;
                        return 0;
                    }
                    if ((g_actors_record_field_aa & 4) != 0) {
                        return 0;
                    }
                    session_index = skill_find_slot(skill_id, -0x7c3397dc, 0x14);
                    if (session_index == 0xffff) {
                        return 0;
                    }
                    g_actors_selected_weapon = (uint8_t)session_index;
                    session_index = (uint32_t)g_core_session_state_2;
                    session_value = h1_gui->event_post;
                    *event = 0x10;
                    event[1] = session_index;
                    (*session_value)(0x10, session_index, event[2]);
                    goto continue_session;
                }
                session_index = item_use(0x83cc6620, g_quick_skill_item, '\x01');
                effect_id = g_quick_skill_item;
            }
            if (session_index != 0) {
                audio_play_positional_effect(effect_id, 0, 0, &g_ui_inventory_state);
            }
        }
    }
continue_session:
    session_index = 0;
    do {
        session_term_next = session_index * 0x48;
        session_term = session_index * 0x24;
        session_index = session_index + 1 & 0xff;
        if ((((&g_actors_record_field_204)[session_term] != 0) &&
             ((&g_actors_record_field_20a)[session_term_next] == '\x01')) &&
            ((uint8_t)((&g_actors_record_field_235)[session_term_next] - 1) < 2)) {
            (&g_actors_record_field_20a)[session_term_next] = 0;
        }
    } while (session_index < 0x14);
    return 0;
}

/**
 * 把场景中的触屏位置转换为角色移动或交互目标。
 */
static uint32_t world_session_handle_pointer(uint32_t *event)
{
    int shifted_value;
    H1GuiApi_event_post_Fn *session_value;
    uint32_t session_value_next;
    uint32_t session_index;
    uint32_t session_value_previous;

    session_index = 1;
    shifted_value = 4;
    do {
        if (((int)*(short *)(shifted_value + -0x7c39552c) < (int)g_core_session_state_previous) &&
            ((int)g_core_session_state_previous < *(short *)(shifted_value + -0x7c39552c) + 0x1a)) {
            if (((int)*(short *)(shifted_value + -0x7c39552a) < (int)g_core_session_state) &&
                ((int)g_core_session_state < *(short *)(shifted_value + -0x7c39552a) + 0x12)) {
                switch (session_index) {
                case 1:
                    session_index = (uint32_t)g_core_session_state_converted;
                    goto continue_session_converted;
                case 2:
                    goto continue_session_saved;
                case 3:
                    goto continue_session_scaled;
                case 4:
                    goto continue_session_part;
                case 5:
                    session_index = (uint32_t)g_core_session_state_3;
                    goto continue_session_converted;
                case 6:
                    session_value_previous = event[2];
                    session_value = h1_gui->event_post;
                    session_index = 1;
                    session_value_next = 1;
                    goto continue_session_next;
                case 7:
                    session_index = (uint32_t)g_core_session_state_8;
                    goto continue_session_converted;
                }
                break;
            }
        }
        session_index = session_index + 1 & 0xff;
        shifted_value = session_index << 2;
    } while (session_index < 8);
    if (((int)k_core_session_data < (int)g_core_session_state_previous) &&
        ((int)g_core_session_state_previous <
         (int)k_core_session_data + (int)k_core_session_data_previous)) {
        if (((int)g_core_session_state <= (int)k_core_session_data_next) ||
            ((int)k_core_session_data_next + (int)k_core_session_data_candidate <=
             (int)g_core_session_state))
            goto continue_session;
        if (g_core_session_state_next == 1) {
            return 1;
        }
        goto continue_session_remaining;
    }
continue_session:
    if (((int)k_ui_character_data_28 < (int)g_core_session_state_previous) &&
        ((int)g_core_session_state_previous < k_ui_character_data_28 + 0x20)) {
        if (((int)g_core_session_state <= (int)k_ui_character_data_29) ||
            (k_ui_character_data_29 + 0x20 <= (int)g_core_session_state))
            goto continue_session_candidate;
        session_value_previous = event[2];
        session_value = h1_gui->event_post;
        session_index = 0x6d;
        session_value_next = 0x6d;
    continue_session_next:
        *event = 0x10;
        event[1] = session_value_next;
    continue_session_previous:
        (*session_value)(0x10, session_index, session_value_previous);
        session_index = 1;
    } else {
    continue_session_candidate:
        if (((int)k_ui_character_data_24 < (int)g_core_session_state_previous) &&
            ((int)g_core_session_state_previous < k_ui_character_data_24 + 0x20)) {
            if (((int)g_core_session_state <= (int)k_ui_character_data_25) ||
                (k_ui_character_data_25 + 0x20 <= (int)g_core_session_state))
                goto continue_session_limit;
            session_index = (uint32_t)g_core_session_state_5;
            goto continue_session_converted;
        }
    continue_session_limit:
        if (((int)k_ui_character_data_26 < (int)g_core_session_state_previous) &&
            ((int)g_core_session_state_previous < k_ui_character_data_26 + 0x20)) {
            if (((int)k_ui_character_data_27 < (int)g_core_session_state) &&
                ((int)g_core_session_state < k_ui_character_data_27 + 0x20)) {
                session_index = (uint32_t)g_core_session_state_6;
                goto continue_session_converted;
            }
        }
        if (((int)k_ui_character_data_72 < (int)g_core_session_state_previous) &&
            ((int)g_core_session_state_previous < k_ui_character_data_72 + 0x18)) {
            if ((k_ui_character_data_73 + -0x1c < (int)g_core_session_state) &&
                ((int)g_core_session_state < k_ui_character_data_73 + -4)) {
                if (g_ui_quests_state != 1)
                    goto continue_session_remaining;
            continue_session_part:
                session_index = (uint32_t)g_core_session_state_4;
                goto continue_session_converted;
            }
        }
        if ((int)k_ui_character_data_72 < (int)g_core_session_state_previous) {
            if (k_ui_character_data_72 + 0x18 <= (int)g_core_session_state_previous) {
                return 0;
            }
            if (((int)k_ui_character_data_73 < (int)g_core_session_state) &&
                ((int)g_core_session_state < k_ui_character_data_73 + 0x18)) {
                if (g_actors_attribute_points == 0) {
                    if (g_actors_learn_points == 0)
                        goto continue_session_remaining;
                continue_session_saved:
                    session_index = (uint32_t)g_core_session_state_saved;
                } else {
                continue_session_scaled:
                    session_index = (uint32_t)g_core_session_state_scaled;
                }
            continue_session_converted:
                session_value_previous = event[2];
                session_value = h1_gui->event_post;
                *event = 0x10;
                event[1] = session_index;
                goto continue_session_previous;
            }
        }
    continue_session_remaining:
        session_index = 0;
    }
    return session_index;
}

/**
 * 将游戏按键转换成场景操作事件。
 */
static uint32_t world_session_handle_key(uint32_t *event)
{
    H1GuiApi *session_value;
    H1GuiApi_event_post_Fn *session_value_next;
    uint32_t session_result;

    session_value = h1_gui;
    session_result = 0;
    if (((int)k_core_session_data < (int)g_core_session_state_previous) &&
        ((int)g_core_session_state_previous <
         (int)k_core_session_data + (int)k_core_session_data_previous)) {
        if (((int)k_core_session_data_next < (int)g_core_session_state) &&
            (((int)g_core_session_state <
                  (int)k_core_session_data_next + (int)k_core_session_data_candidate &&
              (g_core_session_state_next == 1)))) {
            session_result = (uint32_t)g_core_session_state_7;
            *event = 0x10;
            session_value_next = session_value->event_post;
            event[1] = session_result;
            (*session_value_next)(0x10, session_result, event[2]);
            session_result = 1;
        }
    }
    return session_result;
}

/**
 * 执行系统菜单中的返回、设置和保存操作。
 */
static int world_open_system_action(void)
{
    uint32_t session_result;

    session_result = system_menu_run();
    if (session_result == 2) {
        session_result = 0xfe;
    } else if ((int)session_result < 3) {
        if (session_result == 0) {
            settings_dialog_run();
        } else if (session_result == 1) {
            savegame_save_current_slot(g_persistence_savegame_state_4);
            session_result = 0xfe;
        }
    } else if ((session_result == 3) || (session_result == 0xfe)) {
        session_result = 0;
    }
    return session_result;
}

/**
 * 检测角色附近实体并执行交互脚本。
 * 修改状态：g_map_redraw_required。
 */
static uint32_t world_interact_at_player(void)
{
    uint32_t session_value;

    if (g_map_redraw_required == 0) {
        session_value = world_interact_nearby();
        g_map_redraw_required = g_map_redraw_required | session_value;
        if (g_map_redraw_required == 0) {
            session_value = world_interact_target();
            g_map_redraw_required = g_map_redraw_required | session_value;
        }
    }
    return 1;
}
